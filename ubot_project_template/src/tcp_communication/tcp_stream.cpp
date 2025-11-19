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

#include "tcp_stream.hpp"

#include <unistd.h>
#include <arpa/inet.h>


TCPStream::TCPStream(int tmp_sd, struct sockaddr_in* address) {
  sd = tmp_sd;
  char ip[50];
  inet_ntop(PF_INET, (struct in_addr*)&(address->sin_addr.s_addr), ip, sizeof(ip)-1);
  peer_ip = ip;
  peer_port = ntohs(address->sin_port);
}

TCPStream::TCPStream() {
  sd = -1;
  peer_ip = "";
  peer_port = -1;
}

TCPStream::~TCPStream() {
  close_connection();
}

int TCPStream::send_dt(char* buffer, int size) {
  int bytes;

  bytes = send(sd, buffer, size, MSG_NOSIGNAL);//MSG_DONTWAIT Actual -MSG_NOSIGNAL

  return bytes;
}

int TCPStream::receive_dt(char* buffer, int size) {
  int bytes;

  bytes = recv(sd, buffer, size, MSG_DONTWAIT); //MSG_PEEK | MSG_DONTWAIT , MSG_WAITALL , MSG_DONTWAIT

  return bytes;
}

void TCPStream::close_connection() {
  if(sd > 0) {
    shutdown(sd, SHUT_RDWR);
    close(sd);
  }
}
