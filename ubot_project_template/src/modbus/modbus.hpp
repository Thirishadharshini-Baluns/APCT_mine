//
// Created by Fanzhe on 5/28/2017.
//

#ifndef NUERA_MODBUS_MODBUS_HPP_
#define NUERA_MODBUS_MODBUS_HPP_

#include <string.h>
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#include "modbus_exception.hpp"


#define MAX_MSG_LENGTH 260

// Function Code
enum{
  READ_COILS       = 0x01,
  READ_INPUT_BITS  = 0x02,
  READ_REGS        = 0x03,
  READ_INPUT_REGS  = 0x04,
  WRITE_COIL       = 0x05,
  WRITE_REG        = 0x06,
  WRITE_COILS      = 0x0F,
  WRITE_REGS       = 0x10,
};

// Exception Codes
enum {
  EX_ILLEGAL_FUNCTION = 0x01, // Function Code not Supported
  EX_ILLEGAL_ADDRESS  = 0x02, // Output Address not exists
  EX_ILLEGAL_VALUE    = 0x03, // Output Value not in Range
  EX_SERVER_FAILURE   = 0x04, // Slave Deive Fails to process request
  EX_ACKNOWLEDGE      = 0x05, // Service Need Long Time to Execute
  EX_SERVER_BUSY      = 0x06, // Server Was Unable to Accept MB Request PDU
  EX_GATEWAY_PROBLEMP = 0x0A, // Gateway Path not Available
  EX_GATEWYA_PROBLEMF = 0x0B, // Target Device Failed to Response
};


/**
 * Modbus Operator Class
 * Providing networking support and modbus operation support.
 */
class modbus {
public:
  /**
   * Main Constructor of Modbus Connector Object
   * @param host IP Address of Host
   * @param port Port for the TCP Connection
   * @return     A Modbus Connector Object
   */
  modbus(string host, uint16_t port);

  /**
   * Overloading Modbus Connector Constructor with Default Port Set at 502
   * @param host  IP Address of Host
   * @return      A Modbus Connector Object
   */
  modbus(string host);

  /**
   * Destructor of Modbus Connector Object
   */
  ~modbus();

  /**
   * Build up a Modbus/TCP Connection
   * @return   If A Connection Is Successfully Built
   */
  bool modbus_connect();

  /**
   * Close the Modbus/TCP Connection
   */
  void modbus_close();

  /**
   * Modbus Slave ID Setter
   * @param id  ID of the Modbus Server Slave
   */
  void modbus_set_slave_id(int id);

  /**
   * Read Coils
   * MODBUS FUNCTION 0x01
   * @param address     Reference Address
   * @param amount      Amount of Coils to Read
   * @param buffer      Buffer to Store Data Read from Coils
   */
  void modbus_read_coils(int address, int amount, bool* buffer);

  /**
   * Read Input Bits(Discrete Data)
   * MODBUS FUNCITON 0x02
   * @param address   Reference Address
   * @param amount    Amount of Bits to Read
   * @param buffer    Buffer to store Data Read from Input Bits
   */
  void modbus_read_input_bits(int address, int amount, bool* buffer);

  /**
   * Read Holding Registers
   * MODBUS FUNCTION 0x03
   * @param address    Reference Address
   * @param amount     Amount of Registers to Read
   * @param buffer     Buffer to Store Data Read from Registers
   */
  void modbus_read_holding_registers(int address, int amount, uint16_t *buffer);

  /**
   * Read Input Registers
   * MODBUS FUNCTION 0x04
   * @param address     Reference Address
   * @param amount      Amount of Registers to Read
   * @param buffer      Buffer to Store Data Read from Registers
   */
  void modbus_read_input_registers(int address, int amount, uint16_t *buffer);


  /**
   * Write Single Coils
   * MODBUS FUNCTION 0x05
   * @param address    Reference Address
   * @param to_write   Value to be Written to Coil
   */
  void modbus_write_coil(int address, bool to_write);

  /**
   * Write Single Register
   * MODBUS FUCTION 0x06
   * @param address   Reference Address
   * @param value     Value to Be Written to Register
   */
  void modbus_write_register(int address, uint16_t value);

  /**
   * Write Multiple Coils
   * MODBUS FUNCTION 0x0F
   * @param address  Reference Address
   * @param amount   Amount of Coils to Write
   * @param value    Values to Be Written to Coils
   */
  void modbus_write_coils(int address, int amount, bool* value );

  /**
   * Write Multiple Registers
   * MODBUS FUNCION 0x10
   * @param address Reference Address
   * @param amount  Amount of Value to Write
   * @param value   Values to Be Written to the Registers
   */
  void modbus_write_registers(int address, int amount, uint16_t *value);


private:
  bool _connected;
  bool _socket_opened;
  uint16_t PORT;
  int _socket;
  int _msg_id;
  int _slaveid ;
  string HOST;
  struct sockaddr_in _server;

  /**
   * Modbus Request Builder
   * @param to_send   Message Buffer to Be Sent
   * @param address   Reference Address
   * @param func      Modbus Functional Code
   */
  void modbus_build_request(uint8_t *to_send,int address, int func);

  /**
   * Read Request Builder and Sender
   * @param address   Reference Address
   * @param amount    Amount of Data to Read
   * @param func      Modbus Functional Code
   */
  void modbus_read(int address, int amount, int func);

  /**
   * Write Request Builder and Sender
   * @param address   Reference Address
   * @param amount    Amount of data to be Written
   * @param func      Modbus Functional Code
   * @param value     Data to Be Written
   */
  void modbus_write(int address, int amount, int func, uint16_t *value);

  /**
   * Data Sender
   * @param to_send Request to Be Sent to Server
   * @param length  Length of the Request
   * @return        Size of the request
   */
  ssize_t modbus_send(uint8_t *to_send, int length);

  /**
   * Data Receiver
   * @param buffer Buffer to Store the Data Retrieved
   * @return       Size of Incoming Data
   */
  ssize_t modbus_receive(uint8_t *buffer);

  /**
   * Error Code Handler
   * @param msg   Message Received from the Server
   * @param func  Modbus Functional Code
   */
  void modbus_error_handle(uint8_t *msg, int func);
};


#endif // NUERA_MODBUS_MODBUS_HPP_
