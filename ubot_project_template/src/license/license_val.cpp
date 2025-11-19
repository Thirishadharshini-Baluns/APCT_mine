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
#include <array>
using namespace std;


int main(int argc, char **argv )
{

	string iface1;
//        char *iface1;//"e";
std::array<int, 6> read {0,0,0,0,0,0};
std::array<int, 6> value {1,1,1,1,1,1};

	string line;                      // This will store your tokens
	ifstream file(".data.lic");
	if(file.fail()){
      	  //File does not exist code here
	cout<<"License file not present"<<endl;
	return -1;
    	}
	getline(file, iface1, ':');   // You can have a different delimiter
//        cout<<"Ethernet  :"<<iface1<<endl;

//        getchar();
//	file.clear();
//	file.seekg(0);

//int read[6];
//int value[6];


for (int i=0; i<6;i++)
{
	getline(file, line, ':');   // You can have a different delimiter
	read[i]= stoi(line);
//        cout<<read[i]<<endl;
}
       file.close();

    int fd;
    struct ifreq ifr;
//    char *iface = argv[1];//"e";
    const char *iface = iface1.c_str();
    unsigned char *mac = NULL;
    memset(&ifr, 0, sizeof(ifr));

    fd = socket(AF_INET, SOCK_DGRAM, 0);
    ifr.ifr_addr.sa_family = AF_INET;
    strncpy(ifr.ifr_name , iface , IFNAMSIZ-1);

    if (0 == ioctl(fd, SIOCGIFHWADDR, &ifr)) {
        mac = (unsigned char *)ifr.ifr_hwaddr.sa_data;

        //display mac address
  //      printf("Mac : %.2X:%.2X:%.2X:%.2X:%.2X:%.2X\n" , mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
       value[0]  = int(mac[4]) + 3 ;
       value[1]  = int(mac[1]) + 7 ;
       value[2]  = int(mac[3]) + 11;
       value[3]  = int(mac[5]) + 3 ;
       value[4]  = int(mac[0]) + 7 ;
       value[5]  = int(mac[1]) + 11;
     }
    close(fd);

if( read == value ) {
cout<<"License Valid"<<endl;
}
else
{
cout<<"License Not Valid"<<endl;
}

    return 0;
}
