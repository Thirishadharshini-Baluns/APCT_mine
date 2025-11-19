/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies.

 */
/**************************************************************************************************/

#ifndef NUERA_APPLICATION_APPLICATION_HPP_
#define NUERA_APPLICATION_APPLICATION_HPP_

#include "application_configurations/app_variables.hpp"

#include <opencv2/opencv.hpp>

// error log info
typedef struct error_log {
  int id = 0;
  std::string msg = "";
};


/**
 * @brief   Initializer of Software variables and Hardware modules
 *
 * Reads required configurations from XML file, initializes corresponding variables, configures
 * the hardware parameters using the variables accordingly. Any errors during the initialization
 * will get caught in err_log. Updates the SYSTEM and USER LED's based on the initialization status.
 */
void initialize_settings(void);

/**
 * @brief   Executes the Application routine
 *
 * Captures the image from the Sensor and uses it for Image Processing. Then broadcasts results
 * to corresponding clients(TCP(image&data)/MODBUS/SERIAL).
 *
 * @param   caller_id, accepts an integer as reference to id the caller
 */
void application(int caller_id);

/**
 * @brief   Manages the application when in Continuous Capture Mode
 *
 * Iterates the application routine indefinitely when in Continuous Capture mode and sleeps
 * indefinitely when in Trigger Capture mode.
 */
void manage_application(void);

/**
 * @brief   Manages the Command reception and acknowledgments
 *
 * Accepts connection from Command client and receives commands if any, then processes them and
 * take necessary actions and finally acknowledges. Maintains the connection and will re-establish
 * the connection if there is any disruption in the existing connection or closed by the other end.
 */
void manage_cmd_srvr(void);

/**
 * @brief   Manages the Image server by sending resultant/processed images to TCP Client.
 *
 * Accepts connection from Image client and sends images in compressed JPEG format which is
 * achieved using IPU & VPU based JPEG encoding. Will disconnect after the transmission and
 * waits for next command.
 */
void manage_img_srvr(void);

/**
 * @brief   Manages the Data server by sending resultant/processed data to TCP Client
 *
 * Accepts connection from Data client and sends the data whenever required. Maintains the
 * connection and will re-establish the connection if there is any disruption in the existing
 * connection or the connection is closed by the other end.
 */
void manage_data_srvr(void);

/**
 * @brief   Manages support activities as per the functionalities added to it
 *
 * Saves the list of images in the defined extension without disrupting the primary application routine.
 * Any other tertiary and non-critical actions can be handled in this function.
 */
void manage_support(void);

/**
 * @brief   Pushes Image to the Image server pipeline after validation
 *
 * Validates the input image for the desired resolution and type. If it matches the IPU&VPU
 * configuration, then copies the data into IPU input buffer. Otherwise, IPU&VPU will be
 * configured based on the new resolution. Also converts image to RGB format if it is not already
 * an RGB image as the IPU is configured to accept RGB image as input.
 *
 * @param   image, a Mat image which needs to be compressed into JPEG format and sent to the client
 */
void send_tcp_image(const cv::Mat &image);

/**
 * @brief   Pushes the character data to the Serial pipeline
 *
 * @param   serial_data, a string data which needs to be sent to Serial client
 */
void send_serial_data(const std::string &serialdata);

/**
 * @brief   Pushes the status message to the Data server pipeline
 *
 * The status message which should be displayed under the Image canvas in the Web-GUI should be
 * pushed to the pipeline using this function.
 *
 * @param   msg, a string message which needs to be displayed
 */
void update_status(std::string msg);

/**
 * @brief   Pushes the Data and the corresponding ID to the Data server pipeline
 *
 * The parameter id and the value which needs to be updated in the Web-GUI can be pushed to the
 * pipeline using this function.
 *
 * @param   data, a pointer to data_pair structure containing parameter id(int) and value(string)
 */
void send_tcp_data(std::vector<nuera::data_pair> *data);

/**
 * @brief   Pushes the image which needs to be saved along with the desired file name
 *
 * @param   name, a string file name under which the image should be saved
 * @param   image, a Mat image which needs to be saved
 *
 */
void save_image(std::string name, const cv::Mat &image);

/**
 * @brief   Initializes the IPU & VPU for JPEG encoding
 *
 * Allocates the required memory for the input and output buffers and also the internal parameters
 * for proper IPU & VPU conversions.
 *
 * @param   width, an integer representing the width of the input image
 * @param   height, an integer representing the height of the input image
 * @param   channels, an integer representing the no. of channels
 * @param   quality, an integer to decide the compression quality factor
 */
void init_jpeg_encoder(int width, int height, int channels, int quality);

/**
 * @brief   Re-initializes the IPU & VPU for JPEG encoding
 *
 * @param   width, an integer representing the width of the input image
 * @param   height, an integer representing the height of the input image
 * @param   channels, an integer representing the no. of channels
 * @param   quality, an integer to decide the compression quality factor
 */
void reinit_jpeg_encoder(int width, int height, int channels, int quality);

/**
 * @brief   Shuts down IPU & VPU processes and relieves the allocated memory
 */
void exit_jpeg_encoder(void);

int update_encoder_interface_module(void);

void char2short(unsigned char* pchar, unsigned short* pshort);

/**
 * @brief   Shuts down the application by setting appropriate flags and calling necessary
 * closure functions
 *
 * This function will get called whenever any critical/predefined error occurs. Add any critical
 * function calls/sequences to be made inside this function for proper hardware shutdown.
 *
 * @param   signum, an integer representing the signal number
 */
void exit_application(int signum);

/**
 * @brief Handles the exceptions/errors occurs in OpenCV modules
 *
 * Any other steps/procedures for handling OpenCV errors can be added as per necessity.
 * Note: Should not be called explicitly
 */
int opencv_error_handler(int status, const char* func_name, const char* err_msg,
                                        const char* file_name, int line, void*);

#endif // NUERA_APPLICATION_APPLICATION_HPP_
