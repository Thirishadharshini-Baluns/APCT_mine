/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies
 /**************************************************************************************************/

#include "application/application.hpp"

#include <thread>

#include "constants.hpp"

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

int checklicense();

void CreateVersionFile();

int main(int argc, char **argv) {
	// isolating threads to specific cores
	cpu_set_t app_cpu;
	cpu_set_t support_cpu;
	cpu_set_t other_cpu;

	CPU_ZERO(&app_cpu);
	CPU_ZERO(&support_cpu);
	CPU_ZERO(&other_cpu);

	CPU_SET(3, &app_cpu);
	CPU_SET(2, &support_cpu);
	CPU_SET(1, &other_cpu);

	int check_lic;
	//Check License
	check_lic = checklicense();
	std::cout << "license  :" << check_lic << std::endl;

	if (check_lic != 1)
		return 0;

	std::cout << "starting  the application" << std::endl;

	/* Creating Version File */
	CreateVersionFile();

	/** initializing all settings **/
	initialize_settings();

	/** spanning the supporting threads **/
#ifdef CMD_SERVER
	std::thread cmd_thread(manage_cmd_srvr);
#ifdef ENABLE_CPU_THREAD_AFFINITY
	pthread_setaffinity_np(cmd_thread.native_handle(), sizeof(cpu_set_t), &other_cpu);
#endif
#endif
	usleep(500000);

#ifdef IMG_SERVER
	std::thread img_thread(manage_img_srvr);
#ifdef ENABLE_CPU_THREAD_AFFINITY
	pthread_setaffinity_np(img_thread.native_handle(), sizeof(cpu_set_t), &support_cpu);
#endif
#endif
	usleep(500000);

#ifdef DATA_SERVER
	std::thread data_thread(manage_data_srvr);
#ifdef ENABLE_CPU_THREAD_AFFINITY
	pthread_setaffinity_np(data_thread.native_handle(), sizeof(cpu_set_t), &support_cpu);
#endif
#endif
	usleep(500000);

#ifdef SPT_THREAD
	std::thread misc_thread(manage_support);
#ifdef ENABLE_CPU_THREAD_AFFINITY
	pthread_setaffinity_np(misc_thread.native_handle(), sizeof(cpu_set_t), &other_cpu);
#endif
#endif
	usleep(500000);

	/** spanning the primary thread for managing application **/
	std::thread app_thread(manage_application);
#ifdef ENABLE_CPU_THREAD_AFFINITY
	pthread_setaffinity_np(app_thread.native_handle(), sizeof(cpu_set_t), &app_cpu);
#endif

	/** waiting for all the threads to complete execution **/
	app_thread.join();

#ifdef SPT_THREAD
	misc_thread.join();
#endif

#ifdef DATA_SERVER
	data_thread.join();
#endif

#ifdef CMD_SERVER
	cmd_thread.join();
#endif

#ifdef IMG_SERVER
	img_thread.join();
#endif

	return 0;
}

int checklicense() {
	std::string iface1;
//        char *iface1;//"e";
	std::array<int, 6> read { 0, 0, 0, 0, 0, 0 };
	std::array<int, 6> value { 1, 1, 1, 1, 1, 1 };

	std::string line;                      // This will store your tokens
	std::ifstream file("/home/ubilinux/.data.lic");
	if (file.fail()) {
		//File does not exist code here
		std::cout << "License file not present" << std::endl;
		return -1;
	}
	getline(file, iface1, ':');   // You can have a different delimiter
//        cout<<"Ethernet  :"<<iface1<<endl;

//        getchar();
//	file.clear();
//	file.seekg(0);

//int read[6];
//int value[6];

	for (int i = 0; i < 6; i++) {
		getline(file, line, ':');   // You can have a different delimiter
		read[i] = stoi(line);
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
	strncpy(ifr.ifr_name, iface, IFNAMSIZ - 1);

	if (0 == ioctl(fd, SIOCGIFHWADDR, &ifr)) {
		mac = (unsigned char*) ifr.ifr_hwaddr.sa_data;

		//display mac address
		//      printf("Mac : %.2X:%.2X:%.2X:%.2X:%.2X:%.2X\n" , mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
		value[0] = int(mac[4]) + 3;
		value[1] = int(mac[1]) + 7;
		value[2] = int(mac[3]) + 11;
		value[3] = int(mac[5]) + 3;
		value[4] = int(mac[0]) + 7;
		value[5] = int(mac[1]) + 11;
	}
	close(fd);

	if (read == value) {
		std::cout << "License Valid" << std::endl;
		return 1;
	} else {
		std::cout << "License Not Valid" << std::endl;
		return -1;
	}

}

void CreateVersionFile() {
	std::ofstream outFile;
	system("rm UBOT_Version");
	outFile.open("UBOT_Version", std::ios::out);
	if (!outFile.is_open()) {
		std::cerr << "Failed to open the file." << std::endl;
		abort();
	}
	std::string text = VERSION;
	outFile << text;
	outFile.close();
}

