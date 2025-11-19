/**************************************************************************************************/
/*
 * @Company     : Soliton Technologies Pvt. Ltd.
 * @Project     : NUERA
 * @Module      : utilities
 * @Author      : Viswakumaran Boopathi
 * @Description : Contains utility functions for performing support actions
 */
/**************************************************************************************************/

#include "utilities.hpp"

#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <net/if.h>
#include <string.h>
#include <memory>

using namespace std;


int get_mac_id(unsigned char* mac_id_sixbytes)
{
	  struct ifreq ifr;
	  int s;
	  if ((s = socket(AF_INET, SOCK_STREAM,0)) < 0)
	  {
	    perror("socket");
	    return -1;
	  }

	  strcpy(ifr.ifr_name, "eth0");
	  if (ioctl(s, SIOCGIFHWADDR, &ifr) < 0)
	  {
	    perror("ioctl");
	    return -1;
	  }

	  //unsigned char *mac_id_sixbytes = (unsigned char *)ifr.ifr_hwaddr.sa_data;
	  memcpy(mac_id_sixbytes, ifr.ifr_hwaddr.sa_data, 6);
	  printf("%02X:%02X:%02X:%02X:%02X:%02X\n", mac_id_sixbytes[0], mac_id_sixbytes[1], mac_id_sixbytes[2],
			  mac_id_sixbytes[3], mac_id_sixbytes[4], mac_id_sixbytes[5]);
	  close(s);

	  return 0;
}

char *mac_id(const char *iface)
{
  #define MAC_STRING_LENGTH 13
  char *ret = (char*)malloc(MAC_STRING_LENGTH);
  struct ifreq s;
  int fd = socket(PF_INET, SOCK_DGRAM, IPPROTO_IP);

  strcpy(s.ifr_name, iface);
  if (fd >= 0 && ret && 0 == ioctl(fd, SIOCGIFHWADDR, &s))
  {
    int i;
    for (i = 0; i < 6; ++i)
      snprintf(ret+i*2,MAC_STRING_LENGTH-i*2,"%02x",(unsigned char) s.ifr_addr.sa_data[i]);
  }
  else
  {
    perror("malloc/socket/ioctl failed");
    exit(1);
  }
  return(ret);
}

char* get_time_stamp()
{
    // current date/time based on current system
   time_t now = time(0);

   // convert now to string form
   char* dt = ctime(&now);
   return dt;
}

string get_terminal_response(const char* cmd)
{
  array<char, 128> buffer;
  string result;
  shared_ptr<FILE> pipe(popen(cmd, "r"), pclose);
  if (!pipe) throw std::runtime_error("popen() failed!");
  while (!feof(pipe.get()))
  {
    if (fgets(buffer.data(), 128, pipe.get()) != nullptr)
      result += buffer.data();
  }
  return result;
}
