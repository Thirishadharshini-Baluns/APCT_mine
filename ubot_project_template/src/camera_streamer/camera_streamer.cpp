/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : camera_streamer
 * @Author      : Viswakumaran Boopathi
 * @Class       : CameraStreamer
 * @Description : This Class provides configuring and controlling functionalities
 *                to stream images from the Camera(sensor)
 */
/**************************************************************************************************/

#include "camera_streamer.hpp"

#include <time.h>
#include <csignal>
#include <sys/mman.h>
#include <unistd.h>
#include <linux/videodev2.h>
#include <thread>
#include <linux/i2c-dev.h>
#include <poll.h>

#include "user_include/color.hpp"
#include "system_configurations/globals.hpp"
#include "system_configurations/sys_errors.hpp"
#include "system_configurations/sys_config.hpp"

using namespace nuera;

#define CLEAR(x) memset(&(x), 0, sizeof(x))


CameraStreamer::CameraStreamer(port_no port) {
  SPRINT("CameraStreamer-Constructor");

  is_streaming 	= false;
  use_threading = false;
  buffer_count 	= 4;
  method 				= V4L2_MEMORY_MMAP;
  cap_thread    = NULL;
  Auto_DGain_enabled = false;

  // framing the device id based on the selected port
  switch(port) {
    case PARALLEL_1:
      dev_name = (char*)malloc(sizeof(char) * strlen("/dev/video0"));
      strcpy(dev_name, "/dev/video0");
      break;

    case PARALLEL_2:
      dev_name = (char*)malloc(sizeof(char) * strlen("/dev/video1"));
      strcpy(dev_name, "/dev/video1");
      break;
  }
  SPRINT(dev_name);


  SPRINT("querying for known Sensor Models");
  // checking whether it is MT9V024 sensor
  if(query_sensor(port, MT9V024_I2C_SLAVE_ADDRESS, MT9V024_I2C_BUFFER_LENGTH) == 0) {
    sensor_model = MT9V024_SNSR;
    SPRINT("assigning MT9V024_SNSR");
    this->sensor = new MT9V022(port);
  }
  // checking whether it is AR0134 sensor
  else if(query_sensor(port, AR0134_I2C_SLAVE_ADDRESS, AR0134_I2C_BUFFER_LENGTH) == 0) {
    sensor_model = AR0134_SNSR;
    SPRINT("assigning AR0134_SNSR");
    this->sensor = new AR0134(port);
  }
  // add sequence to check whether it is any other known sensor
  else {
    SPRINT("no known Sensors found !!!!!!");
    // assigning MT9V024 as default sensor
    this->sensor = new MT9V022(port);
  }
}

CameraStreamer::~CameraStreamer() {
  SPRINT("CameraStreamer-Destructor");

  stop_capture();
  pthread_mutex_destroy(&trig_mutex);
  close(id);
  free(dev_name);
  relieve_buffers();
}

int CameraStreamer::init_device(struct sensor_config *ext_sensor, unsigned int capture_timeout,
                                                                              uint32_t pxl_fmt ) {
  SPRINT("CameraStreamer-init_device");

  use_threading = false;
  allocate_buffers();

  int ret = open(dev_name, mode);
  if (ret < 0) {
    std::cout << "Camera open failed: " << dev_name << std::endl;
    SPRINT("INIT_CAM_FAILED - Camera Open failed");
    return INIT_CAM_FAILED;
  }

  id = ret;
  struct v4l2_input input = {0};
  input.index = 0;
  if(-1 == xioctl(id, VIDIOC_S_INPUT, &input)) {
    SPRINT("INIT_CAM_FAILED - VIDIOC_S_INPUT");
    return INIT_CAM_FAILED;
  }

  if(-1 == xioctl(id, VIDIOC_QUERYCAP, &cap)) {
    SPRINT("INIT_CAM_FAILED - VIDIOC_QUERYCAP");
    return INIT_CAM_FAILED;
  }

  if (!(cap.capabilities & V4L2_CAP_VIDEO_CAPTURE)) {
    SPRINT("INIT_CAM_FAILED - V4L2_CAP_VIDEO_CAPTURE");
    return INIT_CAM_FAILED;
  }

  if (!(cap.capabilities & V4L2_CAP_STREAMING)) {
    SPRINT("INIT_CAM_FAILED - V4L2_CAP_STREAMING");
    return INIT_CAM_FAILED;
  }

  CLEAR(fmt);
  fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  fmt.fmt.pix.width = ext_sensor->image_width;
  fmt.fmt.pix.height = ext_sensor->image_height;
  fmt.fmt.pix.pixelformat = pxl_fmt;
  if(-1 == xioctl(id, VIDIOC_S_FMT, &fmt)) {
    SPRINT("INIT_CAM_FAILED - VIDIOC_S_FMT");
    return INIT_CAM_FAILED;
  }

  //Handles data alignment for resolution
  ext_sensor->image_width = fmt.fmt.pix.width;
  ext_sensor->image_height = fmt.fmt.pix.height;

  //set resolution as per adjustment in previous step
  configure_parameters( ext_sensor );

  struct v4l2_streamparm parm = {0};
  parm.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  parm.parm.capture.timeperframe.denominator = 60;
  parm.parm.capture.timeperframe.numerator = 1;
  if(-1 == xioctl(id, VIDIOC_S_PARM, &parm)) {
    SPRINT("INIT_CAM_FAILED - VIDIOC_S_PARM");
    return INIT_CAM_FAILED;
  }

  struct v4l2_control vc = {0};
  vc.id = V4L2_CID_PRIVATE_BASE + 7;
  vc.value = capture_timeout;
  if(-1 == xioctl(id, VIDIOC_S_CTRL, &vc)) {
    SPRINT("INIT_CAM_FAILED - VIDIOC_S_CTRL");
    return INIT_CAM_FAILED;
  }
  vc.value = 0;
  if(-1 == xioctl(id, VIDIOC_G_CTRL, &vc)) {
    SPRINT("INIT_CAM_FAILED - VIDIOC_G_CTRL");
    return INIT_CAM_FAILED;
  }

  pthread_mutex_init(&trig_mutex, NULL);
  pixel_format = pxl_fmt;

  if(method == V4L2_MEMORY_MMAP) {
    if(!init_mmap()) {
      SPRINT("INIT_CAM_FAILED - V4L2_MEMORY_MMAP");
      return INIT_CAM_FAILED;
    }
  }
  ret =  start_capture();
  if(ext_sensor->enable_trigger_mode) {
    use_threading = true;
    cap_thread = new std::thread(trigger_capture_loop, this); //should be done after start_capture

    cpu_set_t camera_cpu;
    CPU_ZERO(&camera_cpu);
    CPU_SET(3, &camera_cpu);  // highest priority thread as it is capturing image
    pthread_setaffinity_np(cap_thread->native_handle(), sizeof(cpu_set_t), &camera_cpu);
  }
  else {
    cv::Mat tmp_img;
    read_gray_img(tmp_img);
    read_gray_img(tmp_img);
  }

  return ret;

}

