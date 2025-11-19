/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : sys_config
 * @Author      : Viswakumaran Boopathi
 * @Class       : SystemConfiguration
 * @Description : A class to provide means for writing/reading system
 *                configurations to/from XML file and configure the hardware
 */
/**************************************************************************************************/

#ifndef NUERA_SYSTEM_CONFIGURATIONS_SYS_CONFIG_HPP_
#define NUERA_SYSTEM_CONFIGURATIONS_SYS_CONFIG_HPP_

#include <string>

#include "globals.hpp"
#include "ini.h"
#include "ini_reader.hpp"
#include "set_network_config.hpp"
#include "sys_commands.hpp"
#include "sys_errors.hpp"
#include "xml_parser/xml_parser.hpp"
#include "io_nayanam/gpio_functions.hpp"

namespace nuera {

  /**
   * @brief   Structure to hold the information about the Camera
   */
  typedef struct camera_info {
    std::string   application       = "UN-KNOWN";
    std::string   version           = "UN-KNOWN";
    std::string   base_template     = "UN-KNOWN";
    std::string   camera_SNo        = "UN-KNOWN";
    std::string   device_mac_id     = "UN-KNOWN";
    std::string   sensor_type       = "UN-KNOWN";
    std::string   mother_board_SNo  = "UN-KNOWN";
    std::string   power_board_SNo   = "UN-KNOWN";
    std::string   sensor_board_SNo  = "UN-KNOWN";
    std::string   light_board_SNo   = "UN-KNOWN";
    std::string   kernel_version    = "UN-KNOWN";
    std::string   kernel_release   = "UN-KNOWN";
    std::string   io_fw_version     = "UN-KNOWN";
  }camera_info;

  /**
   * @brief   Structure to hold the configurations required for a sensor
   */
  typedef struct sensor_config {
    bool    enable_trigger_mode     = false;
    int     image_start_x           = 0;
    int     image_start_y           = 0;
    int     image_width             = 640;
    int     image_height            = 480;
    bool    enable_auto_exposure    = false;
    float   exposure_time           = 0.2;
    bool    enable_white_balancing  = false;
    int     low_value               = 30;
    int     high_value              = 230;
    bool    enable_auto_again       = false;
    float   again_value             = 1.0;
    bool    enable_auto_dgain       = false;
    float   dgain_gr_value          = 1;
    float   dgain_b_value           = 1;
    float   dgain_r_value           = 1;
    float   dgain_gb_value          = 1;
  }__attribute__((__packed__)) sensor_config;

  /**
   * @brief   Structure to hold the configurations related to Ethernet
   */
  typedef struct ethernet_config {
    std::string   ip_address      = "192.168.1.222";
    std::string   ip_netmask      = "255.255.255.0";
    std::string   ip_network      = "192.168.1.0";
    std::string   ip_gateway      = "192.168.1.1";
  }__attribute__((__packed__)) ethernet_config;

  /**
   * @brief   Structure to hold the configurations related to WiFi
   */
  typedef struct wifi_config {
    int           WiFi_mode       = 0;
    std::string   ip_address      = "192.168.1.222";
    std::string   ip_netmask      = "255.255.255.0";
    std::string   ip_network      = "192.168.1.0";
    std::string   ip_gateway      = "192.168.1.1";
    std::string   SSID            = "nuera";
    std::string   PSWD            = "nuera";
    std::string   AP_gateway      = "192.168.3.1";
    std::string   AP_SSID         = "nuera";
    std::string   AP_PSWD         = "nuera";
  }__attribute__((__packed__)) wifi_config;

  /**
   * @brief   Structure to hold the configurations for managing Strobe light
   */
  typedef struct strobe_config {
    bool          enable_strobe       = true;
    bool          enable_manual_mode  = false;
    unsigned int  strobe_on_time      = 500;
  }__attribute__((__packed__)) strobe_config;

  /**
   * @brief   Structure to hold the configurations related to TCP servers
   */
  typedef struct tcpserver_config {
    bool    enable_data_server    = false;
    int     display_image_quality = 90;
    bool    enable_plc_server     = false;
    bool    enable_image_server   = false;
  }__attribute__((__packed__)) tcpserver_config;

  /**
   * @brief   Structure to hold the configurations of the Serial communication
   */
  typedef struct serial_config {
    bool  enable_serial = false;
    int   baud_rate     = 0;
    int   parity        = 0;
    int   bits          = 0;
    int   stop_bits     = 0;
    int   flow_control  = 0;
  }__attribute__((__packed__)) serial_config;

