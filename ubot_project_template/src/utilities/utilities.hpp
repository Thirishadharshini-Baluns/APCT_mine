/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : utilities
 * @Author      : Viswakumaran Boopathi
 * @Description : Contains utility functions for performing support actions
 */
/**************************************************************************************************/

#ifndef NUERA_UTILITIES_UTILITIES_HPP_
#define NUERA_UTILITIES_UTILITIES_HPP_

#include <string>


int get_mac_id(unsigned char * mac_id_sixbytes);

char *mac_id(const char *iface);

char* get_time_stamp();

int catch_err(int function_return);

std::string get_terminal_response(const char* cmd);

#endif // NUERA_UTILITIES_UTILITIES_HPP_
