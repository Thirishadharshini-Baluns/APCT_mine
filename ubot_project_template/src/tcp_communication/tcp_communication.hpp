/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : tcp_communication
 * @Author      : Viswakumaran Boopathi
 * @Class       : TCPCommunication
 * @Description : This class provides means for creating a TCP server,
 *                accepting connection from Clients & monitoring the connection
 *                status and sending & receiving data
 */
/**************************************************************************************************/

#ifndef NUERA_TCP_COMMUNICATION_TCP_COMMUNICATION_HPP_
#define NUERA_TCP_COMMUNICATION_TCP_COMMUNICATION_HPP_

#include "tcp_server.hpp"
#include "tcp_stream.hpp"

#include <vector>

namespace nuera {

  class TCPCommunication {
    int           port_no;
    int           buffer_size;
    int           timeout_value;
    bool          keepalive_status;
    bool          comm_status_busy;
    std::vector<int>   socket_err;

  public:
    /**
     * @brief   Constructor
     *
     * @param   _port, an int which specifies the port number
     * @param   _buf_size, an int which specifies the buffer size needs to be allocated
     * @param   _timeout_in_us, an int which specifies the time out value in micro seconds
     * @param   _keep_alive, a boolean which specifies whether to enable keep alive packets
     *
     */
    TCPCommunication(const int _port, int _buf_size, int _timeout_in_us, bool _keep_alive);

    /**
     * @brief   Destructor
     */
    ~TCPCommunication();

    /**
     * @brief   A normal member which starts the server by opening a socket and waits for connection
     *
     * @return  boolean, True on success or False on failure
     */
    bool start_server();

    /**
     * @brief   A normal member to check the client connection status(if any client is already connected)
     *
     * @return  int, 0 if a new client is connected, -1 if no client is connected or existing
     *          client connection is stable and error no if the client is disconnected
     */
    int check_comm_status();

    /**
     * @brief   A normal member to check the connection status
     *
     * @return  boolean, True if the client is connected and the connection is stable or
     *          False if the client is not in connected
     *
     */
    bool is_client_connected();

    /**
     * @brief   A normal member to send data to the client which has ESTABLISHED connection status
     *
     * @param   buf, a pointer to data buffer
     * @param   buf_len, an integer which specifies the length(size) of the data
     * @return  int, N byte count on success or 0 if buffer overflows or -1 if no client connected
     */
    int send_data(char* buf, int buf_len);

    /**
     * @brief   A normal member to receive data from the client which has ESTABLISHED connection status
     *
     * @param   buf, a pointer to the data buffer to be filled
     * @param   buf_len, an int which specifies the length(size) of data to be read
     * @return  int, N byte count on success or 0 if no data available or -1 if no client connected
     */
    int recv_data(char* buf, int buf_len);

    /**
     * @brief   A normal member to close all the servers and relieves the memory
     */
    void close_server();

    /**
     * @brief   Closes the stream socket
     */
    void close_stream();

  private:
    /** Creating an instance of server & streaming sockets **/
    TCPServer *server = NULL;
    TCPStream *stream = NULL;
  };
}

#endif // NUERA_TCP_COMMUNICATION_TCP_COMMUNICATION_HPP_
