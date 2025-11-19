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

#include "sys_config.hpp"

#include <arpa/inet.h>
#include <algorithm>

#include "constants.hpp"
#include "application_configurations/app_constants.hpp"

using namespace std;
using namespace nuera;


SystemConfiguration::SystemConfiguration(string xml_file_path) {
	SPRINT("SystemConfig-constructor");
  file_path = xml_file_path;
  root_node = "system_configurations";
  err = 0;
  tmp_int = 0;
  tmp_float = 0;
  tmp_string = "";

  is_parse_success = false;
  err = parse_sys();
}

SystemConfiguration::~SystemConfiguration() {
	SPRINT("SystemConfig-destructor");
  parser.save_file();
}

int SystemConfiguration::parse_sys() {
	SPRINT("SystemConfig-parsing");
  int uniq_err_code = -60;

  int err_no = parser.parse_doc(file_path, root_node);
  if(err_no < 0)
    return (uniq_err_code + err_no);

  is_parse_success = true;
  return 0;
}

int SystemConfiguration::read_camera_info(struct camera_info *ext_info) {
  ini_sysconfig_reader.ParseError(SYSINFO_INIFILE);

  if(is_parse_success) {
    try {
      SPRINT("SystemConfig-update_camera_info");
      int err = 0;

      SPRINT("[ SOFTWARE ]");
      // updating application from nodename (using "uname -n" command)
      tmp_string = get_terminal_response("cat /etc/hostname");
      err += parser.write_node_value("info.software.application", tmp_string);
      ext_info->application = tmp_string;
      SPRINT(ext_info->application);

      // updating version from constants.hpp file
      err += parser.write_node_value("info.software.version", APP_VERSION);
      ext_info->version = APP_VERSION;
      SPRINT(ext_info->version);

      // updating release from .release_version file
      tmp_string = get_terminal_response("cat /home/root/.release_version");
      err += parser.write_node_value("info.software.base_template", tmp_string);
      ext_info->base_template = tmp_string;
      SPRINT(ext_info->base_template);

      SPRINT("[ HARDWARE ]");
      // updating serial number from .sysinfo file (using ini reader)
      tmp_string = ini_sysconfig_reader.Get("MFG_Data", "Product Serial Number", "UN-KNOWN");
      err += parser.write_node_value("info.hardware.camera_SNo", tmp_string);
      ext_info->camera_SNo = tmp_string;
      SPRINT(ext_info->camera_SNo);

      // updating mac-id from camera (using "" command)
      tmp_string = ini_sysconfig_reader.Get("MFG_Data", "MAC ID", "UN-KNOWN");
      err += parser.write_node_value("info.hardware.MAC_ID", tmp_string);
      ext_info->device_mac_id = tmp_string;
      SPRINT(ext_info->device_mac_id);

      // updating mother_board number from .sysinfo file (using ini reader)
      tmp_string = ini_sysconfig_reader.Get("MFG_Data", "MB Serial Number", "UN-KNOWN");
      err += parser.write_node_value("info.hardware.mother_board_SNo", tmp_string);
      ext_info->mother_board_SNo = tmp_string;
      SPRINT(ext_info->mother_board_SNo);

      // updating power_board number from .sysinfo file (using ini reader)
      tmp_string = ini_sysconfig_reader.Get("MFG_Data", "PB Serial Number", "UN-KNOWN");
      err += parser.write_node_value("info.hardware.power_board_SNo", tmp_string);
      ext_info->power_board_SNo = tmp_string;
      SPRINT(ext_info->power_board_SNo);

      // updating sensor_board number from .sysinfo file (using ini reader)
      tmp_string = ini_sysconfig_reader.Get("MFG_Data", "SB Serial Number", "UN-KNOWN");
      err += parser.write_node_value("info.hardware.sensor_board_SNo", tmp_string);
      ext_info->sensor_board_SNo = tmp_string;
      SPRINT(ext_info->sensor_board_SNo);

      // updating light board number from .sysinfo file (using ini reader)
      tmp_string = ini_sysconfig_reader.Get("MFG_Data", "Light Board Serial Number", "UN-KNOWN");
      err += parser.write_node_value("info.hardware.light_board_SNo", tmp_string);
      ext_info->light_board_SNo = tmp_string;
      SPRINT(ext_info->light_board_SNo);

      SPRINT("[ FIRMWARE ]");
      // updating kernel_version from nodename (uname -v)
      tmp_string = get_terminal_response("uname -v");
      err += parser.write_node_value("info.firmware.kernel_version", tmp_string);
      ext_info->kernel_version = tmp_string;
      SPRINT(ext_info->kernel_version);

      // updating kernel_release from nodename (uname -r)
      tmp_string = get_terminal_response("uname -r");
      err += parser.write_node_value("info.firmware.kernel_release", tmp_string);
      ext_info->kernel_release = tmp_string;
      SPRINT(ext_info->kernel_release);

      // updating IOFW version from .sysinfo file (using ini reader)
      tmp_string = ini_sysconfig_reader.Get("MFG_Data", "MSP version", "UN-KNOWN");
      err += parser.write_node_value("info.firmware.IO_FW_version", tmp_string);
      ext_info->io_fw_version = tmp_string;
      SPRINT(ext_info->io_fw_version);

      if(err < 0)
        return SYS_CAM_INFO_UPDATE_FAILED;
    }
    catch(...) {
      return SYS_CAM_INFO_UPDATE_FAILED;
    }
    save_sys();
    return 0;
  }
  return err;
}

