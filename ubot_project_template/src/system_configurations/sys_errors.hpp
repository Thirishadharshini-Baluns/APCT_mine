/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : sys_config
 * @Author      : Viswakumaran Boopathi
 * @Description : Constants defining the list of System Errors
 */
/**************************************************************************************************/

#ifndef NUERA_SYSTEM_CONFIGURATIONS_SYS_ERRORS_HPP_
#define NUERA_SYSTEM_CONFIGURATIONS_SYS_ERRORS_HPP_

//-------- System Errors --------------- err no---//

// Camera Control Errors
#define INIT_CAM_FAILED                   -11
#define REINIT_CAM_FAILED                 -12
#define CONFIG_CAM_FAILED                 -13
#define START_CAPTURE_FAILED              -14
#define STOP_CAPTURE_FAILED               -15

// System Config Errors
#define SYS_XML_PARSE_FAILED              -21
#define SYS_XML_NULL_DOC                  -22
#define SYS_XML_NULL_ROOT                 -23
#define SYS_XML_WRONG_ROOT                -24
#define SYS_CONFIG_LOAD_FAILED            -25
#define SYS_SENSOR_CONFIG_WRITE_FAILED    -26
#define SYS_NETWORK_CONFIG_WRITE_FAILED   -27
#define SYS_PERIPH_CONFIG_WRITE_FAILED    -28
#define SYS_CAM_INFO_UPDATE_FAILED        -29
#define SYS_CONFIG_RESET_FAILED           -29

// Application Config Errors
#define APP_XML_PARSE_FAILED              -31
#define APP_XML_NULL_DOC                  -32
#define APP_XML_NULL_ROOT                 -33
#define APP_XML_WRONG_ROOT                -34
#define APP_CONFIG_LOAD_FAILED            -35
#define APP_CONFIG_UPDATE_FAILED          -36
#define APP_CONFIG_RESET_FAILED           -37
#define APP_PROCESS_CMD_FAILED            -38
#define APP_VARIABLE_RECORD_FAILED        -39

// Serial Port Errors
#define SERIAL_PORT_OPEN_FAILED           -41
#define SERIAL_GET_ATTR_FAILED            -42
#define SERIAL_SET_ATTR_FAILED            -43
#define SERIAL_CLOSE_PORT_FAILED          -44

// Command Response Errors
#define INVALID_COMMAND                   -51
#define INVALID_SUB_COMMAND               -52
#define INVALID_IMAGE_SIZE                -53
#define INVALID_PARAM_VALUE               -54
#define INVALID_ID                        -55

// Update Config Errors
#define UPDATE_NETWORK_CONFIG_FAILED      -56
#define RECEIVE_PARAMETER_FAILED          -57
#define ENCODER_CONFIG_UPDATE_FAILED      -58

// OpenCV Error/Exception
#define OPENCV_ERROR_EXCEPTION            -59

#endif // NUERA_SYSTEM_CONFIGURATIONS_SYS_ERRORS_HPP_
