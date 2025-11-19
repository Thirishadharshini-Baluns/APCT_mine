/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : app_config
 * @Author      : Viswakumaran Boopathi
 * @Class       : ApplicationConfiguration
 * @Description : A class to provide means for writing/reading application
 *                configurations to/from XML file
 */
/**************************************************************************************************/

#include "app_config.hpp"
#include "app_variables.hpp"

#include <sstream>

#include "system_configurations/globals.hpp"
#include "system_configurations/sys_errors.hpp"

using namespace nuera;


ApplicationConfiguration::ApplicationConfiguration(std::string xml_file_path) {
	SPRINT("AppConfig-constructor");
  file_path = xml_file_path;
  root_node = "application_configurations";
  err = 0;
  tmp_int = 0;
  tmp_float = 0;
  tmp_string = "";

  is_parse_success = false;
}

ApplicationConfiguration::~ApplicationConfiguration() {
	SPRINT("AppConfig-destructor")
  parser.save_file();
}

int ApplicationConfiguration::parse_app() {
	SPRINT("AppConfig-parsing")
  int uniq_err_code = -70;

  int err_no = parser.parse_doc(file_path, root_node);
  if(err_no < 0)
    return (uniq_err_code + err_no);

  return 0;
}

int ApplicationConfiguration::read_app_configs() {
  int err_no = parse_app();
  if(err_no == 0) {
    try {
    	SPRINT("AppConfig-load_app_params");
      /***  loading app parameters to corresponding app_variables   ***/
      parser.populate_app_configs(var_list);
    }
    catch(...) {
      return APP_CONFIG_LOAD_FAILED;
    }
    return 0;
  }
  return err_no;
}

int ApplicationConfiguration::read_roi_selection(cv::Rect roi_list[], int count) {
  int err_no = parse_app();
  if(err_no == 0) {
    try {
      SPRINT("AppConfig-load_roi");
      int j = 0;
      for(int i=0; i<count; i++) {
        roi_list[i].x       = parser.populate_roi_selection(j++);
        roi_list[i].y       = parser.populate_roi_selection(j++);
        roi_list[i].width   = parser.populate_roi_selection(j++);
        roi_list[i].height  = parser.populate_roi_selection(j++);
      }
    }
    catch(...) {
      return APP_CONFIG_LOAD_FAILED;
    }
    return 0;
  }
  return err_no;
}

int ApplicationConfiguration::write_app_configs() {
  int err_no = parse_app();
  if(err_no == 0) {
    try {
    	SPRINT("AppConfig-update_app_variables");
      parser.overwrite_app_configs(var_list);

    }
    catch(...) {
      return APP_CONFIG_UPDATE_FAILED;
    }
    save_app();
    return 0;
  }
  return err_no;
}

int ApplicationConfiguration::write_roi_selection(cv::Rect roi_list[], int count) {
  int err_no = parse_app();
  if(err_no == 0) {
    try {
      SPRINT("AppConfig-update_roi_selection");
      int j = 0;
      for(int i=0; i<count; i++) {
        parser.overwrite_roi_selection(j++, roi_list[i].x);
        parser.overwrite_roi_selection(j++, roi_list[i].y);
        parser.overwrite_roi_selection(j++, roi_list[i].width);
        parser.overwrite_roi_selection(j++, roi_list[i].height);
      }
    }
    catch(...) {
      return APP_CONFIG_UPDATE_FAILED;
    }
    save_app();
    return 0;
  }
  return err_no;
}

