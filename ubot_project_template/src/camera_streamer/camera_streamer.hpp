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

#ifndef NUERA_CAMERA_STREAMER_CAMERA_STREAMER_HPP_
#define NUERA_CAMERA_STREAMER_CAMERA_STREAMER_HPP_

#include "camera_streamer/img_sensors.hpp"

#include <fcntl.h>
#include <linux/videodev2.h>
#include <thread>
#include <opencv2/opencv.hpp>

#include "user_include/color.hpp"


#define BPP_TO_BYTE(_bpp)	(((_bpp) + 7) / 8)

#define TRIGGER_TIMEOUT 200 // time in ms


namespace nuera {
	/**
   * @brief   Structure which is meant for storing image data
   */
	typedef struct img_buffer
	{
		unsigned int len;       ///< For storing length of the data
		char *data;             ///< Pointer to the data buffer
	}img_buffer;

  /**
   * @brief   Class which can be used for Configuring and Controlling the Sensor
   */
  class CameraStreamer {
  public:
    /**
     * @brief   Enum containing types of Sensors supported (so far)
     */
    enum snsr_type
    {
      MT9V024_SNSR,
      AR0134_SNSR,
    };


    /**
     * @brief   Enum containing ports available in the order of I2C bus number
     */
    enum port_no
    {
      PARALLEL_1 = 1,
      PARALLEL_2 = 2,
      MIPI_1 = 3,
    };

    /** sensor settings **/
    ImageSensor *sensor;

    /**
     * @brief   Constructor for CameraStreamer
     *
     * @param   port is an enum, port number to which the sensor is connected
     */
    CameraStreamer(port_no port);

    /**
     * @brief   Destructor for CameraStreamer
     */
    ~CameraStreamer();

    /**
     * @brief   Initializes the Sensor with given set of parameters
     *
     * @param   sensor, a structure, which has the sensor parameters
     * @param   capture_timeout, an unsigned int, timeout while attempting a capture
     * @param   pxl_fmt, an uint32_t, pixel format
     * @return  int, 0 on success or error code on failure
     */
    int init_device(struct sensor_config *sensor, unsigned int capture_timeout, uint32_t pxl_fmt);

    /**
     * @brief   Configures the Sensor with given set of parameters
     *
     * @param   sensor, a structure, which has the sensor parameters
     * @return  int, 0 on success or error code on failure
     */
    int configure_sensor(struct sensor_config *sensor);

    /**
     * @brief   Re-initializes the Sensor with existing parameters
     *
     * @return  int, 0 on success or error code on failure
     */
    int reinit_device(void);

    /**
     * @brief   Starts the Capture after performing necessary buffer allocations
     *
     * @return  int, 0 on success or error code on failure
     */
    int start_capture(void);

    /**
     * @brief   Stops the Capture
     *
     * @return  int, 0 on success or error code on failure
     */
    int stop_capture(void);

    /**
     * @brief   Reads image into the buffer in Grayscale
     *
     * @param   gry_img, a Mat, buffer to retrieve captured image in Grayscale format
     * @return  boolean, true on success or false on failure
     */
    bool read_gray_img(cv::Mat &gry_img);

    /**
     * @brief   Reads image into the buffer in RGB
     *
     * @param   rgb_img, a Mat, buffer to retrieve captured image in RGB format
     * @return  boolean, true on success or false on failure
     */
    bool read_rgb_img(cv::Mat &rgb_img);

    /**
     * @brief   Reads image into the buffer in RGB
     *
     * @param   gry_img, a Mat, buffer to retrieve captured image in Grayscale format
     * @param   rgb_img, a Mat, buffer to retrieve captured image in RGB format
     * @return  boolean, true on success or false on failure
     */
    bool read(cv::Mat &gry_img, cv::Mat &rgb_img);

    /**
     * @brief   Captures the image and fills the buffer continuously
     */
    void capture_loop(void);

    /**
     * @brief   Captures the image and fills the buffer continuously using poll method
     */
    void capture_loop_poll(void);

    /**
     * @brief   Sets sensor Exposure mode to Automatic
     */
    void set_exposure_mode_to_automatic();

    /**
     * @brief   Sets sensor Exposure mode to Manual
     */
    void set_exposure_mode_to_manual();

    /**
     * @brief   Sets sensor Exposure time(valid only if Exposure is set to Manual)
     *
     * @param   time_in_ms, a float which determines the sensor exposure time in milliseconds
     */
    void set_exposure_time(float time_in_ms);