int CameraStreamer::configure_sensor(struct sensor_config *ext_sensor) {
  SPRINT("CameraStreamer-reinit_device");

  stop_capture();
  relieve_buffers();
  is_initialized = false;
  use_threading = false;

  CLEAR(cap);
  if(-1 == xioctl(id, VIDIOC_QUERYCAP, &cap)) {
    SPRINT("REINIT_CAM_FAILED - VIDIOC_QUERYCAP");
    return REINIT_CAM_FAILED;
  }
  if (!(cap.capabilities & V4L2_CAP_VIDEO_CAPTURE)) {
    SPRINT("REINIT_CAM_FAILED - V4L2_CAP_VIDEO_CAPTURE");
    return REINIT_CAM_FAILED;
  }

  if (!(cap.capabilities & V4L2_CAP_STREAMING)) {
    SPRINT("REINIT_CAM_FAILED - V4L2_CAP_STREAMING");
    return REINIT_CAM_FAILED;
  }

  CLEAR(fmt);
  fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  fmt.fmt.pix.width = ext_sensor->image_width;
  fmt.fmt.pix.height = ext_sensor->image_height;
  fmt.fmt.pix.pixelformat = V4L2_PIX_FMT_SBGGR8;

  if(-1 == xioctl(id, VIDIOC_S_FMT, &fmt)) {
    SPRINT("REINIT_CAM_FAILED - VIDIOC_S_FMT");
    return REINIT_CAM_FAILED;
  }

  //Handles data alignment for resolution
  ext_sensor->image_width = fmt.fmt.pix.width;
  ext_sensor->image_height = fmt.fmt.pix.height;

  //set resolution as per adjustment in previous step
  configure_parameters( ext_sensor );

  struct v4l2_streamparm parm = {0};
  parm.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  parm.parm.capture.timeperframe.denominator = 60;
  parm.parm.capture.timeperframe.numerator = 1;

  if(-1 == xioctl(id, VIDIOC_S_PARM, &parm)) {
    SPRINT("REINIT_CAM_FAILED - VIDIOC_S_PARM");
    return REINIT_CAM_FAILED;
  }

  if(method == V4L2_MEMORY_MMAP) {
    if(!init_mmap()) {
      SPRINT("REINIT_CAM_FAILED - V4L2_MEMORY_MMAP");
      return INIT_CAM_FAILED;
    }
  }

  int state = start_capture();
  if(ext_sensor->enable_trigger_mode) {
    use_threading = true;
    cap_thread = new std::thread(trigger_capture_loop, this); //should be done after start_capture

    cpu_set_t camera_cpu;
    CPU_ZERO(&camera_cpu);
    CPU_SET(3, &camera_cpu);  // highest priority thread as it is capturing image
    pthread_setaffinity_np(cap_thread->native_handle(), sizeof(cpu_set_t), &camera_cpu);
  }
  else {
    cv::Mat tmp_img;
    read_gray_img(tmp_img);
    read_gray_img(tmp_img);
  }

  return state;
}

