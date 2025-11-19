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
case IMG_DISPLAY: {
            memcpy((char*) &variable->img_display, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->img_display);
            SPRINT(IMG_DISPLAY, variable->img_display);
            break;
          }
case ROTATE_IMG: {
            memcpy((char*) &variable->Rotate_img, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->Rotate_img);
            SPRINT(ROTATE_IMG, variable->Rotate_img);
            break;
          }
case CHECK_FOR: {
            memcpy((char*) &variable->check_for, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->check_for);
            SPRINT(CHECK_FOR, variable->check_for);
            break;
          }
case FLAGGING_THRESH_VALUE: {
            memcpy((char*) &variable->flagging_thresh_value, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->flagging_thresh_value);
            SPRINT(FLAGGING_THRESH_VALUE, variable->flagging_thresh_value);
            break;
          }
case FLAGGING_AREA: {
            memcpy((char*) &variable->flagging_area, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->flagging_area);
            SPRINT(FLAGGING_AREA, variable->flagging_area);
            break;
          }
case WIDTH_THRESHOLD_VARIATION: {
            memcpy((char*) &variable->width_threshold_variation, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->width_threshold_variation);
            SPRINT(WIDTH_THRESHOLD_VARIATION, variable->width_threshold_variation);
            break;
          }
case HUE_VALUE: {
            memcpy((char*) &variable->Hue_value, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->Hue_value);
            SPRINT(HUE_VALUE, variable->Hue_value);
            break;
          }
case SATURATION_VALUE: {
            memcpy((char*) &variable->Saturation_value, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->Saturation_value);
            SPRINT(SATURATION_VALUE, variable->Saturation_value);
            break;
          }
case LUMINANCE_VALUE: {
            memcpy((char*) &variable->Luminance_value, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->Luminance_value);
            SPRINT(LUMINANCE_VALUE, variable->Luminance_value);
            break;
          }
case SHIFT_VALUE: {
            memcpy((char*) &variable->shift_value, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->shift_value);
            SPRINT(SHIFT_VALUE, variable->shift_value);
            break;
          }
case EXTRA_EJECTION: {
            memcpy((char*) &variable->extra_ejection, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->extra_ejection);
            SPRINT(EXTRA_EJECTION, variable->extra_ejection);
            break;
          }
case FIRST_HOUR: {
            memcpy((char*) &variable->first_hour, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->first_hour);
            SPRINT(FIRST_HOUR, variable->first_hour);
            break;
          }
case FIRST_MIN: {
            memcpy((char*) &variable->first_min, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->first_min);
            SPRINT(FIRST_MIN, variable->first_min);
            break;
          }
case SECOND_HOUR: {
            memcpy((char*) &variable->second_hour, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->second_hour);
            SPRINT(SECOND_HOUR, variable->second_hour);
            break;
          }
case SECOND_MIN: {
            memcpy((char*) &variable->second_min, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->second_min);
            SPRINT(SECOND_MIN, variable->second_min);
            break;
          }
case THIRD_HOUR: {
            memcpy((char*) &variable->third_hour, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->third_hour);
            SPRINT(THIRD_HOUR, variable->third_hour);
            break;
          }
case THIRD_MIN: {
            memcpy((char*) &variable->third_min, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->third_min);
            SPRINT(THIRD_MIN, variable->third_min);
            break;
          }
case ALGO: {
            memcpy((char*) &variable->algo, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->algo);
            SPRINT(ALGO, variable->algo);
            break;
          }
case WIDTH_RESULT: {
            memcpy((char*) &variable->width_result, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->width_result);
            SPRINT(WIDTH_RESULT, variable->width_result);
            break;
          }
case ANGLE_RESULT: {
            memcpy((char*) &variable->angle_result, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->angle_result);
            SPRINT(ANGLE_RESULT, variable->angle_result);
            break;
          }
case WANDER_RESULT: {
            memcpy((char*) &variable->wander_result, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->wander_result);
            SPRINT(WANDER_RESULT, variable->wander_result);
            break;
          }
case JOB_CFG: {
            std::string str(parameter_value);
            variable->job_cfg = str;
            var_list[id] = variable->job_cfg;
            SPRINT(JOB_CFG, variable->job_cfg);
            break;
          }
