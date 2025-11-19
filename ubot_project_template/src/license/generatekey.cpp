// get_mac.c
#include <stdio.h>    //printf
#include <string.h>   //strncpy
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>   //ifreq
#include <unistd.h>   //close
#include <stdlib.h>
#include <iostream>
#include <fstream>
using namespace std;


int main(int argc, char **argv )
{
    int fd;
    struct ifreq ifr;
    char *iface = argv[1];//"e";

    unsigned char *mac = NULL;

    memset(&ifr, 0, sizeof(ifr));

    fd = socket(AF_INET, SOCK_DGRAM, 0);

    ifr.ifr_addr.sa_family = AF_INET;
    strncpy(ifr.ifr_name , iface , IFNAMSIZ-1);

    if (0 == ioctl(fd, SIOCGIFHWADDR, &ifr)) {
        mac = (unsigned char *)ifr.ifr_hwaddr.sa_data;

        //display mac address
        // printf("Mac : %.2X:%.2X:%.2X:%.2X:%.2X:%.2X\n" , mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
      int value[6];
       value[0]  = int(mac[4]) + 3 ;
       value[1]  = int(mac[1]) + 7 ;
       value[2]  = int(mac[3]) + 11;
       value[3]  = int(mac[5]) + 3 ;
       value[4]  = int(mac[0]) + 7 ;
       value[5]  = int(mac[1]) + 11;

     ofstream myfile (".data.lic");
  if (myfile.is_open())
  {
    myfile <<argv[1]<<":";
    for(int count = 0; count < 6; count ++){
        myfile <<value[count] << ":" ;
       }
    myfile.close();
   }
}
    close(fd);

    return 0;
}