int CameraStreamer::reinit_device() {
  SPRINT("Camera-reinit_device");

  stop_capture();

  is_initialized = false;

  CLEAR(cap);
  if(-1 == xioctl(id, VIDIOC_QUERYCAP, &cap)) {
    SPRINT("REINIT_CAM_FAILED - VIDIOC_QUERYCAP");
    return REINIT_CAM_FAILED;
  }
  if (!(cap.capabilities & V4L2_CAP_VIDEO_CAPTURE)) {
    SPRINT("REINIT_CAM_FAILED - V4L2_CAP_VIDEO_CAPTURE");
    return REINIT_CAM_FAILED;
  }

  if (!(cap.capabilities & V4L2_CAP_STREAMING)) {
    SPRINT("REINIT_CAM_FAILED - V4L2_CAP_STREAMING");
    return REINIT_CAM_FAILED;
  }

  CLEAR(fmt);
  fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  fmt.fmt.pix.width = this->sensor->get_image_width();
  fmt.fmt.pix.height = this->sensor->get_image_height();
  fmt.fmt.pix.pixelformat = V4L2_PIX_FMT_SBGGR8;
  if(-1 == xioctl(id, VIDIOC_S_FMT, &fmt)) {
    SPRINT("REINIT_CAM_FAILED - VIDIOC_S_FMT");
    return REINIT_CAM_FAILED;
  }

  struct v4l2_streamparm parm = {0};
  parm.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  parm.parm.capture.timeperframe.denominator = 60;
  parm.parm.capture.timeperframe.numerator = 1;
  if(-1 == xioctl(id, VIDIOC_S_PARM, &parm)) {
    SPRINT("REINIT_CAM_FAILED - VIDIOC_S_PARM");
    return REINIT_CAM_FAILED;
  }

  if(method == V4L2_MEMORY_MMAP) {
    init_mmap();
  }

  return start_capture();
}

int CameraStreamer::configure_parameters(struct sensor_config *ext_sensor_params) {
  SPRINT("CameraStreamer-configure_parameters");

  // setting capture mode
  this->sensor->set_capture_mode(ext_sensor_params->enable_trigger_mode ? SNAPSHOT_MODE : CONTINUOUS_MODE);
  ext_sensor_params->enable_trigger_mode = (this->sensor->get_capture_mode() == SNAPSHOT_MODE);
  SPRINT("enable_trigger_mode", ext_sensor_params->enable_trigger_mode);

  // setting image resolution
  this->sensor->set_image_resolution(ext_sensor_params->image_start_x, ext_sensor_params->image_start_y, ext_sensor_params->image_width, ext_sensor_params->image_height);
  ext_sensor_params->image_start_x = this->sensor->get_image_row_start();
  ext_sensor_params->image_start_y = this->sensor->get_image_column_start();
  ext_sensor_params->image_width = this->sensor->get_image_width();
  ext_sensor_params->image_height = this->sensor->get_image_height();
  SPRINT("image_start_x", ext_sensor_params->image_start_x);
  SPRINT("image_start_y", ext_sensor_params->image_start_y);
  SPRINT("image_width", ext_sensor_params->image_width);
  SPRINT("image_height", ext_sensor_params->image_height);

  white_balance_enabled = ext_sensor_params->enable_white_balancing;
  lowVal = ext_sensor_params->low_value;
  highVal = ext_sensor_params->high_value;

  // setting exposure mode
  this->sensor->set_exposure_mode(ext_sensor_params->enable_auto_exposure);
  ext_sensor_params->enable_auto_exposure = this->sensor->get_exposure_mode();
  SPRINT("enable_auto_exposure", ext_sensor_params->enable_auto_exposure);

  // setting integration time
  this->sensor->set_exposure_time(ext_sensor_params->exposure_time);
  ext_sensor_params->exposure_time = this->sensor->get_exposure_time();
  SPRINT("exposure_time", ext_sensor_params->exposure_time);

  // setting analog gain mode
  this->sensor->set_analog_gain_mode(ext_sensor_params->enable_auto_again);
  ext_sensor_params->enable_auto_again = this->sensor->get_analog_gain_mode();
  SPRINT("enable_auto_again", ext_sensor_params->enable_auto_again);

  // setting analog gain level
  this->sensor->set_analog_gain(ext_sensor_params->again_value);
  ext_sensor_params->again_value = this->sensor->get_analog_gain();
  SPRINT("again_value", ext_sensor_params->again_value);

  // setting digital gain mode
  this->sensor->set_digital_gain_mode(ext_sensor_params->enable_auto_dgain);
  ext_sensor_params->enable_auto_dgain = this->sensor->get_digital_gain_mode();
  Auto_DGain_enabled = ext_sensor_params->enable_auto_dgain;
  SPRINT("enable_auto_dgain", ext_sensor_params->enable_auto_dgain);

  // setting digital gain gr level
  this->sensor->set_digital_gain_green(ext_sensor_params->dgain_gr_value);
  ext_sensor_params->dgain_gr_value = this->sensor->get_digital_gain_green();
  bcf.g = ext_sensor_params->dgain_gr_value;
  SPRINT("dgain_gr_value", ext_sensor_params->dgain_gr_value);

  // setting digital gain b level
  this->sensor->set_digital_gain_blue(ext_sensor_params->dgain_b_value);
  ext_sensor_params->dgain_b_value = this->sensor->get_digital_gain_blue();
  bcf.b = ext_sensor_params->dgain_b_value;
  SPRINT("dgain_b_value", ext_sensor_params->dgain_b_value);

  // setting digital gain r level
  this->sensor->set_digital_gain_red(ext_sensor_params->dgain_r_value);
  ext_sensor_params->dgain_r_value = this->sensor->get_digital_gain_red();
  bcf.r = ext_sensor_params->dgain_r_value;
  SPRINT("dgain_r_value", ext_sensor_params->dgain_r_value);

  // setting digital gain gb level
  this->sensor->set_digital_gain_green2(ext_sensor_params->dgain_gb_value);
  ext_sensor_params->dgain_gb_value = this->sensor->get_digital_gain_green2();
  SPRINT("dgain_gb_value", ext_sensor_params->dgain_gb_value);

  // bayer to rgb conversion initialization
  init_bayer2rgb(ext_sensor_params->image_width, ext_sensor_params->image_height);

  return 0;
}

