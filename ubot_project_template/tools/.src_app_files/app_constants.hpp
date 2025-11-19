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
#define APP_VERSION 1.0.0
// APP_CONSTANTS Version definition ends here

//#define ENABLE_APP_DEBUG    // Un-comment to Enable APP level debug message

//#define ENABLE_MONOCHROME   // Un-comment to get Monochrome image as input for process_image()

//#define ENABLE_MODBUS       // Un-comment to enable Modbus communication
// MODBUS Communication parameters
#define MB_IP_ADDRESS  "192.168.2.111"
#define MB_PORT 502


//#define ENABLE_CUSTOM_TCP   // Un-comment to enable custom TCP communication calls
// Custom TCP server configs
#define PORT_NO   7894
#define BUF_SIZE  1024
#define TIMEOUT   50


/**
 * Total No. of APP variables to be declared or defined under app_configs section in the XML file.
 * This variable should be updated properly so as to avoid Errors while loading the variable values
 * from the XML file.
 */
 // APP_CONSTANTS variable count section starts here
#define TOTAL_APP_VARIABLES 5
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

// APP_CONSTANTS custom variable section ends here


/**
 * Total No. of ROI's to be declared or defined under roi_selection section in the XML file.
 * This variable should be updated properly so as to avoid Errors while loading the values
 * from the XML file.
 */
 // APP_CONSTANTS ROI count section starts here
#define TOTAL_NO_OF_ROI 2
// APP_CONSTANTS ROI count section ends hereds

/**
 * ROI reference ID for easy access while implementation.
 * Note: ID should always start with 0.
 */
// APP_CONSTANTS custom ROI section starts here
#define ROI_1 0
#define ROI_2 1
// APP_CONSTANTS custom ROI section ends heres


#endif // NUERA_APPLICATAION_CONFIGURATIONS_APP_CONSTANTS_HPP_