  /**
   * @brief   Structure to hold the configurations of the Encoder Module
   */
  typedef struct encoder_config {
    std::string  ip_addr    = "192.168.1.220";
    int   operation         = 0;
    int   port              = 0;
    int   position          = 0;
    int   update_mode       = 0;
    int   encoder_ppr       = 0;
    int   trigger_reference = 0;
    int   gear_ratio        = 0;
  }__attribute__((__packed__)) encoder_config;


  /**
   * @brief   A class to manage System configurations
   *
   * Used to read/write system configurations from/to the XML file, update the software variables
   * and configure the hardware/config files.
   */
  class SystemConfiguration {
  public:
    /**
     * @brief   A Constructor
     *
     * @param   xml_file_path, a string containing the absolute path of the XML file
     */
    SystemConfiguration(std::string xml_file_path);

    /**
     * @brief   Destructor
     */
    ~SystemConfiguration();

    /**
     * @brief   A member to load Camera info from INI file and update(write) it to XML file
     *
     * @param   ext_info, a pointer to camera_info structure containing the Camera information
     * @return  int, 0 on Success or Error no on Failure
     */
    int read_camera_info(struct camera_info *ext_info);

    /**
     * @brief   A member to load the Sensor configurations from XML file into struct variables
     *
     * @param   ext_sensor_1, a pointer to sensor_config structure containing the configurations
     *          of sensor_1
     * @param   ext_sensor_2, a pointer to sensor_config structure containing the configurations
     *          of sensor_2
     * @return  int, 0 on Success or Error no on Failure
     */
    int read_sensor_parameters(struct sensor_config *ext_sensor_1, struct sensor_config *ext_sensor_2);

    /**
     * @brief   A member to load the Network configurations from XML file into struct variables
     *
     * @param   ext_eth0, a pointer to ethernet_config structure containing the configurations
     *          of Ethernet
     * @param   ext_wlan0, a pointer to wifi_config structure containing the configurations
     *          of WiFi
     * @return  int, 0 on Success or Error no on Failure
     */
    int read_network_parameters(struct ethernet_config *ext_eth0, struct wifi_config *ext_wlan0);

    /**
     * @brief   A member to load the Strobe configurations from XML file into struct variables
     *
     * @param   ext_strobe, a pointer to strobe_config structure containing the configurations
     *          of Strobe control
     * @return  int, 0 on Success or Error no on Failure
     */
    int read_strobe_parameters(struct strobe_config *ext_strobe);

    /**
     * @brief   A member to load the TCP/IP Server configurations from XML file into struct variables
     *
     * @param   ext_tcpserver, a pointer to tcpserver_config structure containing the configurations
     *          of TCP/IP Server
     * @return  int, 0 on Success or Error no on Failure
     */
    int read_tcp_parameters(struct tcpserver_config *ext_tcpserver);

    /**
     * @brief   A member to load the Serial port configurations from XML file into struct variables
     *
     * @param   ext_serial, a pointer to serial_config structure containing the configurations
     *          of Serial port communication
     * @return  int, 0 on Success or Error no on Failure
     */
    int read_serial_parameters(struct serial_config *ext_serial);

    /**
     * @brief   A member to update(write) the current Sensor_1 configurations to XML file
     *
     * @param   ext_sensor, a pointer to sensor_config structure containing the configurations
     *          of sensor_1
     * @return  int, 0 on Success or Error no on Failure
     */
    int write_sensor_1_config(struct sensor_config *ext_sensor);

    /**
     * @brief   A member to update(write) the current Sensor_2 configurations to XML file
     *
     * @param   ext_sensor, a pointer to sensor_config structure containing the configurations
     *          of sensor_2
     * @return  int, 0 on Success or Error no on Failure
     */
    int write_sensor_2_config(struct sensor_config *ext_sensor);

    /**
     * @brief   A member to update(write) the current Ethernet configurations to XML file
     *
     * @param   ext_eth0, a pointer to ethernet_config structure containing the configurations
     *          of Ethernet(eth0)
     * @return  int, 0 on Success or Error no on Failure
     */
    int write_eth0_config(struct ethernet_config *ext_eth0);

    /**
     * @brief   A member to update(write) the current WiFi configurations to XML file
     *
     * @param   ext_wlan0, a pointer to wifi_config structure containing the configurations
     *          of WiFi(wlan0)s
     * @return  int, 0 on Success or Error no on Failure
     */
    int write_wlan0_config(struct wifi_config *ext_wlan0);

    /**
     * @brief   A member to update(write) the current Strobe control configurations to XML file
     *
     * @param   ext_strobe, a pointer to strobe_config structure containing the configurations
     *          of Strobe control
     * @return  int, 0 on Success or Error no on Failure
     */
    int write_strobe_config(struct strobe_config *ext_strobe);

