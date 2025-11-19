/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies */
/**************************************************************************************************/

#ifndef NUERA_CONSTANTS_HPP_
#define NUERA_CONSTANTS_HPP_

#define LOCAL_IMAGE
#define NO_CAMERA

#define ENABLE_CPU_THREAD_AFFINITY

/* FLAGS to Enable/Disable Modules */
#define ENABLE_SIGNAL_HANDLING          // to enable Signal Handling sequence
#define ENABLE_IMAGE_PROCESSING         // to Enable Image Processing
//#define RESCALE_DISPLAY_IMAGE         // to enable Re-Scaling image for TCP broadcast
#ifdef NUERA
#define ENABLE_CPU_THREAD_AFFINITY      // to enable CPU & THREAD affinity
#define ENABLE_VPU_BASED_ENCODING       // to use VPU based JPEG Encoding instead of OpenCV based
#endif
#define ENABLE_SYS_DEBUG              // to enable System level debug messages


//---------------------- Don't modify the below contents unless necessary ------------------------//

/* TCP server enable/disable flags */
#define LABVIEW_SERVER
#define CMD_SERVER
#define IMG_SERVER
#define DATA_SERVER
#define SPT_THREAD

/* TCP server port address */
#define LABVIEW_SERVER_PORT               7890
#define IMG_SERVER_PORT                   7891
#define DATA_SERVER_PORT                  7894 //7892
#define CMD_SERVER_PORT                   7893

/* TCP server buffer size */
#define LABVIEW_BUF_SIZE                  5000000
#define IMG_BUF_SIZE                      1000000
#define DATA_BUF_SIZE                     10000
#define CMD_BUF_SIZE                      10000

/* TCP send/recv timeout (in us) */
#define LABVIEW_TIMEOUT                       10000//200
#define IMG_TIMEOUT                       10000//200
#define DATA_TIMEOUT                      10000//200
#define CMD_TIMEOUT                       10000//500

/* TCP server enable/disable keepalive */
#define LABVIEW_SERVER_KEEPALIVE              false
#define IMG_SERVER_KEEPALIVE              false
#define DATA_SERVER_KEEPALIVE             false
#define CMD_SERVER_KEEPALIVE              false

/* WiFi mode */
#define DISABLED                          0
#define CLIENT_MODE                       1
#define AP_MODE                           2

/* Pre-defined file paths */
#ifdef NUERA
#define APP_CONFIG                        "/home/root/application_configurations.xml"
#define SYS_CONFIG                        "/home/root/system_configurations.xml"
#define LOCAL_CONFIG_FOLDER               "/home/root/config_files/"
#define LOCAL_RESULTS_FOLDER              "/home/root/results/"
#define SYSINFO_INIFILE		                "/etc/nuera_sysinfo"
#define WIFI_CONFIG                       "/etc/bringup_wifi.config"
#else
#define APP_CONFIG                        "/home/ubilinux/application_configurations.xml"
#define SYS_CONFIG                        "/home/ubilinux/system_configurations.xml"
#define LOCAL_CONFIG_FOLDER               "/home/ubilinux/config_files/"
#define LOCAL_RESULTS_FOLDER              "/home/ubilinux/results/"
#define SYSINFO_INIFILE                   "/etc/nuera_sysinfo"
#define WIFI_CONFIG                       "/etc/bringup_wifi.config"
#define ANALYSIS_DATA_FOLDER              "/home/ubilinux/data/result_log/analysisData/"
#define LIVE_COUNTER_PATH		    "/home/ubilinux/data/result_log/liveCounterData.csv"
#define DATA_LOG_PATH                     "/home/ubilinux/data/result_log/data_log.csv"
#define WAITING_TRIGGER_IMAGE             "/home/ubilinux/config_files/waitingForTrigger.jpg"
#define NG_FOLDER_PATH                    "/home/ubilinux/data/NG/"
#define GOOD_FOLDER_PATH                  "/home/ubilinux/data/Good/"
#define ORIGINAL_FOLDER_PATH              "/home/ubilinux/data/orign/"
#define DEBUG_NG_FOLDER_PATH			  "/home/ubilinux/data/NG_debug/"
#endif

#define FIRST_SHIFT_NAME    "Shift_1"
#define SECOND_SHIFT_NAME   "Shift_2"
#define THIRD_SHIFT_NAME    "Shift_3"

#endif // NUERA_CONSTANTS_HPP_
