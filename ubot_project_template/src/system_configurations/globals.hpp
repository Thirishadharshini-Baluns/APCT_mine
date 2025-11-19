/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : sys_config
 * @Author      : Chrysolin Sudhan
 * @Description : Contains the Global declarations
 */
/**************************************************************************************************/

#ifndef NUERA_SYSTEM_CONFIGURATIONS_GLOBALS_HPP_
#define NUERA_SYSTEM_CONFIGURATIONS_GLOBALS_HPP_

#include "utilities/file_logger.hpp"

#include <atomic>

#include "constants.hpp"

// debug print call with flexible number of arguments
#ifdef ENABLE_SYS_DEBUG
#define GET_MACRO(_1,_2,_3,_4,_5,NAME,...) NAME
#define SPRINT(...) GET_MACRO(__VA_ARGS__,SPRINT5, SPRINT4, SPRINT3, SPRINT2, SPRINT1)(__VA_ARGS__)
#define SPRINT1(a) std::cout << "[SYS] " << a << std::endl;
#define SPRINT2(a,b) std::cout << "[SYS] " << a <<", "<< b << std::endl;
#define SPRINT3(a,b,c) std::cout << "[SYS] " << a <<", "<< b <<", "<< c << std::endl;
#define SPRINT4(a,b,c,d) std::cout << "[SYS] " << a <<", "<< b <<", "<< c <<", "<< d << std::endl;
#define SPRINT5(a,b,c,d,e) std::cout << "[SYS] " << a <<", "<< b <<", "<< c <<", "<< d <<", "<< e << std::endl;
#else
#define SPRINT(...) while(false);
#endif

namespace nuera {

  // predefined structure which forms the command and acknowledgment packet
  typedef struct command
  {
    int     command_id;
    int     sub_command;
    int     error_code;
    int     param_size;
  }__attribute__((__packed__)) command;

}

// file logger instance
extern nuera::FileLogger status_log;

#endif // NUERA_SYSTEM_CONFIGURATIONS_GLOBALS_HPP_