    /**
     * @brief   A member to update(write) the current TCP/IP server configurations to XML file
     *
     * @param   ext_tcpserver, a pointer to tcpserver_config structure containing the configurations
     *          of TCP/IP server
     * @return  int, 0 on Success or Error no on Failure
     */
    int write_tcpserver_config(struct tcpserver_config *ext_tcpserver);

    /**
     * @brief   A member to update(write) the current Serial port configurations to XML file
     *
     * @param   ext_serial, a pointer to serial_config structure containing the configurations
     *          of Serial port
     * @return  int, 0 on Success or Error no on Failure
     */
    int write_serial_config(struct serial_config *ext_serial);

    /**
     * @brief   A member to update(write) the current Encoder module configurations to XML file
     *
     * @param   ext_encoder, a pointer to encoder_config structure containing the configurations
     *          of Encoder port
     * @return  int, 0 on Success or Error no on Failure
     */
    int write_encoder_config(struct encoder_config *ext_encoder);

    /**
     * @brief   A member to update/reflect the current Ethernet configurations to the defined
     *          system level Ethernet config files
     *
     * @param   eth0, a pointer to ethernet_config structure containing the configurations
     *          of Ethernet(eth0)
     * @return  int, 0 on Success or Error no on Failure
     */
    int configure_ethernet(const struct ethernet_config *eth0);

    /**
     * @brief   A member to update/reflect the current WiFi configurations to the defined
     *          system level WiFi config files
     *
     * @param   wlan0, a pointer to wifi_config structure containing the configurations
     *          of WiFi(wlan0)
     * @return  int, 0 on Success or Error no on Failure
     */
    int configure_wifi(const struct wifi_config *wlan0);

    /**
     * @brief   A member to update/reflect the current WiFi configurations to the defined
     *          Strobe control hardware
     *
     * @param   strobe, a pointer to strobe_config structure containing the configurations
     *          of WiFi(wlan0)
     * @return  int, 0 on Success or Error no on Failure
     */
    int configure_strobe(const struct strobe_config *strobe);

    /**
     * @brief   A member to set the received Sensor configurations to the corresponding variables
     *
     * @param   sys_cmd, a pointer to command structure containing the command received through
     *          TCP Command server
     * @param   parameter_value, a pointer to character array containing the received parameter
     * @param   sys_ack, a pointer to command structure used to frame and sent the acknowledgment
     *          to TCP Command client
     * @param   sensor, a pointer to the sensor_config structure containing current configurations
     * @return  int, 0 on Success or Error no on Failure
     */
    int set_sensor_configuration(struct command *sys_cmd, char *parameter_value,
                                            struct command *sys_ack, struct sensor_config *sensor);

    /**
     * @brief   A member to set the received Ethernet configurations to the corresponding variables
     *
     * @param   sys_cmd, a pointer to command structure containing the command received through
     *          TCP Command server
     * @param   parameter_value, a pointer to character array containing the received parameter
     * @param   sys_ack, a pointer to command structure used to frame and sent the acknowledgment
     *          to TCP Command client
     * @param   eth0, a pointer to the ethernet_config structure containing current configurations
     * @return  int, 0 on Success or Error no on Failure
     */
    int set_ethernet_configuration(struct command *sys_cmd, char *parameter_value,
                                            struct command *sys_ack, struct ethernet_config *eth0);

    /**
     * @brief   A member to set the received WiFi configurations to the corresponding variables
     *
     * @param   sys_cmd, a pointer to command structure containing the command received through
     *          TCP Command server
     * @param   parameter_value, a pointer to character array containing the received parameter
     * @param   sys_ack, a pointer to command structure used to frame and sent the acknowledgment
     *          to TCP Command client
     * @param   wlan0, a pointer to the wifi_config structure containing current configurations
     * @return  int, 0 on Success or Error no on Failure
     */
    int set_wifi_configuration(struct command *sys_cmd, char *parameter_value,
                                              struct command *sys_ack, struct wifi_config *wlan0);

    /**
     * @brief   A member to set the received Strobe configurations to the corresponding variables
     *
     * @param   sys_cmd, a pointer to command structure containing the command received through
     *          TCP Command server
     * @param   parameter_value, a pointer to character array containing the received parameter
     * @param   sys_ack, a pointer to command structure used to frame and sent the acknowledgment
     *          to TCP Command client
     * @param   strobe, a pointer to the strobe_config structure containing current configurations
     * @return  int, 0 on Success or Error no on Failure
     */
    int set_strobe_configuration(struct command *sys_cmd, char *parameter_value,
                                            struct command *sys_ack, struct strobe_config *strobe);

