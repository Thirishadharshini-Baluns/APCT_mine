/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : tcp_communication
 * @Author      : Viswakumaran Boopathi
 * @Class       : TCPClient
 * @Description : This class provides means for creating and managing TCP Client
 */
/**************************************************************************************************/

#ifndef NUERA_TCP_COMMUNICATION_TCP_CLIENT_HPP_
#define NUERA_TCP_COMMUNICATION_TCP_CLIENT_HPP_

#include "tcp_stream.hpp"

#include <sys/time.h>
#include <arpa/inet.h>

/**
 * @brief A class to create and manage TCP client
 */
class TCPClient {
  int       sd;
  int 			optval = 1;
  int 			set_option = 1;
  struct 		timeval timeout;
  struct 		sockaddr_in address;

public:
  /**
   * @brief Constructor
   */
  TCPClient();

  /**
   * @brief Destructor
   */
  ~TCPClient();

  /**
   * @brief   A normal member to creates a TCP Client and connects to the defined Server
   *
   * @param   port, an int which specifies the port number to which connection should be made
   * @param   server, a const character array which specifies the IP address of the Server
   *          to which connection should be made
   * @param   buf_size, an integer which specifies the size of the buffer to be allocated for send
   *          and receive operations
   * @param   timeout_in_us, an integer which specifies the timeout(in micro seconds) for send
   *          and receive operations
   * @return  TCPStream, a pointer to TCPStream class handle which in turn will be used for
   *          calling read/write operations (should be cleared while closing the connection)
   */
  TCPStream* connect(int port, const char* server, int buf_size, int timeout_in_us);

private:
  /**
   * @brief   A private member to close the socket connection and shuts down the Client
   */
  void close_connection();

  /**
   * @brief   A private member to retrieve the Host Address information
   *
   * @param   host, a pointer to the character array containing the hostname
   * @param   addr, a pointer to in_addr structure
   * @return  int, 0 on Success or Error no on Failure
   */
  int resolveHostName(const char* host, struct in_addr* addr);
};

#endif // NUERA_TCP_COMMUNICATION_TCP_CLIENT_HPP_
