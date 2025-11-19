/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies
 */
/**************************************************************************************************/

#ifndef NUERA_IMAGE_PROCESSING_PROCESS_IMAGE_HPP_
#define NUERA_IMAGE_PROCESSING_PROCESS_IMAGE_HPP_

#include <opencv2/opencv.hpp>

#include "application_configurations/app_variables.hpp"

//#define ENABLE_IMSHOW
#ifdef ENABLE_IMSHOW
#define IMSHOW(a,b) cv::imshow(a,b);cv::waitKey(15);
#else
#define IMSHOW(a,b) while(false);
#endif
// constants for color selection
#define COLOR_RED	  cv::Scalar(0,0,255)
#define COLOR_GREEN	cv::Scalar(0,255,0)
#define COLOR_BLUE	cv::Scalar(200,0,0)

enum output_1_state {
  HIGH_on_Successful_Matching,
  LOW_on_Successful_Matching,
  HIGH_on_Matching_Failure,
  LOW_on_Matching_Failure,
};

enum output_2_state {
  HIGH_on_Alignment_Failure,
  LOW_on_Alignment_Failure,
};


/**
 * @breif   Function which is meant for initializing Image processing related variables
 *
 * This function will be called whenever the system boots-up
 *
 * @param   app_variables, a pointer to the app_configs structure which contains the APP variables
 * @return  int, return 0 on success or error code(mostly -1) on failure
 */
int init_image_processing(struct nuera::app_configs *app_variable);

/**
 * @breif   Function which is meant for re-initializing Image processing related variables
 *
 * This function will be called whenever any change/update in the Application variables.
 *
 * @param   app_variables, a pointer to the app_configs structure which contains the APP variables
 * @return  int, return 0 on success or error code(mostly -1) on failure
 */
int reinit_image_processing(struct nuera::app_configs *app_variable);

/**
 * @brief   Function which processes the input image and produces the results
 *
 * This function is responsible for carrying out the core image processing sequence. All the
 * necessary pre-processing, Core Image processing algorithms and post-processing steps should
 * be implemented inside this function. Also, necessary GPO operations can also be performed.
 *
 * @param   input_image, the Mat image buffer containing the captured image(mostly RGB image)
 * @param   app_variable, a pointer to the app_configs structure containing the latest APP variables
 * @return  Mat, output image which should be displayed in the Web-GUI or sent to TCP Image client
 */
cv::Mat process_image(cv::Mat &input_image, struct nuera::app_configs *app_variable, std::string &result, std::string &report, std::string &result_out);

/**
 * @brief   Performs the exit sequence of operations related to Image processing
 *
 * Add necessary closure/exit sequences necessary for relieving the memory and hardware controls
 */
void exit_image_processing();

/**
 * @brief   A sample function which calculates the brightness factor of the input image
 *
 * @param   frame, a Mat image for which the brightness factor should be calculated
 * @param   roi, the region of interest in the form of OpenCV Rect
 * @return  double, the calculated brightness value
 */
double get_brightness(const cv::Mat& frame, cv::Rect roi);


#endif // NUERA_IMAGE_PROCESSING_PROCESS_IMAGE_HPP_