int SystemConfiguration::read_sensor_parameters(struct sensor_config *ext_sensor_1,
                                                              struct sensor_config *ext_sensor_2) {
	parse_sys();
  if(is_parse_success) {
    try {
    	SPRINT("SystemConfig-load_sensor_parameters");

      /***  loading Sensor_1 Configurations   ***/
      if(parser.read_node_value("sensor_config.sensor_1.enable_auto_exposure", &tmp_int) == 0)
    	  ext_sensor_1->enable_auto_exposure = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_1.exposure_time", &tmp_float) == 0)
      	ext_sensor_1->exposure_time = tmp_float;
      if(parser.read_node_value("sensor_config.sensor_1.image_start_x", &tmp_int) == 0)
      	ext_sensor_1->image_start_x = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_1.image_start_y", &tmp_int) == 0)
      	ext_sensor_1->image_start_y = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_1.image_width", &tmp_int) == 0)
      	ext_sensor_1->image_width = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_1.image_height", &tmp_int) == 0)
      	ext_sensor_1->image_height = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_1.enable_auto_again", &tmp_int) == 0)
      	ext_sensor_1->enable_auto_again = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_1.again_value", &tmp_float) == 0)
      	ext_sensor_1->again_value = tmp_float;
      if(parser.read_node_value("sensor_config.sensor_1.enable_auto_dgain", &tmp_int) == 0)
      	ext_sensor_1->enable_auto_dgain = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_1.dgain_gr_value", &tmp_float) == 0)
      	ext_sensor_1->dgain_gr_value = tmp_float;
      if(parser.read_node_value("sensor_config.sensor_1.dgain_b_value", &tmp_float) == 0)
      	ext_sensor_1->dgain_b_value = tmp_float;
      if(parser.read_node_value("sensor_config.sensor_1.dgain_r_value", &tmp_float) == 0)
      	ext_sensor_1->dgain_r_value = tmp_float;
      if(parser.read_node_value("sensor_config.sensor_1.dgain_gb_value", &tmp_float) == 0)
      	ext_sensor_1->dgain_gb_value = tmp_float;
      if(parser.read_node_value("sensor_config.sensor_1.enable_trigger_mode", &tmp_int) == 0)
      	ext_sensor_1->enable_trigger_mode = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_1.enable_white_balancing", &tmp_int) == 0)
        ext_sensor_1->enable_white_balancing = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_1.low_value", &tmp_int) == 0)
        ext_sensor_1->low_value = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_1.high_value", &tmp_int) == 0)
        ext_sensor_1->high_value = tmp_int;

      // debug SPRINT
      SPRINT("[ SENSOR_1 ]");
      SPRINT(ext_sensor_1->enable_trigger_mode);
      SPRINT(ext_sensor_1->image_start_x, ext_sensor_1->image_start_y, ext_sensor_1->image_width,
                                                                        ext_sensor_1->image_height);
      SPRINT(ext_sensor_1->enable_auto_exposure, ext_sensor_1->exposure_time);
      SPRINT(ext_sensor_1->enable_white_balancing, ext_sensor_1->low_value, ext_sensor_1->high_value);
      SPRINT(ext_sensor_1->enable_auto_again, ext_sensor_1->again_value);
      SPRINT(ext_sensor_1->enable_auto_dgain, ext_sensor_1->dgain_gr_value,
          ext_sensor_1->dgain_b_value, ext_sensor_1->dgain_r_value, ext_sensor_1->dgain_gb_value);


      /***  loading Sensor_2 Configurations   ***/
      if(parser.read_node_value("sensor_config.sensor_2.enable_auto_exposure", &tmp_int) == 0)
      	ext_sensor_2->enable_auto_exposure = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_2.exposure_time", &tmp_float) == 0)
      	ext_sensor_2->exposure_time = tmp_float;
      if(parser.read_node_value("sensor_config.sensor_2.image_start_x", &tmp_int) == 0)
      	ext_sensor_2->image_start_x = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_2.image_start_y", &tmp_int) == 0)
      	ext_sensor_2->image_start_y = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_2.image_width", &tmp_int) == 0)
      	ext_sensor_2->image_width = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_2.image_height", &tmp_int) == 0)
      	ext_sensor_2->image_height = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_2.enable_auto_again", &tmp_int) == 0)
      	ext_sensor_2->enable_auto_again = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_2.again_value", &tmp_float) == 0)
      	ext_sensor_2->again_value = tmp_float;
      if(parser.read_node_value("sensor_config.sensor_2.enable_auto_dgain", &tmp_int) == 0)
      	ext_sensor_2->enable_auto_dgain = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_2.dgain_gr_value", &tmp_float) == 0)
      	ext_sensor_2->dgain_gr_value = tmp_float;
      if(parser.read_node_value("sensor_config.sensor_2.dgain_b_value", &tmp_float) == 0)
      	ext_sensor_2->dgain_b_value = tmp_float;
      if(parser.read_node_value("sensor_config.sensor_2.dgain_r_value", &tmp_float) == 0)
      	ext_sensor_2->dgain_r_value = tmp_float;
      if(parser.read_node_value("sensor_config.sensor_2.dgain_gb_value", &tmp_float) == 0)
      	ext_sensor_2->dgain_gb_value = tmp_float;
      if(parser.read_node_value("sensor_config.sensor_2.enable_trigger_mode", &tmp_int) == 0)
      	ext_sensor_2->enable_trigger_mode = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_2.enable_white_balancing", &tmp_int) == 0)
        ext_sensor_2->enable_white_balancing = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_2.low_value", &tmp_int) == 0)
        ext_sensor_2->low_value = tmp_int;
      if(parser.read_node_value("sensor_config.sensor_2.high_value", &tmp_int) == 0)
        ext_sensor_2->high_value = tmp_int;

      // debug SPRINT
      SPRINT("[ SENSOR_2 ]");
      SPRINT(ext_sensor_2->enable_trigger_mode);
      SPRINT(ext_sensor_2->image_start_x, ext_sensor_2->image_start_y, ext_sensor_2->image_width,
                                                                        ext_sensor_2->image_height);
      SPRINT(ext_sensor_2->enable_auto_exposure, ext_sensor_2->exposure_time);
      SPRINT(ext_sensor_2->enable_white_balancing, ext_sensor_2->low_value, ext_sensor_2->high_value);
      SPRINT(ext_sensor_2->enable_auto_again, ext_sensor_2->again_value);
      SPRINT(ext_sensor_2->enable_auto_dgain, ext_sensor_2->dgain_gr_value,
          ext_sensor_2->dgain_b_value, ext_sensor_2->dgain_r_value, ext_sensor_2->dgain_gb_value);
    }
    catch(...) {
      return SYS_CONFIG_LOAD_FAILED;
    }
    return 0;
  }
  return err;
}

int SystemConfiguration::read_network_parameters(struct ethernet_config *ext_eth0,
                                                                    struct wifi_config *ext_wlan0) {
  if(is_parse_success) {
    try {
      SPRINT("SystemConfig-load_parameters");

      /*** loading eth0 configurations   ***/
      if(parser.read_node_value("network_config.eth0.ip_address", &tmp_string) == 0)
    	  ext_eth0->ip_address = tmp_string;
      if(parser.read_node_value("network_config.eth0.ip_netmask", &tmp_string) == 0)
    	  ext_eth0->ip_netmask = tmp_string;
      if(parser.read_node_value("network_config.eth0.ip_network", &tmp_string) == 0)
    	  ext_eth0->ip_network = tmp_string;
      if(parser.read_node_value("network_config.eth0.ip_gateway", &tmp_string) == 0)
    	  ext_eth0->ip_gateway = tmp_string;

      // debug SPRINT
      SPRINT("[ eth0 ]");
      SPRINT(ext_eth0->ip_address, ext_eth0->ip_netmask, ext_eth0->ip_network, ext_eth0->ip_gateway);

      /*** loading wlan0 configurations   ***/
      if(parser.read_node_value("network_config.wlan0.ip_address", &tmp_string) == 0)
        ext_wlan0->ip_address = tmp_string;
      if(parser.read_node_value("network_config.wlan0.ip_netmask", &tmp_string) == 0)
        ext_wlan0->ip_netmask = tmp_string;
      if(parser.read_node_value("network_config.wlan0.ip_network", &tmp_string) == 0)
        ext_wlan0->ip_network = tmp_string;
      if(parser.read_node_value("network_config.wlan0.ip_gateway", &tmp_string) == 0)
        ext_wlan0->ip_gateway = tmp_string;
      if(parser.read_node_value("network_config.wlan0.SSID", &tmp_string) == 0)
        ext_wlan0->SSID = tmp_string;
      if(parser.read_node_value("network_config.wlan0.PSWD", &tmp_string) == 0)
        ext_wlan0->PSWD = tmp_string;
      if(parser.read_node_value("network_config.wlan0.WiFi_mode", &tmp_int) == 0)
        ext_wlan0->WiFi_mode = tmp_int;
      if(parser.read_node_value("network_config.wlan0.AP_gateway", &tmp_string) == 0)
        ext_wlan0->AP_gateway = tmp_string;
      if(parser.read_node_value("network_config.wlan0.AP_SSID", &tmp_string) == 0)
        ext_wlan0->AP_SSID = tmp_string;
      if(parser.read_node_value("network_config.wlan0.AP_PSWD", &tmp_string) == 0)
        ext_wlan0->AP_PSWD = tmp_string;

      // debug SPRINT
      SPRINT("[ wlan0 ]");
      SPRINT(ext_wlan0->WiFi_mode);
      SPRINT(ext_wlan0->ip_address, ext_wlan0->ip_netmask, ext_wlan0->ip_network, ext_wlan0->ip_gateway);
      SPRINT(ext_wlan0->SSID, ext_wlan0->PSWD, ext_wlan0->AP_gateway, ext_wlan0->AP_SSID, ext_wlan0->AP_PSWD);
    }
    catch(...) {
      return SYS_CONFIG_LOAD_FAILED;
    }
    return 0;
  }
  return err;
}

