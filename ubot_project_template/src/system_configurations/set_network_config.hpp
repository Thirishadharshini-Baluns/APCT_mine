/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : sys_config
 * @Author      : Chrysolin Sudhan
 * @Description : A function to set the network configurations to the
 *                interfaces file
 */
/**************************************************************************************************/

#ifndef NUERA_SYSTEM_CONFIGURATIONS_SET_NETWORK_CONFIG_HPP_
#define NUERA_SYSTEM_CONFIGURATIONS_SET_NETWORK_CONFIG_HPP_

#include <string>

enum interfaces{eth_0, wlan_0};
enum configs{ip_address, ip_netmask, ip_network, ip_gateway, ip_inet};

/**
 * @brief Set IP configurations
 *
 * Can change IP address, IP mask, IP resolution method using this function
 *
 * @param[in] which_interface - the interface whose ip config has to change. See enum interfaces.
 * @param[in] which_config - the configuration that has to be changed. See enum configs.
 * @param[in] value - value to be set to the configuration
 * @return 0 on success -1 on failure
 */
int set_network_configuration(interfaces which_interface, configs which_config, const std::string value);

#endif // NUERA_SYSTEM_CONFIGURATIONS_SET_NETWORK_CONFIG_HPP_