case CHANGE_NAME: {
            std::string str(parameter_value);
            variable->change_name = str;
            var_list[id] = variable->change_name;
            SPRINT(CHANGE_NAME, variable->change_name);
            break;
          }
case CURRENT_JOB: {
            std::string str(parameter_value);
            variable->current_job = str;
            var_list[id] = variable->current_job;
            SPRINT(CURRENT_JOB, variable->current_job);
            break;
          }
case LOAD_JOB: {
            memcpy((char*) &variable->load_job, parameter_value, app_cmd->param_size);
            SPRINT(LOAD_JOB, variable->load_job);
            break;
          }
case SAVE_JOB: {
            memcpy((char*) &variable->save_job, parameter_value, app_cmd->param_size);
            SPRINT(SAVE_JOB, variable->save_job);
            break;
          }
case OUTPUT1_ACTIVE_STATE: {
            memcpy((char*) &variable->output1_active_state, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->output1_active_state);
            SPRINT(OUTPUT1_ACTIVE_STATE, variable->output1_active_state);
            break;
          }
case OUTPUT1_ACTIVE_TIME: {
            memcpy((char*) &variable->output1_active_time, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->output1_active_time);
            SPRINT(OUTPUT1_ACTIVE_TIME, variable->output1_active_time);
            break;
          }
case OUTPUT2_ACTIVE_STATE: {
            memcpy((char*) &variable->output2_active_state, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->output2_active_state);
            SPRINT(OUTPUT2_ACTIVE_STATE, variable->output2_active_state);
            break;
          }
case OUTPUT2_ACTIVE_TIME: {
            memcpy((char*) &variable->output2_active_time, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->output2_active_time);
            SPRINT(OUTPUT2_ACTIVE_TIME, variable->output2_active_time);
            break;
          }
case THRESHOLD_TYPE: {
            memcpy((char*) &variable->threshold_type, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->threshold_type);
            SPRINT(THRESHOLD_TYPE, variable->threshold_type);
            break;
          }
case THRESHOLD_VALUE: {
            memcpy((char*) &variable->threshold_value, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->threshold_value);
            SPRINT(THRESHOLD_VALUE, variable->threshold_value);
            break;
          }
case NO_OF_PASS: {
            memcpy((char*) &variable->no_of_pass, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->no_of_pass);
            SPRINT(NO_OF_PASS, variable->no_of_pass);
            break;
          }
case NO_OF_FAIL: {
            memcpy((char*) &variable->no_of_fail, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->no_of_fail);
            SPRINT(NO_OF_FAIL, variable->no_of_fail);
            break;
          }
case CYCLE_SPEED: {
            memcpy((char*) &variable->cycle_speed, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->cycle_speed);
            SPRINT(CYCLE_SPEED, variable->cycle_speed);
            break;
          }
case IMAGE_TO_DISPLAY: {
            memcpy((char*) &variable->image_to_display, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->image_to_display);
            SPRINT(IMAGE_TO_DISPLAY, variable->image_to_display);
            break;
          }
case UPDATE_TEMPLATE: {
            memcpy((char*) &variable->update_template, parameter_value, app_cmd->param_size);
            SPRINT(UPDATE_TEMPLATE, variable->update_template);
            break;
          }
case WANDER_VAR: {
            memcpy((char*) &variable->wander_var, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->wander_var);
            SPRINT(WANDER_VAR, variable->wander_var);
            break;
          }
case WANDER_REF: {
            memcpy((char*) &variable->wander_ref, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->wander_ref);
            SPRINT(WANDER_REF, variable->wander_ref);
            break;
          }
case MIN_DIFF_ANGLE: {
            memcpy((char*) &variable->min_diff_angle, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->min_diff_angle);
            SPRINT(MIN_DIFF_ANGLE, variable->min_diff_angle);
            break;
          }
case LEAST_DIFF_ANGLE: {
            memcpy((char*) &variable->least_diff_angle, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->least_diff_angle);
            SPRINT(LEAST_DIFF_ANGLE, variable->least_diff_angle);
            break;
          }
case WIDTH_VAR: {
            memcpy((char*) &variable->width_var, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->width_var);
            SPRINT(WIDTH_VAR, variable->width_var);
            break;
          }
