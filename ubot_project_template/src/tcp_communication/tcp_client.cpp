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

#include "tcp_client.hpp"

#include <unistd.h>
#include <string.h>
#include <netdb.h>


TCPClient::TCPClient() {
  sd = -1;
}

TCPClient::~TCPClient() {
  close_connection();
}

TCPStream* TCPClient::connect(int port, const char* server, int buf_size, int timeout_in_us) {
  timeout.tv_sec = 0;
  timeout.tv_usec = timeout_in_us;

  memset (&address, 0, sizeof(address));
  address.sin_family = AF_INET;
  address.sin_port = htons(port);

  if(resolveHostName(server, &(address.sin_addr)) != 0) {
    inet_pton(PF_INET, server, &(address.sin_addr));
  }
  sd = socket(AF_INET, SOCK_STREAM, 0);

  if(setsockopt(sd, SOL_SOCKET, SO_REUSEADDR, (char*)&set_option, sizeof(set_option)) < 0)
    printf("setsockopt SO_REUSEADDR failed\n");
  if(setsockopt (sd, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout)) < 0)
    printf("setsockopt SO_RCVTIMEO failed\n");
  if(setsockopt (sd, SOL_SOCKET, SO_SNDBUF, (char *)&buf_size, (int)sizeof(buf_size)) < 0)
    printf("setsockopt SO_SNDBUF failed\n");
  if(setsockopt (sd, SOL_SOCKET, SO_RCVBUF, (char *)&buf_size, (int)sizeof(buf_size)) < 0)
    printf("setsockopt SO_RCVBUF failed\n");

  if(::connect(sd, (struct sockaddr*)&address, sizeof(address)) != 0) {
    return NULL;
  }
  return new TCPStream(sd, &address);
}

int TCPClient::resolveHostName(const char* host, struct in_addr* addr) {
  struct addrinfo *res;

  int result = getaddrinfo (host, NULL, NULL, &res);
  if(result == 0) {
    memcpy(addr, &((struct sockaddr_in *) res->ai_addr)->sin_addr, sizeof(struct in_addr));
    freeaddrinfo(res);
  }
  return result;
}

void TCPClient::close_connection() {
  if(sd > 0) {
    shutdown(sd, SHUT_RDWR);
    close(sd);
  }
}