void CameraStreamer::set_capture_mode_to_continuous() {
  stop_capture();
  relieve_buffers();
  is_initialized = false;
  use_threading = false;

  this->sensor->set_capture_mode(CONTINUOUS_MODE);

  int ret =  start_capture();

  return;
}

void CameraStreamer::set_capture_mode_to_snapshot() {
  stop_capture();
  relieve_buffers();
  is_initialized = false;
  use_threading = false;

  this->sensor->set_capture_mode(SNAPSHOT_MODE);

  int ret =  start_capture();

  use_threading = true;
  cap_thread = new std::thread(trigger_capture_loop, this); //should be done after start_capture

  cpu_set_t camera_cpu;
  CPU_ZERO(&camera_cpu);
  CPU_SET(3, &camera_cpu);  // highest priority thread as it is capturing image
  pthread_setaffinity_np(cap_thread->native_handle(), sizeof(cpu_set_t), &camera_cpu);

  return;
}

void CameraStreamer::set_exposure_mode_to_automatic() {
  this->sensor->set_exposure_mode(true);
}

void CameraStreamer::set_exposure_mode_to_manual() {
  this->sensor->set_exposure_mode(false);
}

void CameraStreamer::set_exposure_time(float time_in_ms) {
  this->sensor->set_exposure_time(time_in_ms);
}

void CameraStreamer::set_analog_gain_to_automatic() {
  this->sensor->set_analog_gain_mode(true);
}

void CameraStreamer::set_analog_gain_to_manual() {
  this->sensor->set_analog_gain_mode(false);
}

void CameraStreamer::set_analog_gain(float analog_gain) {
  this->sensor->set_analog_gain(analog_gain);
}

void CameraStreamer::set_resolution(int start_x, int start_y, int width, int height) {
  stop_capture();
  relieve_buffers();
  is_initialized = false;
  use_threading = false;

  CLEAR(cap);
  if(-1 == xioctl(id, VIDIOC_QUERYCAP, &cap)) {
    SPRINT("VIDIOC_QUERYCAP");
    return;
  }

  if (!(cap.capabilities & V4L2_CAP_VIDEO_CAPTURE)) {
    SPRINT("V4L2_CAP_VIDEO_CAPTURE");
    return;
  }

  if (!(cap.capabilities & V4L2_CAP_STREAMING)) {
    SPRINT("V4L2_CAP_STREAMING");
    return;
  }

  CLEAR(fmt);
  fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  fmt.fmt.pix.width = width;
  fmt.fmt.pix.height = height;
  fmt.fmt.pix.pixelformat = V4L2_PIX_FMT_SBGGR8;

  if(-1 == xioctl(id, VIDIOC_S_FMT, &fmt)) {
    SPRINT("VIDIOC_S_FMT");
    return;
  }

  width = fmt.fmt.pix.width;
  height = fmt.fmt.pix.height;

  this->sensor->set_image_resolution(start_x, start_y, width, height);

  struct v4l2_streamparm parm = {0};
  parm.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  parm.parm.capture.timeperframe.denominator = 60;
  parm.parm.capture.timeperframe.numerator = 1;

  if(-1 == xioctl(id, VIDIOC_S_PARM, &parm)) {
    SPRINT("VIDIOC_S_PARM");
    return;
  }

  if(method == V4L2_MEMORY_MMAP) {
    if(!init_mmap()) {
      SPRINT("V4L2_MEMORY_MMAP");
      return;
    }
  }

  int ret =  start_capture();
  if(this->is_snapshot_mode_enabled()) {
    use_threading = true;
    cap_thread = new std::thread(trigger_capture_loop, this); //should be done after start_capture

    cpu_set_t camera_cpu;
    CPU_ZERO(&camera_cpu);
    CPU_SET(3, &camera_cpu);  // highest priority thread as it is capturing image
    pthread_setaffinity_np(cap_thread->native_handle(), sizeof(cpu_set_t), &camera_cpu);
  }
  else {
    cv::Mat tmp_img;
    read_gray_img(tmp_img);
  }

  return;
}