case WIDTH_REF: {
            memcpy((char*) &variable->width_ref, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->width_ref);
            SPRINT(WIDTH_REF, variable->width_ref);
            break;
          }
case WIDTH_CHECK: {
            memcpy((char*) &variable->width_check, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->width_check);
            SPRINT(WIDTH_CHECK, variable->width_check);
            break;
          }
case WANDER_CHECK: {
            memcpy((char*) &variable->wander_check, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->wander_check);
            SPRINT(WANDER_CHECK, variable->wander_check);
            break;
          }
case ANGLE_CHECK: {
            memcpy((char*) &variable->angle_check, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->angle_check);
            SPRINT(ANGLE_CHECK, variable->angle_check);
            break;
          }
case FLAG_CHECK: {
            memcpy((char*) &variable->flag_check, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->flag_check);
            SPRINT(FLAG_CHECK, variable->flag_check);
            break;
          }
case PRINT_COUNTER: {
            memcpy((char*) &variable->print_counter, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->print_counter);
            SPRINT(PRINT_COUNTER, variable->print_counter);
            break;
          }
case RESET_COUNTER: {
            memcpy((char*) &variable->reset_counter, parameter_value, app_cmd->param_size);
            SPRINT(RESET_COUNTER, variable->reset_counter);
            break;
          }
case CALIB_UPDATE: {
            memcpy((char*) &variable->calib_update, parameter_value, app_cmd->param_size);
            SPRINT(CALIB_UPDATE, variable->calib_update);
            break;
          }
case FAIL_OUT: {
            memcpy((char*) &variable->fail_out, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->fail_out);
            SPRINT(FAIL_OUT, variable->fail_out);
            break;
          }
case LOG_IMG: {
            memcpy((char*) &variable->log_img, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->log_img);
            SPRINT(LOG_IMG, variable->log_img);
            break;
          }
case LOG_GOOD: {
            memcpy((char*) &variable->log_good, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->log_good);
            SPRINT(LOG_GOOD, variable->log_good);
            break;
          }
case SAVE_RAW: {
            memcpy((char*) &variable->Save_Raw, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->Save_Raw);
            SPRINT(SAVE_RAW, variable->Save_Raw);
            break;
          }
case SEND_MAIL: {
            memcpy((char*) &variable->send_mail, parameter_value, app_cmd->param_size);
            SPRINT(SEND_MAIL, variable->send_mail);
            break;
          }
case DEBUG: {
            memcpy((char*) &variable->debug, parameter_value, app_cmd->param_size);
            var_list[id] = to_string_with_precision(variable->debug);
            SPRINT(DEBUG, variable->debug);
            break;
          }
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
variable_reference->img_display = get(var_list[IMG_DISPLAY]);
          SPRINT(variable_reference->img_display);
variable_reference->Rotate_img = get(var_list[ROTATE_IMG]);
          SPRINT(variable_reference->Rotate_img);
variable_reference->check_for = get(var_list[CHECK_FOR]);
          SPRINT(variable_reference->check_for);
variable_reference->flagging_thresh_value = get(var_list[FLAGGING_THRESH_VALUE]);
          SPRINT(variable_reference->flagging_thresh_value);
variable_reference->flagging_area = get(var_list[FLAGGING_AREA]);
          SPRINT(variable_reference->flagging_area);
variable_reference->width_threshold_variation = get(var_list[WIDTH_THRESHOLD_VARIATION]);
          SPRINT(variable_reference->width_threshold_variation);
variable_reference->Hue_value = get(var_list[HUE_VALUE]);
          SPRINT(variable_reference->Hue_value);
variable_reference->Saturation_value = get(var_list[SATURATION_VALUE]);
          SPRINT(variable_reference->Saturation_value);
variable_reference->Luminance_value = get(var_list[LUMINANCE_VALUE]);
          SPRINT(variable_reference->Luminance_value);
variable_reference->shift_value = get(var_list[SHIFT_VALUE]);
          SPRINT(variable_reference->shift_value);
variable_reference->extra_ejection = get(var_list[EXTRA_EJECTION]);
          SPRINT(variable_reference->extra_ejection);
variable_reference->first_hour = get(var_list[FIRST_HOUR]);
          SPRINT(variable_reference->first_hour);
variable_reference->first_min = get(var_list[FIRST_MIN]);
          SPRINT(variable_reference->first_min);
