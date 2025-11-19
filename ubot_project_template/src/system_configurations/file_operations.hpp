/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : sys_config
 * @Author      : Chrysolin Sudhan
 * @Description : Contains functions to write string contents to a file
 */
/**************************************************************************************************/

#ifndef NUERA_SYSTEM_CONFIGURATIONS_FILE_OPERATIONS_HPP_
#define NUERA_SYSTEM_CONFIGURATIONS_FILE_OPERATIONS_HPP_

#include <string>

/**
 * @brief Read file into string
 *
 * Read all the content of the file and puts it in the string
 *
 * @param[in] file_name - name of file along with the path
 * @param[out] file_content - string in which the content of the file is stored
 * @return negative in case of failure
 */
int get_file_contents(const char *file_name, std::string &file_content);

/**
 * @brief Write string into file
 *
 * @param[in] file_content - string that holds the content to be written into file
 * @param[out] file_name - name of the file to write to, along with its path
 * @return 0 on success -1 on error
 */
int write_string_to_file(std::string &file_content, const char *file_name);


#endif // NUERA_SYSTEM_CONFIGURATIONS_FILE_OPERATIONS_HPP_