int SystemConfiguration::read_strobe_parameters(struct strobe_config *ext_strobe) {
  if(is_parse_success) {
    try {
      SPRINT("SystemConfig-load_parameters");

      /*** loading strobe configurations  ***/
      if(parser.read_node_value("peripheral_config.strobe.enable_strobe", &tmp_int) == 0)
    	  ext_strobe->enable_strobe = tmp_int;
      if(parser.read_node_value("peripheral_config.strobe.enable_manual_mode", &tmp_int) == 0)
    	  ext_strobe->enable_manual_mode = tmp_int;
      if(parser.read_node_value("peripheral_config.strobe.strobe_on_time", &tmp_int) == 0)
    	  ext_strobe->strobe_on_time = tmp_int;

      // debug SPRINT
      SPRINT("[ strobe ]");
      SPRINT(ext_strobe->enable_strobe, ext_strobe->enable_manual_mode, ext_strobe->strobe_on_time);
    }
    catch(...) {
      return SYS_CONFIG_LOAD_FAILED;
    }
    return 0;
  }
  return err;
}

int SystemConfiguration::read_tcp_parameters(struct tcpserver_config *ext_tcpserver) {
  if(is_parse_success) {
    try {
      SPRINT("SystemConfig-load_parameters");

      /*** loading communication configurations  ***/
      if(parser.read_node_value("peripheral_config.tcp_server.enable_image_server", &tmp_int) == 0)
        ext_tcpserver->enable_image_server = tmp_int;
      if(parser.read_node_value("peripheral_config.tcp_server.display_image_quality", &tmp_int) == 0)
        ext_tcpserver->display_image_quality = tmp_int;
      if(parser.read_node_value("peripheral_config.tcp_server.enable_data_server", &tmp_int) == 0)
        ext_tcpserver->enable_data_server = tmp_int;
      if(parser.read_node_value("peripheral_config.tcp_server.enable_plc_server", &tmp_int) == 0)
        ext_tcpserver->enable_plc_server = tmp_int;

      // debug SPRINT
      SPRINT("[ tcpserver ]");
      SPRINT(ext_tcpserver->enable_image_server, ext_tcpserver->display_image_quality,
                              ext_tcpserver->enable_data_server, ext_tcpserver->enable_plc_server);
    }
    catch(...) {
      return SYS_CONFIG_LOAD_FAILED;
    }
    return 0;
  }
  return err;
}

int SystemConfiguration::read_serial_parameters(struct serial_config *ext_serial) {
  if(is_parse_success) {
    try {
      SPRINT("SystemConfig-load_parameters");

      /*** loading serial configurations  ***/
      if(parser.read_node_value("peripheral_config.serial.enable_serial", &tmp_int) == 0)
        ext_serial->enable_serial = tmp_int;
      if(parser.read_node_value("peripheral_config.serial.baud_rate", &tmp_int) == 0)
        ext_serial->baud_rate = tmp_int;
      if(parser.read_node_value("peripheral_config.serial.parity", &tmp_int) == 0)
        ext_serial->parity = tmp_int;
      if(parser.read_node_value("peripheral_config.serial.bits", &tmp_int) == 0)
        ext_serial->bits = tmp_int;
      if(parser.read_node_value("peripheral_config.serial.stop_bits", &tmp_int) == 0)
        ext_serial->stop_bits = tmp_int;
      if(parser.read_node_value("peripheral_config.serial.flow_control", &tmp_int) == 0)
        ext_serial->flow_control = tmp_int;

      // debug SPRINT
      SPRINT("[ serial ]");
      SPRINT(ext_serial->baud_rate, ext_serial->parity);
      SPRINT(ext_serial->bits, ext_serial->stop_bits, ext_serial->flow_control);
    }
    catch(...) {
      return SYS_CONFIG_LOAD_FAILED;
    }
    return 0;
  }
  return err;
}

int SystemConfiguration::write_sensor_1_config(struct sensor_config *ext_sensor) {
  if(is_parse_success) {
    try {
    	SPRINT("SystemConfig-write_sensor_1_config");
      int err = 0;

      /*** writing Sensor configuration to file ***/
      tmp_int = ext_sensor->enable_trigger_mode;
      err += parser.write_node_value("sensor_config.sensor_1.enable_trigger_mode", tmp_int);

      tmp_int = ext_sensor->image_start_x;
      err += parser.write_node_value("sensor_config.sensor_1.image_start_x", tmp_int);

      tmp_int = ext_sensor->image_start_y;
      err += parser.write_node_value("sensor_config.sensor_1.image_start_y", tmp_int);

      tmp_int = ext_sensor->image_width;
      err += parser.write_node_value("sensor_config.sensor_1.image_width", tmp_int);

      tmp_int = ext_sensor->image_height;
      err += parser.write_node_value("sensor_config.sensor_1.image_height", tmp_int);

      tmp_int = ext_sensor->enable_auto_exposure;
      err += parser.write_node_value("sensor_config.sensor_1.enable_auto_exposure", tmp_int);

      tmp_float = ext_sensor->exposure_time;
      err += parser.write_node_value("sensor_config.sensor_1.exposure_time", tmp_float);

      tmp_int = ext_sensor->enable_white_balancing;
      err += parser.write_node_value("sensor_config.sensor_1.enable_white_balancing", tmp_int);

      tmp_int = ext_sensor->low_value;
      err += parser.write_node_value("sensor_config.sensor_1.low_value", tmp_int);

      tmp_int = ext_sensor->high_value;
      err += parser.write_node_value("sensor_config.sensor_1.high_value", tmp_int);

      tmp_int = ext_sensor->enable_auto_again;
      err += parser.write_node_value("sensor_config.sensor_1.enable_auto_again", tmp_int);

      tmp_float = ext_sensor->again_value;
      err += parser.write_node_value("sensor_config.sensor_1.again_value", tmp_float);

      tmp_int = ext_sensor->enable_auto_dgain;
      err += parser.write_node_value("sensor_config.sensor_1.enable_auto_dgain", tmp_int);

      tmp_float = ext_sensor->dgain_gr_value;
      err += parser.write_node_value("sensor_config.sensor_1.dgain_gr_value", tmp_float);

      tmp_float = ext_sensor->dgain_b_value;
      err += parser.write_node_value("sensor_config.sensor_1.dgain_b_value", tmp_float);

      tmp_float = ext_sensor->dgain_r_value;
      err += parser.write_node_value("sensor_config.sensor_1.dgain_r_value", tmp_float);

      tmp_float = ext_sensor->dgain_gb_value;
      err += parser.write_node_value("sensor_config.sensor_1.dgain_gb_value", tmp_float);


      if(err < 0)
        return SYS_SENSOR_CONFIG_WRITE_FAILED;
    }
    catch(...) {
      return SYS_SENSOR_CONFIG_WRITE_FAILED;
    }
    save_sys();
    return 0;
  }
  return err;
}

