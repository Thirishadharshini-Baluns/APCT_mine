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

#include "set_network_config.hpp"

#include <stdlib.h>
#include <string.h>
#include <iostream>

#include "file_operations.hpp"

const char* network_interfaces_file = "/etc/network/interfaces";

using namespace std;

int set_network_configuration(interfaces which_interface, configs which_config, const string value)
{
	string str_original, str_new;
	int err;
	const char* network_interfaces_file_copy = "./interfaces_copy";

	/*
	 * Copy the original file to a temporary file
	 */
	char command[300];
	memset(command, '\0', sizeof(command));
	strcpy(command, "cp ");
	strcat(command, network_interfaces_file);
	strcat(command, " ");
	strcat(command, network_interfaces_file_copy);
	system(command);

	/*
	 * Read /etc/network/interfaces file into string 1
	 */
	err = get_file_contents(network_interfaces_file_copy, str_original);
	if (err < 0)
		return -1;

	/*
	 * search for the location of the "which_interface"
	 */
	size_t pos_interface; //position of interface in the file
	switch(which_interface)
	{
    case eth_0:


#ifdef NUERA
    	pos_interface = str_original.find("iface eth0");
#else
    	 pos_interface = str_original.find("iface enp1s0");
#endif

      break;
    case wlan_0:
#ifdef NUERA
     	pos_interface = str_original.find("iface wifi0");
#else
	pos_interface = str_original.find("iface wlan0");
#endif
	break;
    default:
      return -1;
	}
	if (pos_interface == string::npos) /* return error if not found */
		return -1;

	/*
	 * Based on which_config (ip mask / ip address / ip resolution method), find the location of the value in file
	 */
	size_t pos_config; //position of config in the file
	switch(which_config)
	{
    case ip_address:
      // Search for "address", starting from pos_interface
      pos_config = str_original.find("address", pos_interface);
      break;
    case ip_netmask:
      pos_config = str_original.find("netmask", pos_interface);
      break;
    case ip_network:
      pos_config = str_original.find("network", pos_interface);
      break;
    case ip_gateway:
      pos_config = str_original.find("gateway", pos_interface);
      break;
    case ip_inet:
      pos_config = str_original.find("inet ", pos_interface);
      break;
    default:
      return -1;
	}
	if(pos_config == string::npos) /* return error if not found */
		return -1;

	/*
	 * Make sure the next "iface .... " is not there in the list between
	 * location of which_interface and which_config
	 */
	size_t pos_next_iface;
	pos_next_iface = str_original.find("iface", pos_interface+1);
	if (pos_next_iface != string::npos)
	{
		if (pos_config > pos_next_iface)
			return -1;
	}
	else	// Case where there is no "iface" after the which_interface iface.
	  return -1;

	/*
	 * Create the altered file content string
	 */
	//Copy the file contents till location of value from string1 to string2
	str_new.assign(str_original, 0, pos_config);

	//Add the new value to string2
	switch(which_config)
	{
    case ip_address:
      str_new.append("address ");
      break;
    case ip_netmask:
      str_new.append("netmask ");
      break;
    case ip_network:
      str_new.append("network ");
      break;
    case ip_gateway:
      str_new.append("gateway ");
      break;
    case ip_inet:
      str_new.append("inet ");
      break;
    default:
      break;
	}
	str_new.append(value);

	//Copy string1 from next space or newline to end of file to string2
	size_t pos_next_newline;
	pos_next_newline = str_original.find("\n", pos_config);
	str_new.append(str_original, pos_next_newline, string::npos);

	/*
	 * Write string2 to file
	 */
	err = write_string_to_file(str_new, network_interfaces_file_copy);
	if (err < 0)
		return -1;

	/*
	 * Replace the original with the updated copy file
	 */
	char command_2[300];
	memset(command_2, '\0', sizeof(command_2));
	strcpy(command_2, "cp -f ");
	strcat(command_2, network_interfaces_file_copy);
	strcat(command_2, " ");
	strcat(command_2, network_interfaces_file);
	system(command_2);

	return 0;
}
