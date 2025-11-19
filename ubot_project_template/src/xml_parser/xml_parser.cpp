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

#include "xml_parser.hpp"

#include <iostream>
#include <sstream>
#include <iomanip>      // std::setprecision
#include <list>
#include <algorithm>

using namespace std;


XMLParser::XMLParser() {
  doc = NULL;
  root = NULL;
  cur = NULL;
  doc_name = NULL;
}

XMLParser::~XMLParser() {
  if(doc != NULL) {
    xmlFreeDoc(doc);
  }
}

string XMLParser::read_node(const string query_rd) {
  const char* keyword_char;
  string keyword_str;
  vector<string> query_rd_list;

  query_rd_list = parse_keyword(query_rd);
  reverse(query_rd_list.begin(), query_rd_list.end());

  cur = root->xmlChildrenNode;

  if(!query_rd_list.empty()) {
    keyword_str = query_rd_list.back();
    query_rd_list.pop_back();
    keyword_char = keyword_str.c_str();
  }
  else {
    return empty;
  }

  xmlChar *key;
  while (cur != NULL) {
    if (!xmlStrcmp(cur->name, (const xmlChar *) keyword_char)) {
      if(!query_rd_list.empty()) {
        keyword_str = query_rd_list.back();
        query_rd_list.pop_back();
        keyword_char = keyword_str.c_str();

        cur = cur->xmlChildrenNode;
        continue;
      }
      key = xmlNodeListGetString(doc, cur->xmlChildrenNode, 1);
      result = ((char*)key);
      xmlFree(key);
      return result;
    }
    cur = cur->next;
  }
  return empty;
}

int XMLParser::populate_app_configs(string var_list[]) {
  cur = root->children;
  list<xmlNodePtr> node_list;

  if(cur == NULL) {
    return -1;
  }

  while(cur != NULL) {
    if(xmlStrEqual(cur->name, (const xmlChar*)"app_configs") || xmlStrEqual(cur->name, (const xmlChar*)"quick_menu")) {
      node_list.push_back(cur);
    }
    cur = cur->next;
  }

  for(; node_list.front() != NULL;) {
    cur = node_list.front()->children;
    node_list.pop_front();

    xmlChar *id;
    while(cur != NULL) {
      if(!xmlStrEqual(cur->name, (const xmlChar*)"text") && (!xmlStrEqual(cur->name, (const xmlChar*)"comment"))) {
        id = xmlGetProp(cur, (xmlChar*)"id");
        if(id != NULL) {
          string value(reinterpret_cast<char*>(cur->children->content));
          var_list[stoi(reinterpret_cast<char*>(id))].assign(reinterpret_cast<char*>(cur->children->content));
        }
        node_list.push_back(cur);
      }
      cur = cur->next;
    }
  }

  return 0;
}

int XMLParser::populate_roi_selection(int idx) {
  cur = root->children;
  list<xmlNodePtr> node_list;
  int count = 0;

  if(cur == NULL) {
    return -1;
  }

  while(cur != NULL) {
    if(xmlStrEqual(cur->name, (const xmlChar*)"roi_selection")) {
      node_list.push_back(cur);
      break;
    }
    else {
      cur = cur->next;
    }
  }

  for(; node_list.front() != NULL;) {
    cur = node_list.front()->children;
    node_list.pop_front();

    xmlChar *id;
    while(cur != NULL) {
      if(xmlStrEqual(cur->name, (const xmlChar*)"text")) {
        cur = cur->next;
      }
      else {
        id = xmlGetProp(cur, (xmlChar*)"id");
        if(id != NULL && stoi(reinterpret_cast<char*>(id)) == idx) {
          string value(reinterpret_cast<char*>(cur->children->content));
          return stoi(value);
        }
        node_list.push_back(cur);
        cur = cur->next;
      }
    }
  }

  return 0;
}

int XMLParser::overwrite_app_configs(string var_list[]) {
  cur = root->children;
  list<xmlNodePtr> node_list;

  if(cur == NULL) {
    return -1;
  }

  while(cur != NULL) {
    if(xmlStrEqual(cur->name, (const xmlChar*)"app_configs") || xmlStrEqual(cur->name, (const xmlChar*)"quick_menu"))
      node_list.push_back(cur);

    cur = cur->next;
  }

  for(; node_list.front() != NULL;) {
    cur = node_list.front()->children;
    node_list.pop_front();

    xmlChar *id;
    xmlChar *status; int limit = 0;
    while(cur != NULL) {
      if(!xmlStrEqual(cur->name, (const xmlChar*)"text") && (!xmlStrEqual(cur->name, (const xmlChar*)"comment"))) {
        id = xmlGetProp(cur, (xmlChar*)"id");
        status = xmlGetProp(cur, (xmlChar*)"status");
        if((id != NULL) && (xmlStrEqual(status, (const xmlChar*)"control"))) {
          string str = var_list[stoi(reinterpret_cast<char*>(id))];
          if(!str.empty())
          	xmlNodeSetContent(cur, (xmlChar*) str.c_str());
        }
        node_list.push_back(cur);
      }
      cur = cur->next;
    }
  }

  return 0;
}

