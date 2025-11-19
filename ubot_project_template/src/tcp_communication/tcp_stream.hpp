/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : tcp_communication
 * @Author      : Viswakumaran Boopathi
 * @Class       : TCPClient
 * @Description : This class provides means to perform TCP read/write operations
 */
/**************************************************************************************************/

#ifndef NUERA_TCP_COMMUNICATION_TCP_STREAM_HPP_
#define NUERA_TCP_COMMUNICATION_TCP_STREAM_HPP_

#include <string>


/**
 * @brief A class to manage the read/write operations of a TCP Server or Client
 */
class TCPStream {
  int           sd;
  std::string   peer_ip;
  int           peer_port;

public:
  friend class TCPServer;
  friend class TCPClient;

  /**
   * @brief   Destructor
   */
  ~TCPStream();

  /**
   * @brief   A normal member to send the data through TCP
   *
   * @param   buffer, a pointer to the character buffer containing the data to be sent
   * @param   size, an int specifying the size of the data to be sent
   * @return  int, 0 on Success or Error no on Failure
   */
  int send_dt(char* buffer, int size);

  /**
   * @brief   A normal member to receive the data through TCP
   *
   * @param   buffer, a pointer to the character buffer to which the data to be read
   * @param   size, an int specifying the size of the data to be read
   * @return  int, 0 on Success or Error no on Failure
   */
  int receive_dt(char* buffer, int size);

  /**
   * @brief   Constructor
   *
   * @param   tmp_sd, an int which is the ID of the socket opened either by TCPServer or TCPClient
   * @param   address, a sockaddr_in structure which specifies the Internet socket address
   * Note: An instance of this class should be created by TCPServer or TCPClient
   */
  TCPStream(int tmp_sd, struct sockaddr_in* address);

private:
  /**
   * @brief   Default Constructor of the class
   */
  TCPStream();

  /**
   * @brief   A private member to close the socket connection
   */
  void close_connection();
};

#endif // NUERA_TCP_COMMUNICATION_TCP_STREAM_HPP_
