/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : sys_config
 * @Author      : Chrysolin Sudhan
 * @Description : Contains functions to write string contents to a file
 */
/**************************************************************************************************/

#include "system_configurations/file_operations.hpp"

#include <iostream>
#include <fstream>

using namespace std;

 int get_file_contents(const char *file_name, string &file_content) {
	// Open file as ifstream
	ifstream in(file_name);
	if(!in) {
		perror("get_file_contents: ifstream");
		return -1;
	}

	// Allocate string memory
	in.seekg(0, ios::end);
	file_content.resize(in.tellg());
	in.seekg(0, ios::beg);

	// Read the contents
	in.read(&file_content[0], file_content.size());

	// Close ifstream
	in.close();

	return 0;
}

int write_string_to_file(string &file_content, const char *file_name) {
	ofstream out(file_name);
	if(!out) {
		perror("write_string_to_file: ofstream");
		return -1;
	}

	out << file_content;

	return 0;
}