variable_reference->second_hour = get(var_list[SECOND_HOUR]);
          SPRINT(variable_reference->second_hour);
variable_reference->second_min = get(var_list[SECOND_MIN]);
          SPRINT(variable_reference->second_min);
variable_reference->third_hour = get(var_list[THIRD_HOUR]);
          SPRINT(variable_reference->third_hour);
variable_reference->third_min = get(var_list[THIRD_MIN]);
          SPRINT(variable_reference->third_min);
variable_reference->algo = get(var_list[ALGO]);
          SPRINT(variable_reference->algo);
variable_reference->width_result = get(var_list[WIDTH_RESULT]);
          SPRINT(variable_reference->width_result);
variable_reference->angle_result = get(var_list[ANGLE_RESULT]);
          SPRINT(variable_reference->angle_result);
variable_reference->wander_result = get(var_list[WANDER_RESULT]);
          SPRINT(variable_reference->wander_result);
variable_reference->job_cfg = var_list[JOB_CFG];
          SPRINT(variable_reference->job_cfg);
variable_reference->change_name = var_list[CHANGE_NAME];
          SPRINT(variable_reference->change_name);
variable_reference->current_job = var_list[CURRENT_JOB];
          SPRINT(variable_reference->current_job);
variable_reference->output1_active_state = get(var_list[OUTPUT1_ACTIVE_STATE]);
          SPRINT(variable_reference->output1_active_state);
variable_reference->output1_active_time = get(var_list[OUTPUT1_ACTIVE_TIME]);
          SPRINT(variable_reference->output1_active_time);
variable_reference->output2_active_state = get(var_list[OUTPUT2_ACTIVE_STATE]);
          SPRINT(variable_reference->output2_active_state);
variable_reference->output2_active_time = get(var_list[OUTPUT2_ACTIVE_TIME]);
          SPRINT(variable_reference->output2_active_time);
variable_reference->threshold_type = get(var_list[THRESHOLD_TYPE]);
          SPRINT(variable_reference->threshold_type);
variable_reference->threshold_value = get(var_list[THRESHOLD_VALUE]);
          SPRINT(variable_reference->threshold_value);
variable_reference->no_of_pass = get(var_list[NO_OF_PASS]);
          SPRINT(variable_reference->no_of_pass);
variable_reference->no_of_fail = get(var_list[NO_OF_FAIL]);
          SPRINT(variable_reference->no_of_fail);
variable_reference->cycle_speed = get(var_list[CYCLE_SPEED]);
          SPRINT(variable_reference->cycle_speed);
variable_reference->image_to_display = get(var_list[IMAGE_TO_DISPLAY]);
          SPRINT(variable_reference->image_to_display);
variable_reference->wander_var = get(var_list[WANDER_VAR]);
          SPRINT(variable_reference->wander_var);
variable_reference->wander_ref = get(var_list[WANDER_REF]);
          SPRINT(variable_reference->wander_ref);
variable_reference->min_diff_angle = get(var_list[MIN_DIFF_ANGLE]);
          SPRINT(variable_reference->min_diff_angle);
variable_reference->least_diff_angle = get(var_list[LEAST_DIFF_ANGLE]);
          SPRINT(variable_reference->least_diff_angle);
variable_reference->width_var = get(var_list[WIDTH_VAR]);
          SPRINT(variable_reference->width_var);
variable_reference->width_ref = get(var_list[WIDTH_REF]);
          SPRINT(variable_reference->width_ref);
variable_reference->width_check = get(var_list[WIDTH_CHECK]);
          SPRINT(variable_reference->width_check);
variable_reference->wander_check = get(var_list[WANDER_CHECK]);
          SPRINT(variable_reference->wander_check);
variable_reference->angle_check = get(var_list[ANGLE_CHECK]);
          SPRINT(variable_reference->angle_check);
variable_reference->flag_check = get(var_list[FLAG_CHECK]);
          SPRINT(variable_reference->flag_check);
variable_reference->print_counter = get(var_list[PRINT_COUNTER]);
          SPRINT(variable_reference->print_counter);
variable_reference->fail_out = get(var_list[FAIL_OUT]);
          SPRINT(variable_reference->fail_out);
variable_reference->log_img = get(var_list[LOG_IMG]);
          SPRINT(variable_reference->log_img);