void CameraStreamer::set_digital_gain_to_automatic() {
  this->sensor->set_digital_gain_mode(true);
}

void CameraStreamer::set_digital_gain_to_manual() {
  this->sensor->set_digital_gain_mode(false);
}

void CameraStreamer::set_digital_gain_green(float green_gain) {
  this->sensor->set_digital_gain_green(green_gain);
}

void CameraStreamer::set_digital_gain_blue(float blue_gain) {
  this->sensor->set_digital_gain_blue(blue_gain);
}

void CameraStreamer::set_digital_gain_red(float red_gain) {
  this->sensor->set_digital_gain_red(red_gain);
}

void CameraStreamer::set_digital_gain_green2(float green2_gain) {
  this->sensor->set_digital_gain_green2(green2_gain);
}

bool CameraStreamer::is_snapshot_mode_enabled() {
  return (this->sensor->get_capture_mode() == SNAPSHOT_MODE ? true : false);
}

bool CameraStreamer::is_exposure_mode_automatic() {
  return this->sensor->get_exposure_mode();
}
float CameraStreamer::get_exposure_time() {
  return this->sensor->get_exposure_time();
}

bool CameraStreamer::is_analog_gain_automatic() {
  return this->sensor->get_analog_gain_mode();
}

float CameraStreamer::get_analog_gain() {
  return this->sensor->get_analog_gain();
}

int CameraStreamer::get_image_start_X() {
  return this->sensor->get_image_row_start();
}

int CameraStreamer::get_image_start_Y() {
  return this->sensor->get_image_column_start();
}

int CameraStreamer::get_image_width() {
  return this->sensor->get_image_width();
}

int CameraStreamer::get_image_height() {
  return this->sensor->get_image_height();
}

bool CameraStreamer::is_digital_gain_automatic() {
  return this->sensor->get_digital_gain_mode();
}

float CameraStreamer::get_digital_gain_green() {
  return this->sensor->get_digital_gain_green();
}

float CameraStreamer::get_digital_gain_blue() {
  return this->sensor->get_digital_gain_blue();
}

float CameraStreamer::get_digital_gain_red() {
  return this->sensor->get_digital_gain_red();
}

float CameraStreamer::get_digital_gain_green2() {
  return this->sensor->get_digital_gain_green2();
}

int CameraStreamer::init_bayer2rgb(unsigned int width, unsigned int height) {
  SPRINT("CameraStreamer-init_bayer2rgb");

#ifdef NEON_CONVERSION
  // select image_in::<type> based on the sensor_model
  switch(sensor_model) {
    case MT9V024_SNSR:
      img_in.type 						= image_in::BAYER_RGGB;
      bayer2gray              = COLOR_BayerBG2GRAY;
      bayer2rgb               = COLOR_BayerBG2RGB;
      break;

    case AR0134_SNSR:
      img_in.type 						= image_in::BAYER_GBRG;
      bayer2gray              = COLOR_BayerGB2GRAY;
      bayer2rgb               = COLOR_BayerGB2RGB;
  }

  img_in.info.bpp 				= 8;
  img_in.info.w 					= width;
  img_in.info.h						=	height;
  img_in.info.stride			=	width * BPP_TO_BYTE(8);
  img_in.info.total_size	=	width * height * BPP_TO_BYTE(8);

  img_out.quality 				= 0 | (1u << QUALITY_ROUND_4);
  img_out.type 						= image_out::RGB_FMT_RGBx;
  img_out.info.bpp				= 32;
  img_out.info.w					= width;
  img_out.info.h					= height;
  img_out.info.stride			= width * BPP_TO_BYTE(32);
  img_out.info.total_size	= width * height * BPP_TO_BYTE(32);

  neon_rgb.release();
  neon_rgb = Mat(ext_sensor_params->image_height, ext_sensor_params->image_width, CV_8UC4);
#else
  // select conversion type based on the sensor_model
  switch(sensor_model) {
    case MT9V024_SNSR:
      bayer2gray              = cv::COLOR_BayerBG2GRAY;
      bayer2rgb               = cv::COLOR_BayerBG2RGB;
      break;

    case AR0134_SNSR:
      bayer2gray              = cv::COLOR_BayerGR2GRAY;
      bayer2rgb               = cv::COLOR_BayerGR2RGB;
  }
#endif

  return 0;
}

