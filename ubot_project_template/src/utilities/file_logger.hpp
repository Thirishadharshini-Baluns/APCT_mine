/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : utilities
 * @Author      : Viswakumaran Boopathi
 * @Class       : FileLogger
 * @Description : Class provides means for logging Errors, Warning & Info
 */
/**************************************************************************************************/

#ifndef NUERA_UTILITIES_FILE_LOGGER_HPP_
#define NUERA_UTILITIES_FILE_LOGGER_HPP_

#include "utilities.hpp"

#include <net/if.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <fstream>
#include <iostream>
#include <string.h>


namespace nuera {

  class FileLogger
	{
    public:
      enum class e_logType { ERROR, WARNING, INFO };


      FileLogger ()
            :   numWarnings (0U),
                numErrors (0U)
      {
        const char *fname = "/home/root/results/status.log";
        myFile.open (fname, std::ofstream::out | std::ofstream::app);

        if (myFile.is_open())
        {
          myFile << std::endl;
          myFile << "[NUERA-soliton] MAC-ID: " <<  mac_id("eth0") << std::endl;
        }
      }

      ~FileLogger ()
      {
        if (myFile.is_open())
        {
          // log number of errors and warnings
          myFile << "WARNINGS: " << numWarnings << std::endl;
          myFile << "ERRORS: " << numErrors << std::endl;

          myFile.close();
        }
      }

      friend FileLogger &operator << (FileLogger &logger, const e_logType log_type)
      {
        switch (log_type)
        {
          case FileLogger::e_logType::ERROR:
            logger.myFile << "[ERR] ";
            std::cout << "[ERR] ";
            ++logger.numErrors;
            break;

          case FileLogger::e_logType::WARNING:
            logger.myFile << "[WRN] ";
            std::cout << "[WRN] ";
            ++logger.numWarnings;
            break;

          default:
            logger.myFile << "[LOG] ";
            std::cout << "[LOG] ";
            break;
        }
        return logger;
      }

      friend FileLogger &operator << (FileLogger &logger, const char *text)
      {
        logger.myFile << text << std::endl;
        std::cout << text << std::endl;
        return logger;
      }

      FileLogger (const FileLogger &) = delete;
      FileLogger &operator= (const FileLogger &) = delete;

      char *mac_id(const char *iface)
      {
        #define MAC_STRING_LENGTH 13
        char *ret = (char*)malloc(MAC_STRING_LENGTH);
        struct ifreq s;
        int fd = socket(PF_INET, SOCK_DGRAM, IPPROTO_IP);

        strcpy(s.ifr_name, iface);
        if (fd >= 0 && ret && 0 == ioctl(fd, SIOCGIFHWADDR, &s))
        {
          int i;
          for (i = 0; i < 6; ++i)
            snprintf(ret+i*2,MAC_STRING_LENGTH-i*2,"%02x",(unsigned char) s.ifr_addr.sa_data[i]);
        }
        else
        {
          perror("malloc/socket/ioctl failed");
          exit(1);
        }
        return(ret);
      }

      private:
        std::ofstream           myFile;

        unsigned int            numWarnings;
        unsigned int            numErrors;
    };
}

#endif // NUERA_UTILITIES_FILE_LOGGER_HPP_
