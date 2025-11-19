/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : utilities
 * @Author      : Viswakumaran Boopathi
 * @Class       : XMLParser
 * @Description : Class reads an XML file into a linked list and
 *                provides means for reading and updating the values
 */
/**************************************************************************************************/

#ifndef NUERA_XML_PARSER_XML_PARSER_HPP_
#define NUERA_XML_PARSER_XML_PARSER_HPP_

#include <libxml2/libxml/xmlmemory.h>
#include <libxml2/libxml/parser.h>
#include <libxml2/libxml/tree.h>

#include <string>
#include <vector>


/**
 * @brief   A class to parse, read and write the XML file contents
 */
class XMLParser {
  xmlDocPtr doc;
  xmlNodePtr root;
  xmlNodePtr cur;
  const char* doc_name;
  std::string path;
  std::string result;
  std::string empty = "";

public:
  /**
   * @brief   Constructor
   */
  XMLParser();

  /**
   * @brief   Destructor
   */
  ~XMLParser();

  /**
   * @brief   A normal member to parse the XML file and populate the node tree
   *
   * @param   file_path, a string containing the absolute path to the XML file
   * @param   root_name_str, a string containing the root node name of the XML content
   * @return  int, 0 on Success or Error no on Failure
   */
  int parse_doc(std::string file_path, std::string root_name_str);

  /**
   * @brief   A normal member to populate the APP variables as an array of strings
   *
   * @param   var_list[], a string array to which the variables should be loaded
   * @return  int, 0 on Success or -1 on Failure
   */
  int populate_app_configs(std::string var_list[]);

  /**
   * @brief   A normal member to populate the ROI selection parameters
   *
   * @param   idx, an int which specifies the ROI ID of the variable
   * @return  int, 0 on Success or -1 on Failure
   */
  int populate_roi_selection(int idx);

  /**
   * @brief   A normal member to overwrite the current APP configs into the XML file
   *
   * @param   var_list[], a string array containing the latest app variables
   * @return  int, 0 on Success or -1 on Failure
   */
  int overwrite_app_configs(std::string var_list[]);

  /**
   * @brief   A normal member to overwrite the current ROI configs into the XML file
   *
   * @param   id, an integer which specifies the ID of ROI variable
   * @param   value, an integer which specifies the value to be written
   * @return  int, 0 on Success or -1 on Failure
   */
  int overwrite_roi_selection(int id, int value);

  /**
   * @brief   A normal member to write the integer value to the specified node in the XML file
   *
   * @param   node_phrase, a string phrase containing the node hierarchy as comma separated strings
   * @param   value, an int value which should be written to the node
   * @return  int, 0 on Success or -1 on Failure
   */
  int write_node_value(const std::string node_phrase, const int value);

  /**
   * @brief   A normal member to write the float value to the specified node in the XML file
   *
   * @param   node_phrase, a string phrase containing the node hierarchy as comma separated strings
   * @param   value, a float value which should be written to the node
   * @return  int, 0 on Success or -1 on Failure
   */
  int write_node_value(const std::string node_phrase, const float value);

  /**
   * @brief   A normal member to write the string value to the specified node in the XML file
   *
   * @param   node_phrase, a string phrase containing the node hierarchy as comma separated strings
   * @param   value, a string content which should be written to the node
   * @return  int, 0 on Success or -1 on Failure
   */
  int write_node_value(const std::string node_phrase, const std::string value);

  /**
   * @brief   A normal member to read the integer value from the specified node in the XML file
   *
   * @param   node_phrase, a string phrase containing the node hierarchy as comma separated strings
   * @param   value, a pointer to the int which should be assigned with the read value
   * @return  int, 0 on Success or -1 on Failure
   */
  int read_node_value(const std::string node_phrase, int *value);

  /**
   * @brief   A normal member to read the float value from the specified node in the XML file
   *
   * @param   node_phrase, a string phrase containing the node hierarchy as comma separated strings
   * @param   value, a pointer to the float which should be assigned with the read value
   * @return  int, 0 on Success or -1 on Failure
   */
  int read_node_value(const std::string node_phrase, float *value);

  /**
   * @brief   A normal member to read the string value from the specified node in the XML file
   *
   * @param   node_phrase, a string phrase containing the node hierarchy as comma separated strings
   * @param   value, a pointer to the string which should be assigned with the read value
   * @return  int, 0 on Success or -1 on Failure
   */
  int read_node_value(const std::string node_phrase, std::string *value);

  /**
   * @brief   A normal member to save the latest contents into the XML file
   */
  void save_file();

private:
  /**
   * @brief   A normal member to read the node value as string
   *
   * @param   query_rd, string phrase containing the node value as comma separated values
   * @return  string, the node value on Success or empty on Failure
   */
  std::string read_node(const std::string query_rd);

  /**
   * @brief   A normal member to write the string value to the node value
   *
   * @param   query_wr, string phrase containing the node value as comma separated values
   * @param   element, string which should be written to the XML file
   * @return  int, 0 on Success or -1 on Failure
   */
  int write_node(const std::string query_wr, const std::string element);

  std::vector<std::string> parse_keyword(std::string keyword);

  xmlChar* get_parameters(xmlNodePtr);

  xmlChar* get_type(xmlNodePtr);

  xmlChar* get_id(xmlNodePtr);
};

#endif // NUERA_XML_PARSER_XML_PARSER_HPP_
