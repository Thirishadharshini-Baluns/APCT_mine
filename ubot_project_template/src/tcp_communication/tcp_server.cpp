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

#include "tcp_server.hpp"

#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>


TCPServer::TCPServer(int _port, int _buf_size, int _timeout_in_us, bool _keepalive) {
  port                = _port;
  buf_size            = _buf_size;
  timeout             = _timeout_in_us;
  keepalive_enabled   = _keepalive;
  c_sd                = -1;
  s_sd                = socket(AF_INET, SOCK_STREAM, 0);
  is_listening        = false;

  server_addr.sin_family      = AF_INET;
  server_addr.sin_port        = htons(port);
  server_addr.sin_addr.s_addr = inet_addr("0.0.0.0");
  memset(server_addr.sin_zero, '\0', sizeof server_addr.sin_zero);
}

TCPServer::~TCPServer() {
  close_connection();
}

int TCPServer::start() {
  int err = 0;

  time_out.tv_sec = 0;
  time_out.tv_usec = timeout;

  int option = 1;	// 1 -> on/enable, 0 -> off/disable
  //---- Configuring socket options ----//
  err += setsockopt (s_sd, SOL_SOCKET, SO_REUSEADDR, (char*)&option, sizeof(int));
  err += setsockopt (s_sd, SOL_SOCKET, SO_SNDTIMEO, (char*)&time_out, sizeof(time_out));
  time_out.tv_sec = 0;
  time_out.tv_usec = 15000;
  err += setsockopt (s_sd, SOL_SOCKET, SO_RCVTIMEO, (char*)&time_out, sizeof(time_out));
  err += setsockopt (s_sd, SOL_SOCKET, SO_SNDBUF, (char*)&buf_size, sizeof(int));
  err += setsockopt (s_sd, SOL_SOCKET, SO_RCVBUF, (char*)&buf_size, sizeof(int));
//  err += setsockopt (s_sd, IPPROTO_TCP, TCP_NODELAY, (char*)&option, sizeof(int));
//  err += setsockopt (s_sd, IPPROTO_TCP, TCP_QUICKACK, (char*)&option, sizeof(int));

  if(keepalive_enabled) {
    err += setsockopt (s_sd, SOL_SOCKET, SO_KEEPALIVE, &option, sizeof(int));
  }
  if (err != 0) {
    perror("server setsockopt() failed");
    return err;
  }

  //---- Bind the address struct to the socket ----//
  err = bind(s_sd, (struct sockaddr *) &server_addr, sizeof(server_addr));
  if (err != 0) {
    perror("server bind() failed");
    return err;
  }

  err = listen(s_sd, 0);
  if (err != 0) {
    perror("server listen() failed");
    return err;
  }

  is_listening = true;

  return err;
}

TCPStream* TCPServer::accept() {
  if (is_listening == false) {
    return NULL;
  }

  struct sockaddr_in address;
  socklen_t len = sizeof(address);
  memset(&address, 0, sizeof(address));

  //---- Accept the connection from Clients ----//
  c_sd = ::accept(s_sd, (struct sockaddr*)&address, &len);
  if(c_sd < 0) {
    return NULL;
  }

  //---- Return the TCPStream handle ----//
  return new TCPStream(c_sd, &address);
}

void TCPServer::close_connection() {
  if(s_sd > 0) {
    shutdown(s_sd, SHUT_RDWR);
    close(s_sd);
  }
}