int SystemConfiguration::write_sensor_2_config(struct sensor_config *ext_sensor) {
  if(is_parse_success) {
    try {
    	SPRINT("SystemConfig-write_sensor_2_config");
      int err = 0;

      /*** writing Sensor configuration to file ***/
      tmp_int = ext_sensor->enable_trigger_mode;
      err += parser.write_node_value("sensor_config.sensor_2.enable_trigger_mode", tmp_int);

      tmp_int = ext_sensor->image_start_x;
      err += parser.write_node_value("sensor_config.sensor_2.image_start_x", tmp_int);

      tmp_int = ext_sensor->image_start_y;
      err += parser.write_node_value("sensor_config.sensor_2.image_start_y", tmp_int);

      tmp_int = ext_sensor->image_width;
      err += parser.write_node_value("sensor_config.sensor_2.image_width", tmp_int);

      tmp_int = ext_sensor->image_height;
      err += parser.write_node_value("sensor_config.sensor_2.image_height", tmp_int);

      tmp_int = ext_sensor->enable_auto_exposure;
      err += parser.write_node_value("sensor_config.sensor_2.enable_auto_exposure", tmp_int);

      tmp_float = ext_sensor->exposure_time;
      err += parser.write_node_value("sensor_config.sensor_2.exposure_time", tmp_float);

      tmp_int = ext_sensor->enable_white_balancing;
      err += parser.write_node_value("sensor_config.sensor_2.enable_white_balancing", tmp_int);

      tmp_int = ext_sensor->low_value;
      err += parser.write_node_value("sensor_config.sensor_2.low_value", tmp_int);

      tmp_int = ext_sensor->high_value;
      err += parser.write_node_value("sensor_config.sensor_2.high_value", tmp_int);

      tmp_int = ext_sensor->enable_auto_again;
      err += parser.write_node_value("sensor_config.sensor_2.enable_auto_again", tmp_int);

      tmp_float = ext_sensor->again_value;
      err += parser.write_node_value("sensor_config.sensor_2.again_value", tmp_float);

      tmp_int = ext_sensor->enable_auto_dgain;
      err += parser.write_node_value("sensor_config.sensor_2.enable_auto_dgain", tmp_int);

      tmp_float = ext_sensor->dgain_gr_value;
      err += parser.write_node_value("sensor_config.sensor_2.dgain_gr_value", tmp_float);

      tmp_float = ext_sensor->dgain_b_value;
      err += parser.write_node_value("sensor_config.sensor_2.dgain_b_value", tmp_float);

      tmp_float = ext_sensor->dgain_r_value;
      err += parser.write_node_value("sensor_config.sensor_2.dgain_r_value", tmp_float);

      tmp_float = ext_sensor->dgain_gb_value;
      err += parser.write_node_value("sensor_config.sensor_2.dgain_gb_value", tmp_float);

      if(err < 0)
        return SYS_SENSOR_CONFIG_WRITE_FAILED;
    }
    catch(...) {
      return SYS_SENSOR_CONFIG_WRITE_FAILED;
    }
    save_sys();
    return 0;
  }
  return err;
}

int SystemConfiguration::write_eth0_config(struct ethernet_config *ext_eth0) {
  if(is_parse_success) {
    try {
    	SPRINT("SystemConfig-write_eth0_config");
      /*** writing eth0 configuration to file ***/
      tmp_string = ext_eth0->ip_address;
      parser.write_node_value("network_config.eth0.ip_address", tmp_string);

      tmp_string = ext_eth0->ip_netmask;
      parser.write_node_value("network_config.eth0.ip_netmask", tmp_string);

      tmp_string = ext_eth0->ip_network;
      parser.write_node_value("network_config.eth0.ip_network", tmp_string);

      tmp_string = ext_eth0->ip_gateway;
      parser.write_node_value("network_config.eth0.ip_gateway", tmp_string);
    }
    catch(...) {
      return SYS_NETWORK_CONFIG_WRITE_FAILED;
    }
    save_sys();
    return 0;
  }
  return err;
}

int SystemConfiguration::write_wlan0_config(struct wifi_config *ext_wlan0) {
  if(is_parse_success) {
    try {
      SPRINT("SystemConfig-write_wlan0_config");
      /*** writing eth0 configuration to file ***/
      tmp_string = ext_wlan0->ip_address;
      parser.write_node_value("network_config.wlan0.ip_address", tmp_string);

      tmp_string = ext_wlan0->ip_netmask;
      parser.write_node_value("network_config.wlan0.ip_netmask", tmp_string);

      tmp_string = ext_wlan0->ip_network;
      parser.write_node_value("network_config.wlan0.ip_network", tmp_string);

      tmp_string = ext_wlan0->ip_gateway;
      parser.write_node_value("network_config.wlan0.ip_gateway", tmp_string);

      tmp_string = ext_wlan0->SSID;
      parser.write_node_value("network_config.wlan0.SSID", tmp_string);

      tmp_string = ext_wlan0->PSWD;
      parser.write_node_value("network_config.wlan0.PSWD", tmp_string);

      tmp_int = ext_wlan0->WiFi_mode;
      parser.write_node_value("network_config.wlan0.WiFi_mode", tmp_int);

      tmp_string = ext_wlan0->AP_gateway;
      parser.write_node_value("network_config.wlan0.AP_gateway", tmp_string);

      tmp_string = ext_wlan0->AP_SSID;
      parser.write_node_value("network_config.wlan0.AP_SSID", tmp_string);

      tmp_string = ext_wlan0->AP_PSWD;
      parser.write_node_value("network_config.wlan0.AP_PSWD", tmp_string);
    }
    catch(...) {
      return SYS_NETWORK_CONFIG_WRITE_FAILED;
    }
    save_sys();
    return 0;
  }
  return err;
}

int SystemConfiguration::write_strobe_config(struct strobe_config *ext_strobe) {
  if(is_parse_success) {
    try {
    	SPRINT("SystemConfig-write_strobe_config");
      /*** writing strobe configuration to file ***/
      tmp_int = ext_strobe->enable_strobe;
      parser.write_node_value("peripheral_config.strobe.enable_strobe", tmp_int);

      tmp_int = ext_strobe->enable_manual_mode;
      parser.write_node_value("peripheral_config.strobe.enable_manual_mode", tmp_int);

      tmp_int = ext_strobe->strobe_on_time;
      parser.write_node_value("peripheral_config.strobe.strobe_on_time", tmp_int);
    }
    catch(...) {
      return SYS_PERIPH_CONFIG_WRITE_FAILED;
    }
    save_sys();
    return 0;
  }
  return err;
}

