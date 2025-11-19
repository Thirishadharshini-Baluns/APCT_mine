/**************************************************************************************************/
/*
 * Soliton Technologies Pvt. Ltd. All rights reserved (c).
 * Project      : NUERA
 * Module       : app_configs
 * Author       : Viswakumaran Boopathi
 * Description  : variables necessary for storing application parameters
 */
/**************************************************************************************************/

#ifndef NUERA_APPLICATAION_CONFIGURATIONS_APP_VARIABLES_HPP_
#define NUERA_APPLICATAION_CONFIGURATIONS_APP_VARIABLES_HPP_

#include "application_configurations/app_constants.hpp"

#include <string>
#include <opencv2/opencv.hpp>


#ifdef ENABLE_APP_DEBUG
#define APRINT(a) std::cout << "[APP] " << a << std::endl;
#else
#define APRINT(a) while(false);
#endif

namespace nuera {

// structure used to store the id and data for Web-GUI update
struct data_pair {
  int id;
  std::string data;
};

/**
 * Structure which contains the variables necessary for Application execution.
 * Any variable needed for application or which should be made configurable from the Web-GUI can be
 * added as a member of this structure so that it can be accessed easily.
 */
typedef struct app_configs {
// APP_CONFIGS custom variable section starts here

// APP_CONFIGS custom variable section ends here


// QUICK_MENU custom variable section starts here

// QUICK_MENU custom variable section ends here


/******** DO NOT REMOVE OR EDIT BELOW CONTENTS ********/
/* ROI section */
  cv::Rect    roi[TOTAL_NO_OF_ROI]= {};

/* SERIAL Data */
  std::vector <std::string> serial_data;

/* TCP Data */
  std::vector <data_pair> tcp_data;

/* Flag to notify that APP Variable to be Saved */
  bool variable_should_be_saved = false;

}app_configs;

}
#endif // NUERA_APPLICATAION_CONFIGURATIONS_APP_VARIABLES_HPP_