int CameraStreamer::start_capture() {
  SPRINT("CameraStreamer-start_capture");

  if(is_streaming) {
    SPRINT("already_streaming");
    return 0;
  }

  enum v4l2_buf_type type;

  if(!is_initialized) {
    if(method == V4L2_MEMORY_MMAP)
      init_mmap();
  }

  for (unsigned int i = 0; i < buffer_count; ++i) {
    CLEAR(v4l_buffer);
    v4l_buffer.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    v4l_buffer.memory = V4L2_MEMORY_MMAP;
    v4l_buffer.index = i;

    if (-1 == xioctl(id, VIDIOC_QBUF, &v4l_buffer)) {
      SPRINT("START_CAPTURE_FAILED - VIDIOC_QBUF");
      return START_CAPTURE_FAILED;
    }
  }

  type = V4L2_BUF_TYPE_VIDEO_CAPTURE;

  if (-1 == xioctl(id, VIDIOC_STREAMON, &type)) {
    SPRINT("START_CAPTURE_FAILED - VIDIOC_STREAMON");
    return START_CAPTURE_FAILED;
  }

  pix_type = get_cv_type(fmt.fmt.pix.pixelformat);
  usleep(5000);
  is_streaming = true;

  return 0;
}

int CameraStreamer::stop_capture() {
  SPRINT("CameraStreamer-stop_capture");

  if(is_streaming) {
    is_streaming = false;
    usleep(10000);

    enum v4l2_buf_type type;
    type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    if (-1 == xioctl(id, VIDIOC_STREAMOFF, &type)) {
      std::cout << "STOP_CAPTURE_FAILED, error: " << errno << std::endl;
      return STOP_CAPTURE_FAILED;
    }
  }
  use_threading = false;
  return 0;
}

bool CameraStreamer::set_format(struct v4l2_format new_fmt) {
  bool was_running = false;
  is_initialized = false;

  if(is_streaming) {
    was_running = true;
    stop_capture();
  }
  if(!free_buffers())
    return false;

  CLEAR(fmt);
  fmt.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  fmt.fmt.pix.height = new_fmt.fmt.pix.height;
  fmt.fmt.pix.width = new_fmt.fmt.pix.width;
  fmt.fmt.pix.pixelformat = new_fmt.fmt.pix.pixelformat;
  if(-1 == xioctl(id, VIDIOC_S_FMT, &fmt)) {
    SPRINT("VIDIOC_S_FMT");
    return false;
  }

  if(method == V4L2_MEMORY_MMAP) {
    if(!init_mmap()) {
      return false;
    }
  }

  if(was_running) {
    start_capture();
  }

  return true;
}

bool CameraStreamer::get_format(struct v4l2_format *get_fmt) {
  get_fmt->fmt.pix = fmt.fmt.pix;
  return true;
}

bool CameraStreamer::read_gray_img(cv::Mat &gry_img) {
  bool ret = false;
  if(is_streaming) {
    cv::Mat bayer_image;
    struct timeval local_trig_time;
    gettimeofday(&local_trig_time, NULL);

    cap_lock();
    do {
      usleep(500);
      ret = img_dqueue(bayer_image, local_trig_time);
    }
    while(!ret && is_streaming); //run as long it succeed & capture is enabled.
    cap_unlock();

    if (ret) {
      if(white_balance_enabled) {
        bayer_image.setTo(lowVal, bayer_image < lowVal);
        bayer_image.setTo(highVal, bayer_image > highVal);
        normalize(bayer_image, bayer_image, 0, 255, cv::NORM_MINMAX);
      }
      cvtColor(bayer_image, gry_img, bayer2gray);
    }
  }

  return ret;
}

bool CameraStreamer::read_rgb_img(cv::Mat &rgb_img) {
  bool ret = false;
  if(is_streaming) {
    cv::Mat bayer_image;
    struct timeval local_trig_time;
    gettimeofday(&local_trig_time, NULL);

    cap_lock();
    do{
      usleep(500);
      ret = img_dqueue(bayer_image, local_trig_time);
    }
    while(!ret && is_streaming); //run as long it succeed & capture is enabled.
    cap_unlock();

    if (ret) {
      if(white_balance_enabled) {
        bayer_image.setTo(lowVal, bayer_image < lowVal);
        bayer_image.setTo(highVal, bayer_image > highVal);
        normalize(bayer_image, bayer_image, 0, 255, cv::NORM_MINMAX);
        cvtColor(bayer_image, rgb_img, bayer2rgb);
      }
      else if((sensor_model == MT9V024_SNSR) && (!Auto_DGain_enabled))
        cvtColor_mod(bayer_image, rgb_img, 0, bayer2rgb, bcf);
      else
        cvtColor(bayer_image, rgb_img, bayer2rgb);
    }
  }
  return ret;
}