int SystemConfiguration::write_tcpserver_config(struct tcpserver_config *ext_tcpserver) {
  if(is_parse_success) {
    try {
      SPRINT("SystemConfig-write_tcpserver_config");
      /*** writing peripheral configuration to file ***/
      tmp_int = ext_tcpserver->enable_image_server;
      parser.write_node_value("peripheral_config.tcp_server.enable_image_server", tmp_int);

      tmp_int = ext_tcpserver->display_image_quality;
      parser.write_node_value("peripheral_config.tcp_server.display_image_quality", tmp_int);

      tmp_int = ext_tcpserver->enable_data_server;
      parser.write_node_value("peripheral_config.tcp_server.enable_data_server", tmp_int);

      tmp_int = ext_tcpserver->enable_plc_server;
      parser.write_node_value("peripheral_config.tcp_server.enable_plc_server", tmp_int);
    }
    catch(...) {
      return SYS_PERIPH_CONFIG_WRITE_FAILED;
    }
    save_sys();
    return 0;
  }
  return err;
}

int SystemConfiguration::write_serial_config(struct serial_config *ext_serial) {
  if(is_parse_success) {
    try {
      SPRINT("SystemConfig-write_serial_config");

      /*** writing peripheral configuration to file ***/
      tmp_int = ext_serial->enable_serial;
      parser.write_node_value("peripheral_config.serial.enable_serial", tmp_int);

      tmp_int = ext_serial->baud_rate;
      parser.write_node_value("peripheral_config.serial.baud_rate", tmp_int);

      tmp_int = ext_serial->parity;
      parser.write_node_value("peripheral_config.serial.parity", tmp_int);

      tmp_int = ext_serial->bits;
      parser.write_node_value("peripheral_config.serial.bits", tmp_int);

      tmp_int = ext_serial->stop_bits;
      parser.write_node_value("peripheral_config.serial.stop_bits", tmp_int);

      tmp_int = ext_serial->flow_control;
      parser.write_node_value("peripheral_config.serial.flow_control", tmp_int);
    }
    catch(...) {
      return SYS_PERIPH_CONFIG_WRITE_FAILED;
    }
    save_sys();
    return 0;
  }
  return err;
}

int SystemConfiguration::write_encoder_config(struct encoder_config *ext_encoder) {
  if(is_parse_success) {
    try {
      SPRINT("SystemConfig-write_encoder_config");

      /*** writing peripheral configuration to file ***/
      tmp_int = ext_encoder->port;
      parser.write_node_value("peripheral_config.encoder_module.port", tmp_int);

      tmp_int = ext_encoder->position;
      parser.write_node_value("peripheral_config.encoder_module.position", tmp_int);

      tmp_int = ext_encoder->encoder_ppr;
      parser.write_node_value("peripheral_config.encoder_module.encoder_PPR", tmp_int);

      tmp_int = ext_encoder->trigger_reference;
      parser.write_node_value("peripheral_config.encoder_module.trigger_reference", tmp_int);

      tmp_int = ext_encoder->gear_ratio;
      parser.write_node_value("peripheral_config.encoder_module.gear_ratio", tmp_int);
    }
    catch(...) {
      return SYS_PERIPH_CONFIG_WRITE_FAILED;
    }
    save_sys();
    return 0;
  }
  return err;
}

int SystemConfiguration::configure_ethernet(const struct ethernet_config *eth0) {
  int err = 0;
  try {
    err += set_network_configuration(eth_0, ip_address, eth0->ip_address);
    err += set_network_configuration(eth_0, ip_network, eth0->ip_network);
    err += set_network_configuration(eth_0, ip_gateway, eth0->ip_gateway);
    err += set_network_configuration(eth_0, ip_inet, "static");
  }
  catch(...) {
    return UPDATE_NETWORK_CONFIG_FAILED;
  }
  if(err < 0)
    return UPDATE_NETWORK_CONFIG_FAILED;

  return 0;
}

int SystemConfiguration::configure_wifi(const struct wifi_config *wlan0) {
  int err = 0;
  try {
    err += set_network_configuration(wlan_0, ip_address, wlan0->ip_address);
    err += set_network_configuration(wlan_0, ip_netmask, wlan0->ip_netmask);
    err += set_network_configuration(wlan_0, ip_network, wlan0->ip_network);
    err += set_network_configuration(wlan_0, ip_gateway, wlan0->ip_gateway);
    err += set_network_configuration(wlan_0, ip_inet, "static");

    ofstream myfile;
    myfile.open (WIFI_CONFIG, std::ofstream::out | std::ofstream::trunc);
    myfile << "WIFI_MODE=" + to_string(wlan0->WiFi_mode);     // updating wifi mode
    myfile << "\nWIFI_STN_SSID=" + wlan0->SSID;               // updating stn_ssid
    myfile << "\nWIFI_STN_PSWD=" + wlan0->PSWD;               // updating stn_pswd
    myfile << "\nWIFI_AP_SSID=" + wlan0->AP_SSID;             // updating ap_ssid
    myfile << "\nWIFI_AP_PSWD=" + wlan0->AP_PSWD;             // updating ap_pswd
    myfile << "\nWIFI_AP_GATEWAY=" + wlan0->AP_gateway;       // updating ap_gateway
    myfile.close();
  }
  catch(...) {
    return UPDATE_NETWORK_CONFIG_FAILED;
  }
  if(err < 0) {
    return UPDATE_NETWORK_CONFIG_FAILED;
  }

  return 0;
}

int SystemConfiguration::configure_strobe(const struct strobe_config *strobe) {
  int err = 0;

  //-- updating Strobe_1 configurations --//
  if(strobe->enable_strobe) {
    if(strobe->enable_manual_mode) {
      err = Set_Strobe_1_Mode_MANUAL();
      if(err == 0)
        err = Set_Strobe_1_Manual_TIME(strobe->strobe_on_time);
    }
    else {
      err = Set_Strobe_1_Mode_EXTERNAL();
    }
  }
  else {
    err = Set_Strobe_1_OFF();
  }

  return err;
}