int ApplicationConfiguration::process_app_commands(struct nuera::command *app_cmd, char *parameter_value,
                              struct nuera::command *app_ack, struct nuera::app_configs *variable) {
  int id = app_cmd->sub_command;
  try {
    SPRINT("PROCESS_APP_COMMANDS");
    SPRINT(id);

    switch(id) {
// PROCESS_APP_COMMANDS custom section starts here

// PROCESS_APP_COMMANDS custom section ends here
      default: {
        app_ack->command_id = app_cmd->command_id;
        app_ack->sub_command = app_cmd->sub_command;
        SPRINT("INVALID_SUB_COMMAND");
        return INVALID_SUB_COMMAND;
      }
    }
    app_ack->error_code = 0;
  }
  catch(...) {
    app_ack->command_id = app_cmd->command_id;
    app_ack->sub_command = app_cmd->sub_command;
    SPRINT("APP_PROCESS_CMD_FAILED")
    return APP_PROCESS_CMD_FAILED;
  }

  app_ack->command_id = app_cmd->command_id;
  app_ack->sub_command = app_cmd->sub_command;
  return 0;
}

int ApplicationConfiguration::update_app_variables(struct nuera::app_configs *variable_reference) {
  // add the variables to be initialized while startup
  SPRINT("UPDATING_APP_VARIABLES");
// UPDATE_APP_VARIABLES custom section starts here

// UPDATE_APP_VARIABLES custom section ends here

  return 0;
}

int ApplicationConfiguration::record_current_app_variables(struct app_configs *variable) {
  try {
    SPRINT("RECORD_APP_VARIABLES");
// RECORD_APP_VARIABLES custom section starts here

// RECORD_APP_VARIABLES custom section ends here
  }
  catch(...) {
    variable->variable_should_be_saved = false;
    SPRINT("APP_VARIABLE_RECORD_FAILED")
    return APP_VARIABLE_RECORD_FAILED;
  }

  variable->variable_should_be_saved = false;
  return write_app_configs();
}

int ApplicationConfiguration::process_roi_selection(struct nuera::command *app_cmd, char *parameter_value,
                                              struct nuera::command *app_ack, cv::Rect roi_list[]) {
  try {
    SPRINT("PROCESS_ROI_SELECTION");
    SPRINT(app_cmd->sub_command);

    int ROI_type = app_cmd->sub_command / 4;    // as each ROI has 4 parameters(x,y,width,height)
    int idx = app_cmd->sub_command % 4;

    SPRINT(ROI_type, idx);

    switch(idx) {
      case 0: {
        memcpy((char*) &roi_list[ROI_type].x, parameter_value, app_cmd->param_size);
        SPRINT("X", roi_list[ROI_type].x);
        break;
      }

      case 1: {
        memcpy((char*) &roi_list[ROI_type].y, parameter_value, app_cmd->param_size);
        SPRINT("Y", roi_list[ROI_type].y);
        break;
      }

      case 2: {
        memcpy((char*) &roi_list[ROI_type].width, parameter_value, app_cmd->param_size);
        SPRINT("W", roi_list[ROI_type].width);
        break;
      }

      case 3: {
        memcpy((char*) &roi_list[ROI_type].height, parameter_value, app_cmd->param_size);
        SPRINT("H", roi_list[ROI_type].height);
        break;
      }


      default: {
        app_ack->command_id = app_cmd->command_id;
        app_ack->sub_command = app_cmd->sub_command;
        SPRINT("INVALID_SUB_COMMAND");
        return INVALID_SUB_COMMAND;
      }
    }

    app_ack->error_code = 0;
  }
  catch(...) {
    app_ack->command_id = app_cmd->command_id;
    app_ack->sub_command = app_cmd->sub_command;
    SPRINT("APP_PROCESS_CMD_FAILED");
    return APP_PROCESS_CMD_FAILED;
  }

  app_ack->command_id = app_cmd->command_id;
  app_ack->sub_command = app_cmd->sub_command;
  return 0;
}

void ApplicationConfiguration::save_app() {
	SPRINT("AppConfig-save");
  parser.save_file();
  err = 0;
  tmp_int = 0;
  tmp_float = 0;
  tmp_string = "";
}

template <typename T>
std::string nuera::to_string_with_precision(const T a_value) {
  int n = 2;
  std::ostringstream out;
  out.precision(n);
  out << std::fixed << a_value;
  return out.str();
}