int XMLParser::overwrite_roi_selection(int idx, int value) {
  cur = root->children;
  list<xmlNodePtr> node_list;
  int count = 0;

  if(cur == NULL) {
    return -1;
  }

  while(cur != NULL) {
    if(xmlStrEqual(cur->name, (const xmlChar*)"roi_selection")) {
      node_list.push_back(cur);
      break;
    }
    else {
      cur = cur->next;
    }
  }

  for(; node_list.front() != NULL;) {
    cur = node_list.front()->children;
    node_list.pop_front();

    xmlChar *id;
    while(cur != NULL) {
      if((xmlStrEqual(cur->name, (const xmlChar*)"text")) && (!xmlStrEqual(cur->name, (const xmlChar*)"comment"))) {
        cur = cur->next;
      }
      else {
        id = xmlGetProp(cur, (xmlChar*)"id");
        if(id != NULL && stoi(reinterpret_cast<char*>(id)) == idx)
        {
          string str= to_string(value);
          if(!str.empty())
            xmlNodeSetContent(cur, (xmlChar*) str.c_str());
        }
        node_list.push_back(cur);
        cur = cur->next;
      }
    }
  }

  return 0;
}

int XMLParser::write_node(const string query_wr, const string element) {
  const char* keyword_char;
  string keyword_str;
  vector<string> query_wr_list;

  query_wr_list = parse_keyword(query_wr);
  reverse(query_wr_list.begin(), query_wr_list.end());

  cur = root->xmlChildrenNode;

  if(!query_wr_list.empty()) {
    keyword_str = query_wr_list.back();
    query_wr_list.pop_back();
    keyword_char = keyword_str.c_str();
  }
  else {
    return -1;
  }

  xmlChar *key;
  while (cur != NULL) {
    if (!xmlStrcmp(cur->name, (const xmlChar *) keyword_char)) {
      if(!query_wr_list.empty()) {
        keyword_str = query_wr_list.back();
        query_wr_list.pop_back();
        keyword_char = keyword_str.c_str();
        cur = cur->xmlChildrenNode;
        continue;
      }
      xmlNodeSetContent(cur, (xmlChar*) element.c_str());
      return 0;
    }
    cur = cur->next;
  }
  return -1;
}

vector<string> XMLParser::parse_keyword(string keyword) {
  string delimiter = ".";
  vector<string> list;

  size_t pos = 0;
  string token;
  int i = 0, len = keyword.length();

  while ((pos = keyword.find(delimiter)) != string::npos) {
    token = keyword.substr(0, pos);
    list.push_back(token);
    keyword.erase(0, pos + delimiter.length());
  }
  list.push_back(keyword);

  return list;
}

int XMLParser::parse_doc(string file_path, string root_name_str) {
  path = file_path;
  doc_name = file_path.c_str();
  const char * root_name = root_name_str.c_str();
  try {
    doc = xmlParseFile(doc_name);
  }
  catch(...) {
    xmlFreeDoc(doc);
    return -1;
  }
  if (doc == NULL ) {
    xmlFreeDoc(doc);
    return -2;
  }

  // check if the root is empty
  root = xmlDocGetRootElement(doc);
  if (root == NULL) {
    xmlFreeDoc(doc);
    return -3;
  }

  // check if the root is correct
  if (xmlStrcmp(root->name, (const xmlChar *) root_name)) {
    xmlFreeDoc(doc);
    return -4;
  }
  return 0;
}

xmlChar* XMLParser::get_parameters(xmlNodePtr tmp) {
  if (tmp != NULL) {
    return xmlGetProp(tmp, (const xmlChar *) "parameter_list");
  }
  else {
    std::cout << "Expected attribute not found" << std::endl;
    return NULL;
  }
}

xmlChar* XMLParser::get_type(xmlNodePtr tmp) {
  if (tmp != NULL) {
    return xmlGetProp(tmp, (const xmlChar *) "data_type");
  }
  else {
    std::cout << "Expected attribute not found" << std::endl;
    return NULL;
  }
}

xmlChar* XMLParser::get_id(xmlNodePtr tmp) {
  if (tmp != NULL) {
    return xmlGetProp(tmp, (const xmlChar *) "id");
  }
  else {
    std::cout << "Expected attribute not found" << std::endl;
    return NULL;
  }
}

int XMLParser::write_node_value(const string node_phrase, const int value) {
  return write_node(node_phrase, to_string(value));
}

int XMLParser::write_node_value(const string node_phrase, const float value) {
  stringstream stream;
  stream << fixed << setprecision(2) << value;
  string str_value = stream.str();
  return write_node(node_phrase, str_value);
}

int XMLParser::write_node_value(const string node_phrase, const string value) {
  stringstream stream;
  stream << fixed << setprecision(2) << value;
  string str_value = stream.str();
  return write_node(node_phrase, value);
}

int XMLParser::read_node_value(const string node_phrase, int *value) {
  string tmp;
  tmp = read_node(node_phrase);
  if(tmp == empty) {
    value = 0;
    return -1;
  }
  *value = stoi(tmp);
  return 0;
}

int XMLParser::read_node_value(const string node_phrase, float *value) {
  string tmp;
  tmp = read_node(node_phrase);
  if(tmp == empty) {
    value = 0;
    return -1;
  }
  *value = stof(tmp);
  return 0;
}

int XMLParser::read_node_value(const string node_phrase, string *value) {
  string tmp;
  tmp = read_node(node_phrase);
  if(tmp == empty) {
    value->assign("");
    return -1;
  }
  value->assign(tmp);
  return 0;
}

void XMLParser::save_file() {
  if(doc != NULL) {
    doc_name = path.c_str();
    xmlSaveFileEnc(doc_name, doc, "UTF-8");
  }
}