int SystemConfiguration::set_sensor_configuration(struct command *sys_cmd, char *parameter_value,
                                            struct command *sys_ack, struct sensor_config *sensor) {
  int err = 0;
  sys_ack->command_id = sys_cmd->command_id;
  sys_ack->sub_command = sys_cmd->sub_command;

  switch(sys_cmd->sub_command) {
    case SET_ALL_SNSR_PARAMS: {
      SPRINT("SET_ALL_SNSR_PARAMS");
      memcpy((char*) sensor, parameter_value, sys_cmd->param_size);
      SPRINT(sensor->enable_trigger_mode);
      SPRINT(sensor->enable_auto_exposure, sensor->exposure_time);
      SPRINT(sensor->enable_auto_again, sensor->again_value);
      SPRINT(sensor->image_start_x, sensor->image_start_y, sensor->image_width, sensor->image_height);
      SPRINT(sensor->enable_auto_dgain, sensor->dgain_gr_value, sensor->dgain_b_value, sensor->dgain_r_value, sensor->dgain_gb_value);
      break;
    }

    case SET_SNSR_TRIGGER_MODE: {
      memcpy((char*) &sensor->enable_trigger_mode, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_TRIGGER_MODE", sensor->enable_trigger_mode);
      break;
    }

    case SET_SNSR_START_X: {
      memcpy((char*) &sensor->image_start_x, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_START_X", sensor->image_start_x);
      break;
    }

    case SET_SNSR_START_Y: {
      memcpy((char*) &sensor->image_start_y, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_START_Y", sensor->image_start_y);
      break;
    }

    case SET_SNSR_WIDTH: {
      memcpy((char*) &sensor->image_width, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_WIDTH", sensor->image_width);
      break;
    }

    case SET_SNSR_HEIGHT: {
      memcpy((char*) &sensor->image_height, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_HEIGHT", sensor->image_height);
      break;
    }

    case SET_SNSR_EXP_AUTO: {
      memcpy((char*) &sensor->enable_auto_exposure, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_EXP_AUTO",sensor->enable_auto_exposure);
      break;
    }

    case SET_SNSR_EXP_TIME: {
      memcpy((char*) &sensor->exposure_time, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_EXP_TIME", sensor->exposure_time);
      break;
    }

    case SET_SNSR_WB_ENABLE: {
      memcpy((char*) &sensor->enable_white_balancing, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_WB_ENABLE", sensor->enable_white_balancing);
      break;
    }

    case SET_SNSR_WB_LOW: {
      memcpy((char*) &sensor->low_value, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_WB_LOW", sensor->low_value);
      break;
    }

    case SET_SNSR_WB_HIGH: {
      memcpy((char*) &sensor->high_value, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_WB_HIGH", sensor->high_value);
      break;
    }

    case SET_SNSR_AGAIN_AUTO: {
      memcpy((char*) &sensor->enable_auto_again, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_AGAIN_AUTO", sensor->enable_auto_again);
      break;
    }

    case SET_SNSR_AGAIN: {
      memcpy((char*) &sensor->again_value, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_AGAIN", sensor->again_value);
      break;
    }

    case SET_SNSR_DGAIN_AUTO: {
      memcpy((char*) &sensor->enable_auto_dgain, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_DGAIN_AUTO", sensor->enable_auto_dgain);
      break;
    }

    case SET_SNSR_DGAIN_GR: {
      memcpy((char*) &sensor->dgain_gr_value, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_DGAIN_GR", sensor->dgain_gr_value);
      break;
    }

    case SET_SNSR_DGAIN_B: {
      memcpy((char*) &sensor->dgain_b_value, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_DGAIN_B", sensor->dgain_b_value);
      break;
    }

    case SET_SNSR_DGAIN_R: {
      memcpy((char*) &sensor->dgain_r_value, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_DGAIN_R", sensor->dgain_r_value);
      break;
    }

    case SET_SNSR_DGAIN_GB: {
      memcpy((char*) &sensor->dgain_gb_value, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SNSR_DGAIN_GB", sensor->dgain_gb_value);
      break;
    }

    default: {
      SPRINT("INVALID_SUB_COMMAND", sys_cmd->sub_command);
      err = INVALID_SUB_COMMAND;
      break;
    }
  }

  return err;
}

int SystemConfiguration::set_ethernet_configuration(struct command *sys_cmd, char *parameter_value,
                                            struct command *sys_ack, struct ethernet_config *eth0) {
  int err = 0;
  sys_ack->command_id = sys_cmd->command_id;
  sys_ack->sub_command = sys_cmd->sub_command;

  struct sockaddr_in sa;

  switch(sys_cmd->sub_command) {
    case SET_ALL_NTWRK_PARAMS: {
      SPRINT("ALL SET_ALL_NTWRK_PARAMS");
      return INVALID_PARAM_VALUE;
      break;
    }

    case SET_IP_ADDRESS: {
      char char_array[sys_cmd->param_size+1];
      strncpy(char_array, parameter_value, sys_cmd->param_size);
      char_array[sys_cmd->param_size] = '\0';
      SPRINT(char_array);
      string ip(char_array);
      if(inet_pton(AF_INET, ip.c_str(), &(sa.sin_addr)) == 1) {
        eth0->ip_address = ip;

        reverse(ip.begin(), ip.end());
        string token = ip.substr(ip.find("."));
        reverse(token.begin(), token.end());

        eth0->ip_network = token + "0";
        eth0->ip_gateway = token + "1";

        SPRINT("SET_IP_ADDRESS", eth0->ip_address, eth0->ip_network, eth0->ip_gateway);
      }
      else
        return INVALID_PARAM_VALUE;
      break;
    }

    default: {
      SPRINT("INVALID_SUB_COMMAND", sys_cmd->sub_command);
      err = INVALID_SUB_COMMAND;
      break;
    }
  }
  return err;
}

int SystemConfiguration::set_wifi_configuration(struct command *sys_cmd, char *parameter_value,
                                               struct command *sys_ack, struct wifi_config *wlan0) {
  int err = 0;
  sys_ack->command_id = sys_cmd->command_id;
  sys_ack->sub_command = sys_cmd->sub_command;

  struct sockaddr_in sa;

  switch(sys_cmd->sub_command) {
    case SET_ALL_NTWRK_PARAMS: {
      SPRINT("ALL SET_ALL_NTWRK_PARAMS");
      return INVALID_PARAM_VALUE;
      break;
    }

    case SET_IP_ADDRESS: {
      char char_array[sys_cmd->param_size+1];
      strncpy(char_array, parameter_value, sys_cmd->param_size);
      char_array[sys_cmd->param_size] = '\0';
      string ip(char_array);
      if(inet_pton(AF_INET, ip.c_str(), &(sa.sin_addr)) == 1) {
        wlan0->ip_address = ip;

        reverse(ip.begin(), ip.end());
        string token = ip.substr(ip.find("."));
        reverse(token.begin(), token.end());

        wlan0->ip_network = token + "0";
        wlan0->ip_gateway = token + "1";

        SPRINT("SET_IP_ADDRESS", wlan0->ip_address, wlan0->ip_network, wlan0->ip_gateway);
      }
      else
        return INVALID_PARAM_VALUE;
      break;
    }

    case SET_SSID: {
      char char_array[sys_cmd->param_size+1];
      strncpy(char_array, parameter_value, sys_cmd->param_size);
      char_array[sys_cmd->param_size] = '\0';
      string SSID(char_array);
      wlan0->SSID = SSID;
      SPRINT("SET_SSID", wlan0->SSID);
      break;
    }

    case SET_PSWD: {
      SPRINT("SET_PSWD");
      char char_array[sys_cmd->param_size+1];
      strncpy(char_array, parameter_value, sys_cmd->param_size);
      char_array[sys_cmd->param_size] = '\0';
      string PSWD(char_array);
      wlan0->PSWD = PSWD;
      SPRINT("SET_PSWD", wlan0->PSWD);
      break;
    }

    case SET_WIFI_MODE: {
      memcpy((char*) &wlan0->WiFi_mode, parameter_value, sys_cmd->param_size);
      SPRINT("SET_WIFI_MODE", wlan0->WiFi_mode);
      break;
    }

    case SET_AP_GATEWAY: {
      SPRINT("SET_AP_GATEWAY");
      char char_array[sys_cmd->param_size+1];
      strncpy(char_array, parameter_value, sys_cmd->param_size);
      char_array[sys_cmd->param_size] = '\0';
      string AP_gateway(char_array);
      wlan0->AP_gateway = AP_gateway;
      SPRINT("SET_AP_gateway", wlan0->AP_gateway);
      break;
    }

    case SET_AP_SSID: {
      SPRINT("SET_AP_SSID");
      char char_array[sys_cmd->param_size+1];
      strncpy(char_array, parameter_value, sys_cmd->param_size);
      char_array[sys_cmd->param_size] = '\0';
      string AP_SSID(char_array);
      wlan0->AP_SSID = AP_SSID;
      SPRINT("SET_AP_SSID", wlan0->AP_SSID);
      break;
    }

    case SET_AP_PSWD: {
      SPRINT("SET_AP_PSWD");
      char char_array[sys_cmd->param_size+1];
      strncpy(char_array, parameter_value, sys_cmd->param_size);
      char_array[sys_cmd->param_size] = '\0';
      string AP_PSWD(char_array);
      wlan0->AP_PSWD = AP_PSWD;
      SPRINT("SET_AP_PSWD", wlan0->AP_PSWD);
      break;
    }

    default: {
      SPRINT("INVALID_SUB_COMMAND", sys_cmd->sub_command);
      err = INVALID_SUB_COMMAND;
      break;
    }
  }
  return err;
}

int SystemConfiguration::set_strobe_configuration(struct command *sys_cmd, char *parameter_value,
                                            struct command *sys_ack, struct strobe_config *strobe) {
  int err = 0;
  sys_ack->command_id = sys_cmd->command_id;
  sys_ack->sub_command = sys_cmd->sub_command;

  switch(sys_cmd->sub_command) {
    case SET_ALL_STROBE_PARAMS: {
      memcpy((char*) strobe, parameter_value, sys_cmd->param_size);
      SPRINT("SET_ALL_STROBE_PARAMS");
      break;
    }

    case SET_STROBE_STATE: {
      memcpy((char*) &strobe->enable_strobe, parameter_value, sys_cmd->param_size);
      SPRINT("SET_STROBE_STATE", strobe->enable_strobe);
      break;
    }

    case SET_STROBE_MODE: {
      memcpy((char*) &strobe->enable_manual_mode, parameter_value, sys_cmd->param_size);
      SPRINT("SET_STROBE_MODE", strobe->enable_manual_mode);
      break;
    }

    case SET_STROBE_TIMING: {
      memcpy((char*) &strobe->strobe_on_time, parameter_value, sys_cmd->param_size);
      SPRINT("SET_STROBE_TIMING", strobe->strobe_on_time);
      break;
    }

    default: {
      SPRINT("INVALID_SUB_COMMAND", sys_cmd->sub_command);
      err = INVALID_SUB_COMMAND;
      break;
    }
  }
  return err;
}

int SystemConfiguration::set_tcpserver_configuration(struct command *sys_cmd, char *parameter_value,
                                      struct command *sys_ack, struct tcpserver_config *tcpserver) {
  int err = 0;
  sys_ack->command_id = sys_cmd->command_id;
  sys_ack->sub_command = sys_cmd->sub_command;

  switch(sys_cmd->sub_command) {
    case SET_ALL_TCPSERVER_PARAMS: {
      SPRINT("SET_ALL_PERIPHERAL_PARAMS");
      memcpy((char*) tcpserver, parameter_value, sys_cmd->param_size);
      break;
    }

    case SET_IMAGE_SERVER_STATE: {
      memcpy((char*) &tcpserver->enable_image_server, parameter_value, sys_cmd->param_size);
      SPRINT("SET_IMAGE_SERVER_STATE", tcpserver->enable_image_server);
      break;
    }

    case SET_DISPLAY_IMAGE_QUALITY: {
      memcpy((char*) &tcpserver->display_image_quality, parameter_value, sys_cmd->param_size);
      SPRINT("SET_DISPLAY_IMAGE_QUALITY", tcpserver->display_image_quality);
      break;
    }

    case SET_DATA_SERVER_STATE: {
      memcpy((char*) &tcpserver->enable_data_server, parameter_value, sys_cmd->param_size);
      SPRINT("SET_DATA_SERVER_STATE", tcpserver->enable_data_server);
      break;
    }

    case SET_PLC_SERVER_STATE: {
      memcpy((char*) &tcpserver->enable_plc_server, parameter_value, sys_cmd->param_size);
      SPRINT("SET_PLC_SERVER_STATE", tcpserver->enable_plc_server);
      break;
    }

    default: {
      SPRINT("INVALID_SUB_COMMAND", sys_cmd->sub_command);
      err = INVALID_SUB_COMMAND;
      break;
    }
  }
  return err;
}

int SystemConfiguration::set_serial_configuration(struct command *sys_cmd, char *parameter_value,
                                            struct command *sys_ack, struct serial_config *serial) {
  int err = 0;
  sys_ack->command_id = sys_cmd->command_id;
  sys_ack->sub_command = sys_cmd->sub_command;

  switch(sys_cmd->sub_command) {
    case SET_ALL_SERIAL_PARAMS: {
      SPRINT("SET_ALL_SERIAL_PARAMS");
      memcpy((char*) serial, parameter_value, sys_cmd->param_size);
      break;
    }

    case SET_SERIAL_STATE: {
      memcpy((char*) &serial->enable_serial, parameter_value, sys_cmd->param_size);
      SPRINT("SET_SERIAL_STATE", serial->enable_serial);
      break;
    }

    case SET_BAUD_RATE: {
      memcpy((char*) &serial->baud_rate, parameter_value, sys_cmd->param_size);
      SPRINT("SET_BAUD_RATE", serial->baud_rate);
      break;
    }

    case SET_PARITY: {
      memcpy((char*) &serial->parity, parameter_value, sys_cmd->param_size);
      SPRINT("SET_PARITY", serial->parity);
      break;
    }

    case SET_BITS: {
      memcpy((char*) &serial->bits, parameter_value, sys_cmd->param_size);
      SPRINT("SET_BITS", serial->bits);
      break;
    }

    case SET_STOP_BITS: {
      memcpy((char*) &serial->stop_bits, parameter_value, sys_cmd->param_size);
      SPRINT("SET_STOP_BITS", serial->stop_bits);
      break;
    }

    case SET_FLOW_CONTROL: {
      memcpy((char*) &serial->flow_control, parameter_value, sys_cmd->param_size);
      SPRINT("SET_FLOW_CONTROL", serial->flow_control);
      break;
    }

    default: {
      SPRINT("INVALID_SUB_COMMAND", sys_cmd->sub_command);
      err = INVALID_SUB_COMMAND;
      break;
    }
  }
  return err;
}

int SystemConfiguration::set_encoder_configuration(struct command *sys_cmd, char *parameter_value,
                                            struct command *sys_ack, struct encoder_config *encoder) {
  int err = 0;
  sys_ack->command_id = sys_cmd->command_id;
  sys_ack->sub_command = sys_cmd->sub_command;

  switch(sys_cmd->sub_command) {
    case SET_ALL_ENCODER_PARAMS: {
      SPRINT("SET_ALL_ENCODER_PARAMS");
      memcpy((char*) encoder, parameter_value, sys_cmd->param_size);
      break;
    }

    case SET_ENCODER_IP_ADDR: {
      char char_array[sys_cmd->param_size+1];
      strncpy(char_array, parameter_value, sys_cmd->param_size);
      char_array[sys_cmd->param_size] = '\0';
      SPRINT(char_array);
      string ip_addr(char_array);
      encoder->ip_addr = ip_addr;
      SPRINT("SET_ENCODER_IP_ADDR", encoder->ip_addr);
      break;
    }

    case SET_OPERATION: {
      memcpy((char*) &encoder->operation, parameter_value, sys_cmd->param_size);
      SPRINT("SET_OPERATION", encoder->operation);
      break;
    }

    case SET_PORT: {
      memcpy((char*) &encoder->port, parameter_value, sys_cmd->param_size);
      SPRINT("SET_PORT", encoder->port);
      break;
    }

    case SET_POSITION: {
      memcpy((char*) &encoder->position, parameter_value, sys_cmd->param_size);
      SPRINT("SET_POSITION", encoder->position);
      break;
    }

    case SET_UPDATE_MODE: {
      memcpy((char*) &encoder->update_mode, parameter_value, sys_cmd->param_size);
      SPRINT("SET_UPDATE_MODE", encoder->update_mode);
      break;
    }

    case SET_PPR: {
      memcpy((char*) &encoder->encoder_ppr, parameter_value, sys_cmd->param_size);
      SPRINT("SET_PPR", encoder->encoder_ppr);
      break;
    }

    case SET_TRIGGER_REFERENCE: {
      memcpy((char*) &encoder->trigger_reference, parameter_value, sys_cmd->param_size);
      SPRINT("SET_TRIGGER_REFERENCE", encoder->trigger_reference);
      break;
    }

    case SET_GEAR_RATIO: {
      memcpy((char*) &encoder->gear_ratio, parameter_value, sys_cmd->param_size);
      SPRINT("SET_GEAR_RATIO", encoder->gear_ratio);
      break;
    }

    default: {
      SPRINT("INVALID_SUB_COMMAND", sys_cmd->sub_command);
      err = INVALID_SUB_COMMAND;
      break;
    }
  }
  return err;
}

int SystemConfiguration::get_sensor_1_configuration(struct command *sys_cmd, char *parameter_value,
                                      struct command *sys_ack, const struct sensor_config *sensor) {
  int err = 0;
  sys_ack->command_id = sys_cmd->command_id;
  sys_ack->sub_command = sys_cmd->sub_command;

  switch(sys_cmd->sub_command) {
    case GET_SNSR_EXP_AUTO: {
      sys_ack->param_size = sizeof(sensor->enable_auto_exposure);
      memcpy(parameter_value, (char*) &sensor->enable_auto_exposure, sys_ack->param_size);
      break;
    }

    case GET_SNSR_EXP_TIME: {
      sys_ack->param_size = sizeof(sensor->exposure_time);
      memcpy(parameter_value, (char*) &sensor->exposure_time, sys_ack->param_size);
      break;
    }

    case GET_SNSR_AGAIN_AUTO: {
      sys_ack->param_size = sizeof(sensor->enable_auto_again);
      memcpy(parameter_value, (char*) &sensor->enable_auto_again, sys_ack->param_size);
      break;
    }

    case GET_SNSR_AGAIN: {
      sys_ack->param_size = sizeof(sensor->again_value);
      memcpy(parameter_value, (char*) &sensor->again_value, sys_ack->param_size);
      break;
    }

    case GET_SNSR_RESOLUTION: {
      int resolution[4] = {0};
      resolution[0] = sensor->image_start_x;
      resolution[1] = sensor->image_start_y;
      resolution[2] = sensor->image_width;
      resolution[3] = sensor->image_height;

      sys_ack->param_size = sizeof(resolution);
      memcpy(parameter_value, (char*) &resolution, sys_ack->param_size);
      break;
    }

    case GET_SNSR_DGAIN_AUTO: {
      sys_ack->param_size = sizeof(sensor->enable_auto_dgain);
      memcpy(parameter_value, (char*) &sensor->enable_auto_dgain, sys_ack->param_size);
      break;
    }

    case GET_SNSR_DGAIN_GR: {
      sys_ack->param_size = sizeof(sensor->dgain_gr_value);
      memcpy(parameter_value, (char*) &sensor->dgain_gr_value, sys_ack->param_size);
      break;
    }

    case GET_SNSR_DGAIN_B: {
      sys_ack->param_size = sizeof(sensor->dgain_b_value);
      memcpy(parameter_value, (char*) &sensor->dgain_b_value, sys_ack->param_size);
      break;
    }

    case GET_SNSR_DGAIN_R: {
      sys_ack->param_size = sizeof(sensor->dgain_r_value);
      memcpy(parameter_value, (char*) &sensor->dgain_r_value, sys_ack->param_size);
      break;
    }

    case GET_SNSR_DGAIN_GB: {
      sys_ack->param_size = sizeof(sensor->dgain_gb_value);
      memcpy(parameter_value, (char*) &sensor->dgain_gb_value, sys_ack->param_size);
      break;
    }

    case GET_SNSR_TRIGGER_MODE: {
      sys_ack->param_size = sizeof(sensor->enable_trigger_mode);
      memcpy(parameter_value, (char*) &sensor->enable_trigger_mode, sys_ack->param_size);
      break;
    }

    default: {
      sys_ack->error_code = INVALID_SUB_COMMAND;
      break;
    }
  }
  return err;
}

int SystemConfiguration::get_eth0_configuration(struct command *sys_cmd, char *parameter_value,
                                      struct command *sys_ack, const struct ethernet_config *eth0) {
  std::cout << "Getting Network Configurations" <<std::endl;

  int err = 0;
  sys_ack->command_id = sys_cmd->command_id;
  sys_ack->sub_command = sys_cmd->sub_command;

  switch(sys_cmd->sub_command) {
    case GET_IP_ADDRESS: {
      sys_ack->param_size = sizeof(eth0->ip_address);
      strncpy(parameter_value, eth0->ip_address.c_str(), sizeof(parameter_value));
      break;
    }

    case GET_IP_NETMASK: {
      sys_ack->param_size = sizeof(eth0->ip_netmask);
      strncpy(parameter_value, eth0->ip_netmask.c_str(), sizeof(parameter_value));
      break;
    }

    case GET_IP_GATEWAY: {
      sys_ack->param_size = sizeof(eth0->ip_gateway);
      strncpy(parameter_value, eth0->ip_gateway.c_str(), sizeof(parameter_value));
      break;
    }

    case GET_MAC_ID: {
      // TODO: Add snippet to retrieve MAC-ID
      break;
    }

    default: {
      sys_ack->error_code = INVALID_SUB_COMMAND;
      err = INVALID_SUB_COMMAND;
      break;
    }
  }
  return err;
}

int SystemConfiguration::get_strobe_1_configuration(struct command *sys_cmd, char *parameter_value,
                                    struct command *sys_ack,  const struct strobe_config *strobe) {
  int err = 0;
  sys_ack->command_id = sys_cmd->command_id;
  sys_ack->sub_command = sys_cmd->sub_command;

  switch(sys_cmd->sub_command) {
    case GET_STROBE_STATE: {
      sys_ack->param_size = sizeof(strobe->enable_strobe);
      memcpy(parameter_value, (char*) &strobe->enable_strobe, sys_ack->param_size);
      break;
    }

    case GET_STROBE_MODE: {
      sys_ack->param_size = sizeof(strobe->enable_manual_mode);
      memcpy(parameter_value, (char*) &strobe->enable_manual_mode, sys_ack->param_size);
      break;
    }

    case GET_STROBE_TIMING: {
      sys_ack->param_size = sizeof(strobe->strobe_on_time);
      memcpy(parameter_value, (char*) &strobe->strobe_on_time, sys_ack->param_size);
      break;
    }

    default: {
      err = INVALID_SUB_COMMAND;
      break;
    }
  }
  return err;
}

void SystemConfiguration::save_sys() {
	SPRINT("SystemConfig-save");
  parser.save_file();
  err = 0;
  tmp_int = 0;
  tmp_float = 0;
  tmp_string = "";
}
