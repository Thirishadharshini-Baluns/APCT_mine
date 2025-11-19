/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : tcp_communication
 * @Author      : Viswakumaran Boopathi
 * @Class       : TCPCommunication
 * @Description : This class provides means for starting a TCP Server,
 *                accepting connection from Clients & monitoring the connection
 *                status and sending & receiving data
 */
/**************************************************************************************************/

#include "tcp_communication.hpp"

#include <unistd.h>
#include <iostream>

using namespace nuera;


TCPCommunication::TCPCommunication(const int _port, int _buf_size, int _timeout_in_us,
                                                                                bool _keep_alive) {
  port_no             = _port;
  buffer_size         = _buf_size;
  timeout_value       = _timeout_in_us;
  keepalive_status    = _keep_alive;
  comm_status_busy    = false;
  socket_err.clear();
}

TCPCommunication::~TCPCommunication() {
  close_server();
  close_stream();
}

bool TCPCommunication::start_server() {
  server = new TCPServer(port_no, buffer_size, timeout_value, keepalive_status );

  if(server->start() == 0) {
    std::cout << "Server Started Listening @ " << port_no << std::endl;
    socket_err.clear();
    return true;
  }
  return false;
}

int TCPCommunication::check_comm_status() {
  int err = 0;

  if(socket_err.size() > 0) {
    err = socket_err.back();
    std::cout << "Status,"<< err << " @" << port_no << std::endl;
    close_stream();
    usleep(500);
    start_server();
    socket_err.clear();
  }

  if((stream == NULL)&&(server != NULL)) {
    socket_err.clear();
    stream = server->accept();
    if(stream != NULL) {
      std::cout << "Connection Accepted @" << port_no << std::endl;
      close_server();
      err = 0;
    }
    else
      err = -1;
  }

  return err;
}

bool TCPCommunication::is_client_connected() {
	if(check_comm_status() == 0)
	  return true;

	return false;
}

int TCPCommunication::send_data(char* buf, int buf_len) {
 int err = -1;
 unsigned int retries = 10;
 if(stream != NULL) {
	 comm_status_busy = true;

	 err = stream->send_dt(buf, buf_len);
	 if(err <= 0) {
		 if(errno > 0 && errno != EAGAIN)
			 socket_err.push_back(errno);
	 }

	 comm_status_busy = false;
 }
 return err;
}

int TCPCommunication::recv_data(char* buf, int buf_len) {
  int err = -1;
 unsigned int retries = 10, to_rcv = buf_len;
  if(stream != NULL) {
    comm_status_busy = true;

while(to_rcv){
		  err = stream->receive_dt(buf, to_rcv);
		  while (err < 0 && retries)
		  {
//			  cout << "recv_err: " << errno << "\n";
			  if(errno == EAGAIN){
				  retries--;
				  usleep(10000);
			  }else{
				  socket_err.push_back(errno);
				  break;
			  }
			  err = stream->receive_dt(buf, to_rcv);
		  }
		  if(err > 0){
			  buf += err;
			  to_rcv -= err;
		  }
		  if(retries <= 0 || err <=0){//err == 0, Client disconnected. but Server needs to disconnect it
			  socket_err.push_back(errno);
			  err = -1;
			  break;
		  }else{
			  err = buf_len - to_rcv;
		  }
	  }

    comm_status_busy = false;
  }
  return err;
}

void TCPCommunication::close_server() {
  if(server != NULL) {
    std::cout << "Closing Server socket @ " << port_no << std::endl;
    delete server;
    server = NULL;
  }
}

void TCPCommunication::close_stream() {
	if(stream != NULL) {
		while(comm_status_busy)
			usleep(500);

		std::cout << "closing stream socket @ " << port_no << std::endl;
		delete stream;
		stream = NULL;
	}
}