    /**
     * @brief   Sets sensor Analog Gain control to Automatic
     */
    void set_analog_gain_to_automatic();

    /**
     * @brief   Sets sensor Analog Gain control to Manual
     */
    void set_analog_gain_to_manual();

    /**
     * @brief   Sets sensor Analog Gain value(valid only when Analog Gain is set to Manual)
     *
     * @param   analog_gain, a float which determines the sensor analog gain
     */
    void set_analog_gain(float analog_gain);

    /**
     * @brief   Sets sensor Analog Gain value(valid only when Analog Gain is set to Manual)
     *
     * @param   start_x, an integer which determines the starting pixel position in the X-axis
     * @param   start_y, an integer which determines the starting pixel position in the Y-axis
     * @param   width, an integer which determines the width of the image captured by sensor
     * @param   height, an integer which determines the height of the image captured by sensor
     */
    void set_resolution(int start_x, int start_y, int width, int height);

    /**
     * @brief   Sets sensor Digital Gain control to Automatic
     */
    void set_digital_gain_to_automatic();

    /**
     * @brief S ets sensor Digital Gain control to Manual
     */
    void set_digital_gain_to_manual();

    /**
     * @brief   Sets sensor Digital Green1 Gain value(valid only when Digital Gain is set to Manual)
     *
     * @param   green_gain, a float which determines the sensor digital Green gain
     */
    void set_digital_gain_green(float green_gain);

    /**
     * @brief   Sets sensor Digital Blue Gain value(valid only when Digital Gain is set to Manual)
     *
     * @param   blue_gain, a float which determines the sensor digital Blue gain
     */
    void set_digital_gain_blue(float blue_gain);

    /**
     * @brief   Sets sensor Digital Red Gain value(valid only when Digital Gain is set to Manual)
     *
     * @param   red_gain, a float which determines the sensor digital Red gain
     */
    void set_digital_gain_red(float red_gain);

    /**
     * @brief   Sets sensor Digital Green2 Gain value(valid only when Digital Gain is set to Manual)
     *
     * @param   green2_gain, a float which determines the sensor digital Green2 gain
     */
    void set_digital_gain_green2(float green2_gain);

    /**
     * @brief   Sets sensor in Continuous capture mode
     */
    void set_capture_mode_to_continuous();

    /**
     * @brief   Sets sensor in Snapshot/Trigger capture mode
     */
    void set_capture_mode_to_snapshot();

    /**
     * @brief   Queries whether sensor Exposure mode is set to Automatic
     *
     * @return  boolean, true if Auto Exposure is enabled, false otherwise
     */
    bool is_exposure_mode_automatic();

    /**
     * @brief   Queries for sensor Exposure time
     *
     * @return  float, exposure time in milliseconds
     */
    float get_exposure_time();

    /**
     * @brief   Queries whether sensor Analog Gain mode is set to Automatic
     *
     * @return  boolean, true if Auto Analog gain is enabled, false otherwise
     */
    bool is_analog_gain_automatic();

    /**
     * @brief  Queries for sensor Analog Gain
     *
     * @return float, Analog gain
     */
    float get_analog_gain();

    /**
     * @brief   Queries for sensor Row Pixel starting position
     *
     * @return  int, Row pixel starting position
     */
    int get_image_start_X();

    /**
     * @brief   Queries for sensor Column Pixel starting position
     *
     * @return  int, Column pixel starting position
     */
    int get_image_start_Y();

    /**
     * @brief   Queries for sensor image width
     *
     * @return  int, width
     */
    int get_image_width();

    /**
     * @brief   Queries for sensor image height
     *
     * @return  int, height
     */
    int get_image_height();

    /**
     * @brief   Queries whether sensor Digital Gain mode is set to Automatic
     *
     * @return  boolean, true if Auto Digital gain is enabled, false otherwise
     */
    bool is_digital_gain_automatic();

    /**
     * @brief   Queries for sensor Digital Green Gain
     *
     * @return  float, Digital Green gain
     */
    float get_digital_gain_green();

    /**
     * @brief   Queries for sensor Digital Blue Gain
     *
     * @return  float, Digital Blue gain
     */
    float get_digital_gain_blue();

    /**
     * @brief   Queries for sensor Digital Red Gain
     *
     * @return  float, Digital Red gain
     */
    float get_digital_gain_red();

    /**
     * @brief   Queries for sensor Digital Green2 Gain
     *
     * @return  float, Digital Green2 gain
     */
    float get_digital_gain_green2();