    /**
     * @brief   A member to set the received TCP Server configurations to the corresponding variables
     *
     * @param   sys_cmd, a pointer to command structure containing the command received through
     *          TCP Command server
     * @param   parameter_value, a pointer to character array containing the received parameter
     * @param   sys_ack, a pointer to command structure used to frame and sent the acknowledgment
     *          to TCP Command client
     * @param   tcpserver, a pointer to the tcpserver_config structure containing current configs
     * @return  int, 0 on Success or Error no on Failure
     */
    int set_tcpserver_configuration(struct command *sys_cmd, char *parameter_value,
                                      struct command *sys_ack, struct tcpserver_config *tcpserver);

    /**
     * @brief   A member to set the received Serial port configurations to the corresponding variables
     *
     * @param   sys_cmd, a pointer to command structure containing the command received through
     *          TCP Command server
     * @param   parameter_value, a pointer to character array containing the received parameter
     * @param   sys_ack, a pointer to command structure used to frame and sent the acknowledgment
     *          to TCP Command client
     * @param   serial, a pointer to the serial_config structure containing current configs
     * @return  int, 0 on Success or Error no on Failure
     */
    int set_serial_configuration(struct command *sys_cmd, char *parameter_value,
                                            struct command *sys_ack, struct serial_config *serial);

    /**
     * @brief   A member to set the Encoder module configurations to the corresponding variables
     *
     * @param   sys_cmd, a pointer to command structure containing the command received through
     *          TCP Command server
     * @param   parameter_value, a pointer to character array containing the received parameter
     * @param   sys_ack, a pointer to command structure used to frame and sent the acknowledgment
     *          to TCP Command client
     * @param   encoder, a pointer to the encoder_config structure containing current encoder configs
     * @return  int, 0 on Success or Error no on Failure
     */
    int set_encoder_configuration(struct command *sys_cmd, char *parameter_value,
                                          struct command *sys_ack, struct encoder_config *encoder);

    /**
     * @brief   A member to get the current Serial port configurations and frame the acknowledgment
     *
     * @param   sys_cmd, a pointer to command structure containing the command received through
     *          TCP Command server
     * @param   parameter_value, a pointer to character array containing the received parameter
     * @param   sys_ack, a pointer to command structure used to frame and sent the acknowledgment
     *          to TCP Command client
     * @param   sensor, a pointer to the sensor_config structure containing current configs
     * @return  int, 0 on Success or Error no on Failure
     */
    int get_sensor_1_configuration(struct command *sys_cmd, char *parameter_value,
                                      struct command *sys_ack, const struct sensor_config *sensor);

    /**
     * @brief   A member to get the current Ethernet configurations and frame the acknowledgment
     *
     * @param   sys_cmd, a pointer to command structure containing the command received through
     *          TCP Command server
     * @param   parameter_value, a pointer to character array containing the received parameter
     * @param   sys_ack, a pointer to command structure used to frame and sent the acknowledgment
     *          to TCP Command client
     * @param   eth0, a pointer to the ethernet_config structure containing current configs
     * @return  int, 0 on Success or Error no on Failure
     */
    int get_eth0_configuration(struct command *sys_cmd, char *parameter_value,
                                      struct command *sys_ack, const struct ethernet_config *eth0);

    /**
     * @brief   A member to get the current Strobe configurations and frame the acknowledgment
     *
     * @param   sys_cmd, a pointer to command structure containing the command received through
     *          TCP Command server
     * @param   parameter_value, a pointer to character array containing the received parameter
     * @param   sys_ack, a pointer to command structure used to frame and sent the acknowledgment
     *          to TCP Command client
     * @param   strobe, a pointer to the strobe_config structure containing current configs
     * @return  int, 0 on Success or Error no on Failure
     */
    int get_strobe_1_configuration(struct command *sys_cmd, char *parameter_value,
                                      struct command *sys_ack, const struct strobe_config *strobe);

  private:
    bool      is_parse_success;
    int       err;
    int       tmp_int;
    float     tmp_float;
    std::string    tmp_string;
    std::string    file_path;
    std::string    root_node;

    XMLParser parser;

    INIReader ini_sysconfig_reader;

    /**
     * @brief   A private member which parses the XML contents
     *
     * @return  int, 0 on success or error code on failure
     */
    int parse_sys();

    /**
     * @brief   A private member which saves the XML contents into the predefined file
     */
    void save_sys();
  };

}
#endif // NUERA_SYSTEM_CONFIGURATIONS_SYS_CONFIG_HPP_
