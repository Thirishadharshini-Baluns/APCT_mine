/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : app_configs
 * @Author      : Viswakumaran Boopathi
 * @Description : constants to manage application configurations
 */
/**************************************************************************************************/

#ifndef NUERA_APPLICATAION_CONFIGURATIONS_APP_CONSTANTS_HPP_
#define NUERA_APPLICATAION_CONFIGURATIONS_APP_CONSTANTS_HPP_

// APP_CONSTANTS Version definition starts here
#define APP_VERSION "1.2.3"
// APP_CONSTANTS Version definition ends here

//#define ENABLE_APP_DEBUG    // Un-comment to Enable APP level debug message

//#define ENABLE_MONOCHROME   // Un-comment to get Monochrome image as input for process_image()

//#define ENABLE_MODBUS       // Un-comment to enable Modbus communication
// MODBUS Communication parameters
#define MB_IP_ADDRESS  "192.168.2.111"
#define MB_PORT 502


//#define ENABLE_CUSTOM_TCP   // Un-comment to enable custom TCP communication calls
// Custom TCP server configs
#define PORT_NO   7896
#define BUF_SIZE  1024
#define TIMEOUT   50


/**
 * Total No. of APP variables to be declared or defined under app_configs section in the XML file.
 * This variable should be updated properly so as to avoid Errors while loading the variable values
 * from the XML file.
 */
 // APP_CONSTANTS variable count section starts here
#define TOTAL_APP_VARIABLES 56
// APP_CONSTANTS variable count section ends here

 // APP_CONSTANTS indicators count section starts here
#define TOTAL_INDICATORS 0
// APP_CONSTANTS indicators count section ends here

/**
 * Sub-command ID's of individual controls as defined in the XML file under app_configs and
 * quick_menu section together in their defined order. Ensure that this ID is matching with
 * those defined in the XML file.
 * Note: ID should always start with 0.
 */
// APP_CONSTANTS custom variable section starts here
#define IMG_DISPLAY 28
#define ROTATE_IMG 45
#define CHECK_FOR 24
#define FLAGGING_THRESH_VALUE 44
#define FLAGGING_AREA 43
#define WIDTH_THRESHOLD_VARIATION 36
#define HUE_VALUE 9
#define SATURATION_VALUE 29
#define LUMINANCE_VALUE 8
#define SHIFT_VALUE 3
#define EXTRA_EJECTION 42
#define FIRST_HOUR 50
#define FIRST_MIN 51
#define SECOND_HOUR 52
#define SECOND_MIN 53
#define THIRD_HOUR 54
#define THIRD_MIN 55
#define ALGO 7
#define WIDTH_RESULT 0
#define ANGLE_RESULT 25
#define WANDER_RESULT 18
#define JOB_CFG 19
#define CHANGE_NAME 20
#define CURRENT_JOB 21
#define LOAD_JOB 22
#define SAVE_JOB 23
#define OUTPUT1_ACTIVE_STATE 10
#define OUTPUT1_ACTIVE_TIME 11
#define OUTPUT2_ACTIVE_STATE 12
#define OUTPUT2_ACTIVE_TIME 13
#define THRESHOLD_TYPE 26
#define THRESHOLD_VALUE 27
#define NO_OF_PASS 15
#define NO_OF_FAIL 16
#define CYCLE_SPEED 14
#define IMAGE_TO_DISPLAY 40
#define UPDATE_TEMPLATE 5
#define WANDER_VAR 30
#define WANDER_REF 31
#define MIN_DIFF_ANGLE 2
#define LEAST_DIFF_ANGLE 6
#define WIDTH_VAR 32
#define WIDTH_REF 33
#define WIDTH_CHECK 37
#define WANDER_CHECK 38
#define ANGLE_CHECK 39
#define FLAG_CHECK 46
#define PRINT_COUNTER 47
#define RESET_COUNTER 17
#define CALIB_UPDATE 48
#define FAIL_OUT 4
#define LOG_IMG 41
#define LOG_GOOD 34
#define SAVE_RAW 1
#define SEND_MAIL 49
#define DEBUG 35
// APP_CONSTANTS custom variable section ends here


/**
 * Total No. of ROI's to be declared or defined under roi_selection section in the XML file.
 * This variable should be updated properly so as to avoid Errors while loading the values
 * from the XML file.
 */
 // APP_CONSTANTS ROI count section starts here
#define TOTAL_NO_OF_ROI 4
// APP_CONSTANTS ROI count section ends hereds

/**
 * ROI reference ID for easy access while implementation.
 * Note: ID should always start with 0.
 */
// APP_CONSTANTS custom ROI section starts here

#define ROI_1 0
#define ROI_2 1
#define ROI_3 2
#define ROI_4 3
// APP_CONSTANTS custom ROI section ends heres


#endif // NUERA_APPLICATAION_CONFIGURATIONS_APP_CONSTANTS_HPP_