    /**
     * @brief   Queries whether sensor is set to Snapshot/Trigger mode
     *
     * @return  boolean, true if Snapshot/Trigger mode is enabled, false otherwise
     */
    bool is_snapshot_mode_enabled();


  private:
    cv::Mat               neon_rgb;
    struct bayer_coef     bcf;
    bool   Auto_DGain_enabled;
#ifndef NEON_CONVERSION
    cv::ColorConversionCodes bayer2rgb    = cv::COLOR_BayerBG2RGB;
    cv::ColorConversionCodes bayer2gray   = cv::COLOR_BayerBG2GRAY;
#endif
    int id                                = -1;
    char *dev_name                        = NULL;
    unsigned int method                   = 0;
    unsigned int buffer_count             = 4;
    struct v4l2_requestbuffers req_buffers;
    struct v4l2_buffer v4l_buffer;
    struct v4l2_capability cap;
    struct v4l2_captureparm cap_parm;
    struct v4l2_format fmt;
    struct img_buffer *img_buffers 	      = NULL;
    unsigned int pix_type 					      = 0;
    unsigned int mode 							      = O_RDWR | O_NONBLOCK;
    unsigned int pixel_format 			      = V4L2_PIX_FMT_SBGGR8;
    bool is_initialized 						      = false;
    snsr_type sensor_model					      = MT9V024_SNSR;
    bool white_balance_enabled            = false;
    int lowVal                            = 30;
    int highVal                           = 230;
    std::thread *cap_thread;
    volatile bool use_threading			      = false;
    volatile bool is_streaming			      = false;
    pthread_mutex_t trig_mutex;
    volatile bool set_time;

    void cap_lock();
    void cap_unlock();
    /**
     * @brief   Creates the memory map and allocates the required buffers and memory
     *
     * @return  boolean, true on success or false on failure
     */
    bool init_mmap();

    /**
     * @brief   v4l2_select
     *
     * @return  boolean, true on success or false on failure
     */
    bool v4l2_select();

    /**
     * @brief   v4l2_poll
     *
     * @return  boolean, true on success or false on failure
     */
    bool v4l2_poll();

    /**
     * @brief   Dequeue one image from the image queue and fills the buffer
     *
     * @param   temp_img, a Mat buffer/container which should be filled with the dequeued image
     * @param   trig_time, a timeval structure, time at which trigger/invoke happened
     * @return  boolean, true on success or false on failure
     */
    bool img_dqueue(cv::Mat &temp_img, struct timeval trig_time);

    /**
     * @brief   Dequeue one image from the image queue and fills the buffer
     *
     * @param   raw_buf, a pointer to the uint8_t buffer/container for saving the image
     * @param   trig_time, a timeval structure, time at which trigger/invoke happened
     * @return  boolean, true on success or false on failure
     */
    bool img_dqueue(uint8_t *raw_buf, struct timeval trig_time);

    /**
     * @brief   Frees the memory by relieving the v4l2 buffers
     *
     * @return  boolean, true on success or false on failure
     */
    bool free_buffers();

    /**
     * @brief   Allocates necessary buffers
     */
    void allocate_buffers(void);

    /**
     * @brief   Frees the memory by relieving Mat image buffers
     */
    void relieve_buffers(void);

    /**
     * @brief   Sets v4l2 format
     *
     * @return  boolean, true on success or false on failure
     */
    bool set_format(struct v4l2_format);

    /**
     * @brief   Gets v4l2 format
     *
     * @return  boolean, true on success or false on failure
     */
    bool get_format(struct v4l2_format*);

    /**
     * @brief   Configures the Sensor with the given set of parameters
     *
     * @param   sensor, is a sensor_config structure, which holds the sensor parameters
     * @return  int, 0 on success or error code on failure
     */
    int configure_parameters(struct sensor_config *sensor);

    /**
     * @brief   Initializes bayer to RGB conversion parameters
     *
     * @param   width, is an unsigned int, which is the width of the image under conversion
     * @param   eight, is an unsigned int, which is the height of the image under conversion
     * @return  int, 0 on success or error code on failure
     */
    int init_bayer2rgb(unsigned int width, unsigned int height);

	};

  int xioctl(int fh, unsigned long int request, void *arg);
  int get_cv_type(uint32_t format);
  int query_sensor(int bus_id, int slave_address, int buf_length);

}

/**
 *  @brief    Capture loop for Camera streamer to run in separate thread
 *
 *  Don't Change anything here.
 */
void trigger_capture_loop(nuera::CameraStreamer *cam);



#endif // NUERA_CAMERA_STREAMER_CAMERA_STREAMER_HPP_