variable_reference->log_good = get(var_list[LOG_GOOD]);
          SPRINT(variable_reference->log_good);
variable_reference->Save_Raw = get(var_list[SAVE_RAW]);
          SPRINT(variable_reference->Save_Raw);
variable_reference->debug = get(var_list[DEBUG]);
          SPRINT(variable_reference->debug);
// UPDATE_APP_VARIABLES custom section ends here

  return 0;
}

int ApplicationConfiguration::record_current_app_variables(struct app_configs *variable) {
  try {
    SPRINT("RECORD_APP_VARIABLES");
// RECORD_APP_VARIABLES custom section starts here
var_list[IMG_DISPLAY] = to_string_with_precision(variable->img_display);
          SPRINT(IMG_DISPLAY, variable->img_display);
var_list[ROTATE_IMG] = to_string_with_precision(variable->Rotate_img);
          SPRINT(ROTATE_IMG, variable->Rotate_img);
var_list[CHECK_FOR] = to_string_with_precision(variable->check_for);
          SPRINT(CHECK_FOR, variable->check_for);
var_list[FLAGGING_THRESH_VALUE] = to_string_with_precision(variable->flagging_thresh_value);
          SPRINT(FLAGGING_THRESH_VALUE, variable->flagging_thresh_value);
var_list[FLAGGING_AREA] = to_string_with_precision(variable->flagging_area);
          SPRINT(FLAGGING_AREA, variable->flagging_area);
var_list[WIDTH_THRESHOLD_VARIATION] = to_string_with_precision(variable->width_threshold_variation);
          SPRINT(WIDTH_THRESHOLD_VARIATION, variable->width_threshold_variation);
var_list[HUE_VALUE] = to_string_with_precision(variable->Hue_value);
          SPRINT(HUE_VALUE, variable->Hue_value);
var_list[SATURATION_VALUE] = to_string_with_precision(variable->Saturation_value);
          SPRINT(SATURATION_VALUE, variable->Saturation_value);
var_list[LUMINANCE_VALUE] = to_string_with_precision(variable->Luminance_value);
          SPRINT(LUMINANCE_VALUE, variable->Luminance_value);
var_list[SHIFT_VALUE] = to_string_with_precision(variable->shift_value);
          SPRINT(SHIFT_VALUE, variable->shift_value);
var_list[EXTRA_EJECTION] = to_string_with_precision(variable->extra_ejection);
          SPRINT(EXTRA_EJECTION, variable->extra_ejection);
var_list[FIRST_HOUR] = to_string_with_precision(variable->first_hour);
          SPRINT(FIRST_HOUR, variable->first_hour);
var_list[FIRST_MIN] = to_string_with_precision(variable->first_min);
          SPRINT(FIRST_MIN, variable->first_min);
var_list[SECOND_HOUR] = to_string_with_precision(variable->second_hour);
          SPRINT(SECOND_HOUR, variable->second_hour);
var_list[SECOND_MIN] = to_string_with_precision(variable->second_min);
          SPRINT(SECOND_MIN, variable->second_min);
var_list[THIRD_HOUR] = to_string_with_precision(variable->third_hour);
          SPRINT(THIRD_HOUR, variable->third_hour);
var_list[THIRD_MIN] = to_string_with_precision(variable->third_min);
          SPRINT(THIRD_MIN, variable->third_min);
var_list[ALGO] = to_string_with_precision(variable->algo);
          SPRINT(ALGO, variable->algo);
var_list[WIDTH_RESULT] = to_string_with_precision(variable->width_result);
          SPRINT(WIDTH_RESULT, variable->width_result);
var_list[ANGLE_RESULT] = to_string_with_precision(variable->angle_result);
          SPRINT(ANGLE_RESULT, variable->angle_result);
var_list[WANDER_RESULT] = to_string_with_precision(variable->wander_result);
          SPRINT(WANDER_RESULT, variable->wander_result);
var_list[JOB_CFG] = variable->job_cfg;
          SPRINT(JOB_CFG, variable->job_cfg);
var_list[CHANGE_NAME] = variable->change_name;
          SPRINT(CHANGE_NAME, variable->change_name);
var_list[CURRENT_JOB] = variable->current_job;
          SPRINT(CURRENT_JOB, variable->current_job);
var_list[OUTPUT1_ACTIVE_STATE] = to_string_with_precision(variable->output1_active_state);
          SPRINT(OUTPUT1_ACTIVE_STATE, variable->output1_active_state);
var_list[OUTPUT1_ACTIVE_TIME] = to_string_with_precision(variable->output1_active_time);
          SPRINT(OUTPUT1_ACTIVE_TIME, variable->output1_active_time);
var_list[OUTPUT2_ACTIVE_STATE] = to_string_with_precision(variable->output2_active_state);
          SPRINT(OUTPUT2_ACTIVE_STATE, variable->output2_active_state);
var_list[OUTPUT2_ACTIVE_TIME] = to_string_with_precision(variable->output2_active_time);
          SPRINT(OUTPUT2_ACTIVE_TIME, variable->output2_active_time);
var_list[THRESHOLD_TYPE] = to_string_with_precision(variable->threshold_type);
          SPRINT(THRESHOLD_TYPE, variable->threshold_type);
var_list[THRESHOLD_VALUE] = to_string_with_precision(variable->threshold_value);
          SPRINT(THRESHOLD_VALUE, variable->threshold_value);
var_list[NO_OF_PASS] = to_string_with_precision(variable->no_of_pass);
          SPRINT(NO_OF_PASS, variable->no_of_pass);
var_list[NO_OF_FAIL] = to_string_with_precision(variable->no_of_fail);
          SPRINT(NO_OF_FAIL, variable->no_of_fail);
var_list[CYCLE_SPEED] = to_string_with_precision(variable->cycle_speed);
          SPRINT(CYCLE_SPEED, variable->cycle_speed);
var_list[IMAGE_TO_DISPLAY] = to_string_with_precision(variable->image_to_display);
          SPRINT(IMAGE_TO_DISPLAY, variable->image_to_display);
var_list[WANDER_VAR] = to_string_with_precision(variable->wander_var);
          SPRINT(WANDER_VAR, variable->wander_var);
var_list[WANDER_REF] = to_string_with_precision(variable->wander_ref);
          SPRINT(WANDER_REF, variable->wander_ref);
var_list[MIN_DIFF_ANGLE] = to_string_with_precision(variable->min_diff_angle);
          SPRINT(MIN_DIFF_ANGLE, variable->min_diff_angle);
var_list[LEAST_DIFF_ANGLE] = to_string_with_precision(variable->least_diff_angle);
          SPRINT(LEAST_DIFF_ANGLE, variable->least_diff_angle);
var_list[WIDTH_VAR] = to_string_with_precision(variable->width_var);
          SPRINT(WIDTH_VAR, variable->width_var);
var_list[WIDTH_REF] = to_string_with_precision(variable->width_ref);
          SPRINT(WIDTH_REF, variable->width_ref);
var_list[WIDTH_CHECK] = to_string_with_precision(variable->width_check);
          SPRINT(WIDTH_CHECK, variable->width_check);
var_list[WANDER_CHECK] = to_string_with_precision(variable->wander_check);
          SPRINT(WANDER_CHECK, variable->wander_check);
var_list[ANGLE_CHECK] = to_string_with_precision(variable->angle_check);
          SPRINT(ANGLE_CHECK, variable->angle_check);
var_list[FLAG_CHECK] = to_string_with_precision(variable->flag_check);
          SPRINT(FLAG_CHECK, variable->flag_check);
var_list[PRINT_COUNTER] = to_string_with_precision(variable->print_counter);
          SPRINT(PRINT_COUNTER, variable->print_counter);
var_list[FAIL_OUT] = to_string_with_precision(variable->fail_out);
          SPRINT(FAIL_OUT, variable->fail_out);
var_list[LOG_IMG] = to_string_with_precision(variable->log_img);
          SPRINT(LOG_IMG, variable->log_img);
var_list[LOG_GOOD] = to_string_with_precision(variable->log_good);
          SPRINT(LOG_GOOD, variable->log_good);
var_list[SAVE_RAW] = to_string_with_precision(variable->Save_Raw);
          SPRINT(SAVE_RAW, variable->Save_Raw);
var_list[DEBUG] = to_string_with_precision(variable->debug);
          SPRINT(DEBUG, variable->debug);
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
