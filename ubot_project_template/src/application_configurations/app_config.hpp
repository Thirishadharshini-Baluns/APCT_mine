/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies

 */
/**************************************************************************************************/

#ifndef NUERA_APPLICATAION_CONFIGURATIONS_APP_CONFIG_HPP_
#define NUERA_APPLICATAION_CONFIGURATIONS_APP_CONFIG_HPP_

#include "xml_parser/xml_parser.hpp"
#include "app_constants.hpp"

#include <string>
#include <opencv2/opencv.hpp>

namespace nuera {

  /**
   * A class to read/write APP configurations from/to XML file and update the variables.
   */
  class ApplicationConfiguration {
  public:
    /**
     * @brief   Constructor
     *
     * @param   xml_file_path, a string which is the absolute path of the XML file to be parsed
     */
    ApplicationConfiguration(std::string xml_file_path);

    /**
     * @brief   Destructor
     *
     * Saves the parsed XML file
     */
    ~ApplicationConfiguration();

    /**
     * @brief   A normal member to load APP configs from XML file
     *
     * A normal member to parse the application configurations from the pre-defined XML file and
     * loads configurations which lies under the sections app_configs and quick_menu
     * into an array of variables(as string).
     *
     * @return  int, 0 on success or error code on failure
     */
    int read_app_configs();

    /**
     * @brief   A normal member to load ROI configs from XML file
     *
     * A normal member to parse the application configurations from the pre-defined XML file and
     * loads configurations available under the roi_selection section
     * into an array of variables(as cv::Rect).
     *
     * @return  int, 0 on success or error code on failure
     */
    int read_roi_selection(cv::Rect roi_list[], int count);

    /**
     * @brief   A normal member to write the APP configs into XML file
     *
     * A normal member to write the latest application configurations present under the sections
     * app_configs and quick_menu into the XML file.
     *
     * @return  int, 0 on success or error code on failure
     */
    int write_app_configs();

    /**
     * @brief   A normal member to write the ROI configs into XML file
     *
     * A normal member to write the latest application configurations present under roi_selection
     * section into the XML file.
     *
     * @param   roi_list, pointer to the variable containing list of cv::Rect
     * @param   count, an integer denoting the number of ROI set available
     * @return  int, 0 on success or error code on failure
     */
    int write_roi_selection(cv::Rect *roi_list, int count);

    /**
     * @brief   A normal member to process the APP commands
     *
     * A normal member to process the APP commands received, update the corresponding variables and
     * generates the necessary acknowledgments along with error(if any).
     *
     * @param   app_cmd, a pointer to command structure containing the received APP command
     * @param   parameter_value, a pointer to char containing the received parameter
     * @param   app_ack, a pointer to command structure containing the acknowledgment to be sent
     * @param   variable, a pointer to app_configs structure containing the APP variables
     * @return  int, 0 on success or error code on failure
     */
    int process_app_commands(struct command *app_cmd, char *parameter_value, struct command *app_ack,
                                                                      struct app_configs *variable);

    /**
     * @brief   A normal member to Update the APP variables
     *
     * A normal member to type-cast the values from string array into corresponding variables.
     *
     * @param   variable_reference, a pointer to app_configs structure containing the APP variables
     */
    int update_app_variables(struct app_configs *variable_reference);

    /**
     * @brief   A normal member to Update the APP variables
     *
     * A normal member to type-cast the values from string array into corresponding variables.
     *
     * @param   variable_reference, a pointer to app_configs structure containing the APP variables
     */
    int record_current_app_variables(struct app_configs *variable_reference);

    /**
     * @brief   A normal member to process the APP commands for ROI selection
     *
     * A normal member to process the APP commands received, update the ROI selection variables and
     * generates the necessary acknowledgments along with error(if any).
     *
     * @param   app_cmd, a pointer to command structure containing the received APP command
     * @param   parameter_value, a pointer to char containing the received parameter
     * @param   app_ack, a pointer to command structure containing the acknowledgment to be sent
     * @param   roi_list, pointer to the variable containing list of cv::Rect
     * @return  int, 0 on success or error code on failure
     */
    int process_roi_selection(struct command *app_cmd, char *parameter_value, struct command *app_ack,
                                                                              cv::Rect roi_list[]);

  private:
    bool        is_parse_success;
    int         err;
    int         tmp_int;
    float       tmp_float;
    std::string tmp_string;
    std::string file_path;
    std::string root_node;
    std::string var_list[TOTAL_APP_VARIABLES];

    XMLParser parser;

    // structure which type-casts the value to the desired data type
    struct Value {
      std::string _value;
      template<typename T>
      operator T() const { //implicitly convert into T
        std::stringstream ss(_value);
        T convertedValue;
        if ( ss >> convertedValue ) return convertedValue;
        else return 0;
      }
    };

    /**
     * @brief   A normal member to convert string data to required type
     *
     * @param   data, a string which should be converted
     * @return  Value a structure which implicitly converts data type
     */
    Value get(std::string data) {
      std::string tmp = data;
      return { tmp };
    }

    /**
     * @brief   A private member which parses the XML contents
     *
     * @return  int, 0 on success or error code on failure
     */
    int parse_app();

    /**
     * @brief   A private member which saves the XML contents into the predefined file
     */
    void save_app();
  };

  template <typename T>
  std::string to_string_with_precision(const T a_value);

}

#endif // NUERA_APPLICATAION_CONFIGURATIONS_APP_CONFIG_HPP_
