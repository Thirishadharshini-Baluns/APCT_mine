/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : sys_config
 * @Author      : Viswakumaran Boopathi
 * @Description : Constants defining the list of System Commands
 */
/**************************************************************************************************/

#ifndef NUERA_SYSTEM_CONFIGURATIONS_SYS_COMMANDS_HPP_
#define NUERA_SYSTEM_CONFIGURATIONS_SYS_COMMANDS_HPP_

/* command ID for app_configs section (should not be changed)   */
#define CONFIGURE_APP_CONFIGS             1
/* Command ID for roi_selection section (should not be changed)   */
#define CONFIGURE_ROI_SELECTION           2


/* Command to UPDATE configurations */
#define UPDATE_CONFIG				      50

/* Command ID to Configure Sensor */
#define CONFIG_SENSOR_1                   51
#define CONFIG_SENSOR_2                   52
// Sub-Commands: Config Sensor  //
#define SET_ALL_SNSR_PARAMS               0
#define SET_SNSR_TRIGGER_MODE             1
#define SET_SNSR_START_X                  2
#define SET_SNSR_START_Y                  3
#define SET_SNSR_WIDTH                    4
#define SET_SNSR_HEIGHT                   5
#define SET_SNSR_EXP_AUTO                 6
#define SET_SNSR_EXP_TIME                 7
#define SET_SNSR_WB_ENABLE                8
#define SET_SNSR_WB_LOW                   9
#define SET_SNSR_WB_HIGH                  10
#define SET_SNSR_AGAIN_AUTO               11
#define SET_SNSR_AGAIN                    12
#define SET_SNSR_DGAIN_AUTO               13
#define SET_SNSR_DGAIN_GR                 14
#define SET_SNSR_DGAIN_B                  15
#define SET_SNSR_DGAIN_R                  16
#define SET_SNSR_DGAIN_GB                 17
#define TAKE_SNAPSHOT                     18


/* Command ID to configure Network */
#define CONFIG_ETH0                       53
#define CONFIG_WLAN0                      54
// Sub-Commands: Config Network //
#define SET_ALL_NTWRK_PARAMS              0
#define SET_IP_ADDRESS                    1
#define SET_IP_NETMASK                    2
#define SET_IP_NETWORK                    3
#define SET_IP_GATEWAY                    4
#define SET_SSID                          5
#define SET_PSWD                          6
#define SET_WIFI_MODE                     7
#define SET_AP_GATEWAY                    8
#define SET_AP_SSID                       9
#define SET_AP_PSWD                       10


/* Command ID to configure Strobe */
#define CONFIG_STROBE                     55
// Sub-Commands: Config Strobe //
#define SET_ALL_STROBE_PARAMS             0
#define SET_STROBE_STATE                  1
#define SET_STROBE_MODE                   2
#define SET_STROBE_TIMING                 3

/* Command ID to configure Peripheral */
#define CONFIG_TCPSERVER                  56
// Sub-Commands: Config Peripheral //
#define SET_ALL_TCPSERVER_PARAMS          0
#define SET_IMAGE_SERVER_STATE            1
#define SET_DISPLAY_IMAGE_QUALITY         2
#define SET_DATA_SERVER_STATE             3
#define SET_PLC_SERVER_STATE              4

/* Command ID to configure Peripheral */
#define CONFIG_SERIAL                     57
// Sub-Commands: Config Peripheral //
#define SET_ALL_SERIAL_PARAMS             0
#define SET_SERIAL_STATE                  1
#define SET_BAUD_RATE                     2
#define SET_PARITY                        3
#define SET_BITS                          4
#define SET_STOP_BITS                     5
#define SET_FLOW_CONTROL                  6

/* Command ID to configure Peripheral */
#define CONFIG_ENCODER                    58
// Sub-Commands: Config Peripheral //
#define SET_ALL_ENCODER_PARAMS            0
#define SET_ENCODER_IP_ADDR               1
#define SET_OPERATION                     2
#define SET_PORT                          3
#define SET_POSITION                      4
#define SET_UPDATE_MODE                   5
#define SET_PPR                           6
#define SET_TRIGGER_REFERENCE             7
#define SET_GEAR_RATIO                    8

