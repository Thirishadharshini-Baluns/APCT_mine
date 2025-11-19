/**************************************************************************************************/
/*
 * Soliton Technologies Pvt. Ltd. All rights reserved (c).
 * Project      : NUERA
 * Module       : app_configs
 * Author       : Viswakumaran Boopathi
 * Description  : variables necessary for storing application parameters
 */
/**************************************************************************************************/

#ifndef NUERA_APPLICATAION_CONFIGURATIONS_APP_VARIABLES_HPP_
#define NUERA_APPLICATAION_CONFIGURATIONS_APP_VARIABLES_HPP_

#include "application_configurations/app_constants.hpp"

#include <string>
#include <opencv2/opencv.hpp>


#ifdef ENABLE_APP_DEBUG
#define APRINT(a) std::cout << "[APP] " << a << std::endl;
#else
#define APRINT(a) while(false);
#endif

namespace nuera {

// structure used to store the id and data for Web-GUI update
struct data_pair {
  int id;
  std::string data;
};

/**
 * Structure which contains the variables necessary for Application execution.
 * Any variable needed for application or which should be made configurable from the Web-GUI can be
 * added as a member of this structure so that it can be accessed easily.
 */
typedef struct app_configs {
// APP_CONFIGS custom variable section starts here
int img_display = 0;
int Rotate_img = 0;
int check_for = 0;
int flagging_thresh_value = 50;
int flagging_area = 220;
int width_threshold_variation = 5;
int Hue_value = 10;
int Saturation_value = 100;
int Luminance_value = 160;
int shift_value = 1;
int extra_ejection = 220;
int first_hour = 06;
int first_min = 30;
int second_hour = 15;
int second_min = 00;
int third_hour = 23;
int third_min = 00;
int algo = 0;
int width_result = 0;
float angle_result = 0.5;
int wander_result = 0;
std::string job_cfg = "Default";
std::string change_name = "Default";
std::string current_job = "Default";
bool load_job = false;
bool save_job = false;
int output1_active_state = 0;
int output1_active_time = 3;
int output2_active_state = 0;
int output2_active_time = 3;
int threshold_type = 0;
int threshold_value = 50;
int no_of_pass = 0;
int no_of_fail = 0;
int cycle_speed = 0;
// APP_CONFIGS custom variable section ends here


// QUICK_MENU custom variable section starts here
int image_to_display = 0;
bool update_template = false;
int wander_var = 220;
int wander_ref = 220;
int min_diff_angle = 5;
int least_diff_angle = 220;
int width_var = 220;
int width_ref = 220;
bool width_check = 0;
bool wander_check = 0;
bool angle_check = 0;
bool flag_check = 0;
bool print_counter = 0;
bool reset_counter = false;
bool calib_update = false;
bool fail_out = 0;
bool log_img = 0;
bool log_good = 0;
int Save_Raw = 0;
bool send_mail = false;
bool debug = 0;
// QUICK_MENU custom variable section ends here


/******** DO NOT REMOVE OR EDIT BELOW CONTENTS ********/
/* ROI section */
  cv::Rect    roi[TOTAL_NO_OF_ROI]= {};

/* SERIAL Data */
  std::vector <std::string> serial_data;

/* TCP Data */
  std::vector <data_pair> tcp_data;

/* Flag to notify that APP Variable to be Saved */
  bool variable_should_be_saved = false;

}app_configs;

}
#endif // NUERA_APPLICATAION_CONFIGURATIONS_APP_VARIABLES_HPP_