bool CameraStreamer::read(cv::Mat &gry_img, cv::Mat &rgb_img) {
  bool ret = false;
  if(is_streaming) {
    cv::Mat bayer_image;
    struct timeval local_trig_time;
    gettimeofday(&local_trig_time, NULL);

    cap_lock();
    do {
      usleep(500);
      ret = img_dqueue(bayer_image, local_trig_time);
    }
    while(!ret && is_streaming); //run as long it succeed & capture is enabled.
    cap_unlock();

    if (ret) {
      if(white_balance_enabled) {
        bayer_image.setTo(lowVal, bayer_image < lowVal);
        bayer_image.setTo(highVal, bayer_image > highVal);
        normalize(bayer_image, bayer_image, 0, 255, cv::NORM_MINMAX);
      }
      cvtColor(bayer_image, gry_img, bayer2gray);
      if((sensor_model == MT9V024_SNSR) && (!Auto_DGain_enabled))
        cvtColor_mod(bayer_image, rgb_img, 0, bayer2rgb, bcf);
      else
        cvtColor(bayer_image, rgb_img, bayer2rgb);
    }
  }

  return ret;
}

void CameraStreamer::cap_lock() {
  //Lock mutex to signal capture_loop thread
  if(use_threading) {
    pthread_mutex_lock(&trig_mutex);
    set_time = true;
    pthread_mutex_unlock(&trig_mutex);
    usleep(500);
  }
}

void CameraStreamer::cap_unlock() {
  if(use_threading) {
    pthread_mutex_lock(&trig_mutex);
    set_time = false;
    pthread_mutex_unlock(&trig_mutex);
  }
}

void CameraStreamer::capture_loop(void) {
  cv::Mat temp_img;
  struct timeval local_trig_time;
  bool is_snap = false;
  if(use_threading) {
    while(is_streaming) {
      //Signal time from Trigger function
      pthread_mutex_lock(&trig_mutex);
      is_snap = set_time;
      pthread_mutex_unlock(&trig_mutex);
      if(!is_snap) {
        local_trig_time.tv_sec = 0;
        img_dqueue(temp_img, local_trig_time);
      }
      usleep(500);
    }
  }
}

void CameraStreamer::capture_loop_poll(void) {
  struct timeval local_trig_time;
  cv::Mat temp_img;
  bool is_snap = false;
  if(use_threading) {
    while(is_streaming) {
      pthread_mutex_lock(&trig_mutex);
      is_snap = set_time;
      pthread_mutex_unlock(&trig_mutex);
      if(!is_snap) {
        local_trig_time.tv_sec = 0;
        img_dqueue(temp_img, local_trig_time);
      }
    }
  }
}

void CameraStreamer::allocate_buffers() {
  img_buffers = (img_buffer*)malloc(sizeof(img_buffer) * buffer_count);
}

void CameraStreamer::relieve_buffers() {
  for (int i = 0; i < buffer_count; i++) {
    munmap(img_buffers[i].data, img_buffers[i].len);
  }
  free(img_buffers);
  img_buffers = NULL;
}

bool CameraStreamer::init_mmap() {
  CLEAR(req_buffers);
  req_buffers.count = buffer_count;
  req_buffers.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  req_buffers.memory = V4L2_MEMORY_MMAP;

  if (-1 == xioctl(id, VIDIOC_REQBUFS, &req_buffers)) {
    if (EINVAL == errno) {
      SPRINT("VIDIOC_REQBUFS-EINVAL");
    }
    else {
      SPRINT("VIDIOC_REQBUFS-UNKNOWN");
    }
    return false;
  }

  if (req_buffers.count < 2) {
    SPRINT("VIDIOC_REQBUFS-ALLOCATION");
    return false;
  }

  if (img_buffers == NULL){
    allocate_buffers();
  }

  for (uint32_t n_buffers = 0; n_buffers < req_buffers.count; ++ n_buffers) {
    CLEAR(v4l_buffer);

    v4l_buffer.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    v4l_buffer.memory = V4L2_MEMORY_MMAP;
    v4l_buffer.index = n_buffers;

    if (-1 == xioctl(id, VIDIOC_QUERYBUF, &v4l_buffer)) {
      SPRINT("VIDIOC_QUERYBUF-ALLOCATION");
      return false;
    }
    img_buffers[n_buffers].len = v4l_buffer.length;
    img_buffers[n_buffers].data = (char*)mmap(NULL /* start anywhere */, v4l_buffer.length,
    PROT_READ | PROT_WRITE /* required */,
    MAP_SHARED /* recommended */, id, v4l_buffer.m.offset);

    if (MAP_FAILED == img_buffers[n_buffers].data) {
      SPRINT("MAP_FAILED");
      return false;
    }
  }
  is_initialized = true;
  return true;
}

bool CameraStreamer::v4l2_select() {
  int retry = 3;
  unsigned int count = 5;
  while(count--) {
    for (;;) {
      fd_set fds;
      struct timeval tv;
      FD_ZERO(&fds);
      FD_SET(id, &fds);
      tv.tv_sec = 0;
      tv.tv_usec = 1000;
      int r = select(id + 1, &fds, NULL, NULL, &tv);
      if(-1 == r) {
        SPRINT("v4l2_select-SELECT");
        return false;
      }
      if(0 == r) {
        SPRINT("v4l2_select-TIMEOUT");
        if (retry-- < 0) {
          SPRINT("v4l2_select-RETRY LIMIT REACHED");
          SPRINT("v4l2_select-REINITIALIZING");
          reinit_device();
          return false;
        }
        break;
      }
      if(1 == r) {
        return true;
      }
    }
  }
}

