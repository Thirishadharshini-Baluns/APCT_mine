/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : serial
 * @Author      : Viswakumaran Boopathi
 * @Class       : SerialCommunication
 * @Description : A class to provide serial read/write functionalities
 */
/**************************************************************************************************/

#ifndef NUERA_SERIAL_COMMUNICATION_SERIAL_HPP_
#define NUERA_SERIAL_COMMUNICATION_SERIAL_HPP_

#include "constants.hpp"
#include "system_configurations/sys_config.hpp"
#include "system_configurations/sys_errors.hpp"


class SerialCommunication {
  int     fd;
  int     baud_rate;
  int     parity;
  int     bits;
  int     stop_bits;
  int     flow_control;
  int     should_block;
  bool    is_port_open;
  char    *port_name;

public:
  /**
   * @brief   Enum containing the supported Baud rates
   */
  enum baud_rates {
    BR300,
    BR600,
    BR1200,
    BR2400,
    BR4800,
    BR9600,
    BR19200,
    BR38400,
    BR57600,
    BR115200,
    BR230400,
    BR460800,
    BR500000,
    BR576000,
    BR921600,
    BR1000000,
  };

  /**
   * @brief   Enum containing parity options
   */
  enum parity_options {
    NO_PARITY,
    ODD,
    EVEN,
  };

  /**
   * @brief   Enum containing flow control options
   */
  enum flow_control_options {
    NONE,
    RTSCTS,
    XONXOFF,
  };

  /**
   * @brief   Enum containing the possible number of character bits
   */
  enum char_bits {
    five,
    six,
    seven,
    eight,
  };

  /**
   * @brief   Enum containing number of stop bit options
   */
  enum stopbits {
    one,
    two,
  };

  /**
   * @brief   A Class to perform Serial communication and manage its configurations
   */
  SerialCommunication();

  /**
   * @brief   Destructor
   */
  ~SerialCommunication();

  /**
   * @brief   A normal member to open the serial port
   */
  int open_port();

  /**
   * @brief   A normal member to set the attributes of the serial communication
   *
   * @param   baud_rate, an int which determines the baud rate
   * @param   parity, an int which determines the parity
   * @param   bits, an int which determines the number of character bits
   * @param   stopbit, an int which determines the number of stop bits
   * @param   flowcontrol, an int which determines theflow control
   */
  int set_attributes(int baud_rate, int parity, int bits, int stopbit, int flowcontrol);

  /**
   * @brief   A normal member to write(send) the data to the serial port
   *
   * @param   tx_buf, a pointer to the character buffer containing the data to be send
   * @param   int, an int which specifies the size of the data
   */
  int write_data (char* tx_buf, int size);

  /**
   * @brief   A normal member to read(receive) the data from the serial port
   *
   * @param   rx_buf, a pointer to the character buffer to which data to be filled
   * @param   int, an int which specifies the size of the data
   */
  int read_data (char* rx_buf, int size);

  /**
   * @brief   A normal member to close the serial port
   */
  int close_port();
};

#endif // NUERA_SERIAL_COMMUNICATION_SERIAL_HPP_
