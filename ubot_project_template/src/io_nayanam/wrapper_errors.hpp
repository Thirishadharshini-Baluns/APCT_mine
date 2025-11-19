/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : gpio
 * @Author      : Raja Balaji
 * @Description : constants containing list of errors to manage
 *                MSP430 IO operations
 */
/**************************************************************************************************/

#ifndef NUERA_IO_NAYANAM_WRAPPER_ERRORS_HPP_
#define NUERA_IO_NAYANAM_WRAPPER_ERRORS_HPP_


#define I2C_FILE_OPEN_FAILED  	-101
#define I2C_DEVICE_NOT_FOUND  	-102
#define I2C_WRITE_FILE_FAILED  	-103
#define I2C_READ_LEN_FAILED   	-104
#define I2C_READ_STATUS_FAILED  -105
#define I2C_READ_DATA_FAILED   	-106
#define MAX_BUF_SIZE_EXCEED    	-107


#define INVALID_STROBE_MODE			-114
#define INVALID_STROBE_NUMBER   -115
#define INVALID_GPO_NUMBER			-116
#define INVALID_GPI_NUMBER			-117
#define INVALID_LED_NUMBER			-118
#define NOT_SUPPORTED_IN_FW			-119
#define COMMAND_ALREADY_RUNNING -110
#define INVALID_MOTOR_TYPE      -111

#define IO_INIT_FAILED          -120


#endif // NUERA_IO_NAYANAM_WRAPPER_ERRORS_HPP_