bool CameraStreamer::v4l2_poll() {
  bool ret = false;
  struct pollfd my_poll;
  my_poll.fd = id;
  my_poll.events = POLL_IN;
  my_poll.revents = 0;
  if (poll(&my_poll, 1,  1) <= 0) {
    //Poll failed after timeout. continue
    std::cout << "poll failed" << std::endl;
    goto out;
  }
  if (my_poll.revents & POLL_IN) {
    lseek(my_poll.fd, 0, SEEK_SET);
    ret = true;
  }
  out:
    return ret;
}

bool CameraStreamer::img_dqueue(cv::Mat &temp_img, struct timeval trig_time) {
  bool ret = false;
  CLEAR(v4l_buffer);
  v4l_buffer.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
  v4l_buffer.memory = V4L2_MEMORY_MMAP;

  if (-1 == xioctl(id, VIDIOC_DQBUF, &v4l_buffer)) {
    switch (errno) {
      case EAGAIN:
        return ret;

      case EIO:
        /* Could ignore EIO, see spec. */

        /* fall through */

      default:
        SPRINT("VIDIOC_DQBUF-ERROR");
        return ret;
    }
  }

  assert(v4l_buffer.index < buffer_count);

  img_buffers[v4l_buffer.index].len = v4l_buffer.bytesused;
  if (-1 == xioctl(id, VIDIOC_QBUF, &v4l_buffer)) {
    SPRINT("VIDIOC_QBUF");
    return ret;
  }

  if(v4l_buffer.bytesused <= 0) {
    return ret;
  }

  if(set_time) {
    long int diff = (v4l_buffer.timestamp.tv_sec - trig_time.tv_sec) * 1000000 + v4l_buffer.timestamp.tv_usec - trig_time.tv_usec;
    if(diff > 0) {
      temp_img = cv::Mat(cv::Size(fmt.fmt.pix.width, fmt.fmt.pix.height), pix_type);
      memcpy((void*)temp_img.data, (void*)img_buffers[v4l_buffer.index].data, img_buffers[v4l_buffer.index].len);
      ret = true;
    }
  }
  else if(trig_time.tv_sec != 0) {//Continuous capture
    temp_img = cv::Mat(cv::Size(fmt.fmt.pix.width, fmt.fmt.pix.height), pix_type);
    memcpy((void*)temp_img.data, (void*)img_buffers[v4l_buffer.index].data, img_buffers[v4l_buffer.index].len);
    ret = true;
  }//trig_time.tv_sec == 0 is dummy dqueue function. to discard unwanted frames in long ontime triggers (low speed)
  return ret;
}

bool CameraStreamer::free_buffers() {
  CLEAR(v4l_buffer);
  for(unsigned int i = 0; i < buffer_count; i++) {
    v4l_buffer.type = V4L2_BUF_TYPE_VIDEO_CAPTURE;
    v4l_buffer.memory = V4L2_MEMORY_MMAP;
    v4l_buffer.index = i;
    if (-1 == xioctl(id, VIDIOC_DQBUF, &v4l_buffer)) {
      switch (errno) {
      case EAGAIN:
        return false;

      case EIO:
        /* Could ignore EIO, see spec. */

        /* fall through */

      default:
        std::cout << "Error: VIDIOC_DQBUF" << std::endl;
        return false;
      }
    }
  }
  return true;
}

int nuera::xioctl(int fh, unsigned long int request, void *arg) {
  int r;

  do {
    r = ioctl(fh, request, arg);
  } while (-1 == r && EINTR == errno);

  return r;
}

int nuera::get_cv_type(uint32_t format) {
  int type = 0;
  switch(format) {
    case V4L2_PIX_FMT_RGB32:
      type = CV_8UC3;
      break;

    case V4L2_PIX_FMT_YUYV:
      type = CV_8UC2;
      break;

    case V4L2_PIX_FMT_MJPEG:

    case V4L2_PIX_FMT_GREY:

    case V4L2_PIX_FMT_SBGGR8:
      type = CV_8UC1;
      break;

    default:
      type = CV_8UC1;
      break;
  }
  return type;
}

int nuera::query_sensor(int bus_id, int slave_address, int buf_length) {
  int file_id;
  char filename[100];
  unsigned char buf[buf_length];
  buf[0] = 0x00;
  buf[1] = 0x00;

  sprintf(filename, "/dev/i2c-%d", bus_id);

  if((file_id = open(filename, O_RDONLY)) < 0)
    return -1;

  if(ioctl(file_id, I2C_SLAVE_FORCE, slave_address) < 0)
    return -1;

  if(read(file_id, buf, buf_length) != buf_length)
    return -1;

  return 0;
}

void trigger_capture_loop(CameraStreamer *cam) {
  SPRINT("Capture Loop started");
  cam->capture_loop();
  SPRINT("Capture Loop stopped");
}

