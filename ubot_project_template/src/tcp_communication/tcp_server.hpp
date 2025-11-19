/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : tcp_communication
 * @Author      : Viswakumaran Boopathi
 * @Class       : TCPClient
 * @Description : This class provides means for creating and managing TCP Server
 */
/**************************************************************************************************/

#ifndef NUERA_TCP_COMMUNICATION_TCP_SERVER_HPP_
#define NUERA_TCP_COMMUNICATION_TCP_SERVER_HPP_

#include "tcp_stream.hpp"

#include <netinet/in.h>


/**
 * @brief A class to create and manage a TCP Server
 */
class TCPServer {
  int       s_sd;
  int       c_sd;
  int       port;
  int       buf_size;
  int       timeout;
  bool      keepalive_enabled;
  struct    sockaddr_in     server_addr;
  struct    timeval         time_out;
  bool      is_listening;

public:
  /**
   * @brief   A constructor
   *
   * @param   _port, an integer which specifies the port to which should be used for connection
   * @param   _buf_size, an integer which specifies the size of the buffer to be allocated
   * @param   _time_out_in_ms, an integer which specifies the read/write timeout in micro seconds
   * @param   _keepalive, a boolean flag which determines whether to enable keepalive packets
   */
  TCPServer(int _port, int _buf_size, int _timeout_in_us, bool _keepalive);

  /*
   * @brief   Destructor
   */
  ~TCPServer();

  /**
   * @brief   A normal member which starts the Server
   *
   * @return  int, 0 on Success or Error number on Failure
   */
  int start();

  /**
   * @brief   A normal member which scans for potential Clients and accepts the connection
   *
   * @return  TCPStream, a pointer to TCPStream class which in turn used for read/write operations
   *          (should be cleared while closing the connection)
   */
  TCPStream* accept();

private:
  /**
   * @brief   A private member to close the socket connection and shut down the Server
   */
  void close_connection();
};

#endif // NUERA_TCP_COMMUNICATION_TCP_SERVER_HPP_