/* Command ID to Read Sensor Configs */
#define READ_SENSOR_1_CONFIG              61
#define READ_SENSOR_2_CONFIG              62
// Sub-Commands: Read Sensor Configs //
#define GET_ALL_SNSR_PARAMS               0
#define GET_SNSR_EXP_AUTO                 1
#define GET_SNSR_EXP_TIME                 2
#define GET_SNSR_AGAIN_AUTO               3
#define GET_SNSR_AGAIN                    4
#define GET_SNSR_RESOLUTION               5
#define GET_SNSR_DGAIN_AUTO               6
#define GET_SNSR_DGAIN_GR                 7
#define GET_SNSR_DGAIN_B                  8
#define GET_SNSR_DGAIN_R                  9
#define GET_SNSR_DGAIN_GB                 10
#define GET_SNSR_TRIGGER_MODE             11

/* Command ID to Read Network Configs */
#define READ_ETH0_CONFIG                  63
#define READ_WLAN0_CONFIG                 64
// Sub-Commands: Network Configs //
#define GET_ALL_NTWRK_PARAMS              0
#define GET_IP_ADDRESS                    1
#define GET_IP_NETMASK                    2
#define GET_IP_NETWORK                    3
#define GET_IP_GATEWAY                    4
#define GET_MAC_ID                        5

/* Command ID to Read Strobe Configs */
#define READ_STROBE_1_CONFIG              65
#define READ_STROBE_2_CONFIG              66
// Sub-Commands: Read Strobe Configs //
#define GET_ALL_STROBE_PARAMS             0
#define GET_STROBE_STATE                  1
#define GET_STROBE_MODE                   2
#define GET_STROBE_TIMING                 3

/* Command ID to Read Camera Info */
#define READ_CAMERA_INFO                  67
// Sub-Commands: Read Camera Info //
#define GET_ALL_CAMERA_INFO               0
#define GET_CAMERA_SERIAL_NO              1
#define GET_BOARD_SERIAL_NO               2
#define GET_FW_VERSION                    3


/* Encoder Module Config Commands */
#define ENCODER_DATA_SOCKET               4503
#define ENCODER_CONFIG_SOCKET             4505

#define FPGA_LOCK_REGISTER                0xA7
#define VERSION_REGISTER                  0xA4

#define UNLOCK_CMD_LOWER                  0x00
#define UNLOCK_CMD_HIGHER                 0x0A
#define LOCK_CMD_LOWER                    0X00
#define LOCK_CMD_HIGHER                   0X0F

#define PORT_1_READ_CMD                   0x80
#define PORT_1_WRITE_CMD                  0x81
#define PORT_2_READ_CMD                   0x82
#define PORT_2_WRITE_CMD                  0x83
#define PORT_3_READ_CMD                   0x84
#define PORT_3_WRITE_CMD                  0x85
#define PORT_4_READ_CMD                   0x86
#define PORT_4_WRITE_CMD                  0x87
#define PORT_5_READ_CMD                   0x88
#define PORT_5_WRITE_CMD                  0x89
#define PORT_6_READ_CMD                   0x8A
#define PORT_6_WRITE_CMD                  0x8B
#define PORT_7_READ_CMD                   0x8C
#define PORT_7_WRITE_CMD                  0x8D
#define PORT_8_READ_CMD                   0x8E
#define PORT_8_WRITE_CMD                  0x8F
#define PORT_9_READ_CMD                   0x90
#define PORT_9_WRITE_CMD                  0x91
#define PORT_10_READ_CMD                  0x92
#define PORT_10_WRITE_CMD                 0x93
#define PORT_11_READ_CMD                  0x94
#define PORT_11_WRITE_CMD                 0x95
#define PORT_12_READ_CMD                  0x96
#define PORT_12_WRITE_CMD                 0x97
#define PORT_13_READ_CMD                  0x98
#define PORT_13_WRITE_CMD                 0x99
#define PORT_14_READ_CMD                  0x9A
#define PORT_14_WRITE_CMD                 0x9B

#define TRIG_REF_READ_CMD                 0xA0
#define TRIG_REF_WRITE_CMD                0xA1
#define PPR_READ_CMD                      0xA2
#define PPR_WRITE_CMD                     0xA3


/* Command ID for Software Trigger */
#define SOFTWARE_TRIGGER	                100

/* Sub-command ID for status message */
#define STATUSBAR_MSG                     -1


#endif // NUERA_SYSTEM_CONFIGURATIONS_SYS_COMMANDS_HPP_
