/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies

 */
/**************************************************************************************************/
#include "process_image.hpp"

#include <unistd.h>

#include <chrono>
#include <opencv2/opencv.hpp>
// #include <opencv2/text.hpp>
#include <errno.h> /* ERROR Number Definitions           */
#include <fcntl.h> /* File Control Definitions           */
#include <opencv2/highgui/highgui_c.h>
#include <stdio.h>
#include <sys/stat.h>
#include <termios.h> /* POSIX Terminal Control Definitions */

#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>
#include <cmath>
#include <opencv2/imgproc/imgproc.hpp>
#include <opencv2/opencv.hpp>
#include <thread>

#include "application_configurations/app_constants.hpp"
#include "constants.hpp"
#include "io_nayanam/gpio_functions.hpp"
// #include "phidget22.h"

#include <algorithm>  // std::sort
#include <chrono>
#include <ctime>
#include <fstream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>
std::ofstream outfile;

namespace pt = boost::property_tree;
// #define ENABLE_CUSTOM_TCP
#ifdef ENABLE_MODBUS
#include "modbus/modbus.hpp"
modbus mb = modbus(MB_IP_ADDRESS, MB_PORT);
#endif
#ifdef ENABLE_CUSTOM_TCP
#include "tcp_communication/tcp_communication.hpp"
nuera::TCPCommunication custom_tcp(PORT_NO, BUF_SIZE, TIMEOUT, false);
#endif

#include "pattern_match.hpp"
//*****************  Add required Global Instantiation and Declarations below  *****************//
// #define ENABLE_EXAMPLE
using namespace std;
using namespace cv;
nuera::PatternMatching pat_mat;
int tcp_counter = 0;
int fd; /*File Descriptor*/
// PhidgetReturnCode res;
// PhidgetDigitalOutputHandle ch0;

struct roi_info roi;
cv::Mat template_image, templ;
cv::Mat mask_image, a_check_ref;
cv::Mat output_image;
std::string write_string;
auto color = Scalar(0, 255, 0);
float scale = 1;
float cycles = 0.0;
auto cycle_start = std::chrono::high_resolution_clock::now();
// string job_select = "";
// int pattern_match_status;
// int pass_count = 0;
// int fail_count = 0;
// bool matching_pass = false;
// bool alignment_fails = false;
nuera::data_pair new_data;
cv::Mat tmp_gray1, img;
string path = "/home/ubilinux/config_files/";
string update_path = "";

// Create empty property tree object
pt::ptree tree;
cv::Mat temp_resize;
int width = 250;
int width_angle = 0;
int width_counter = 0;
int wander_counter = 0;
int angle_counter = 0;
int color_counter = 0;
int creese_counter = 0;
int calib = 0;
vector<int> avg_wander_pos;
int wander_error_even = 0;
int wander_error_odd = 0;
bool even_odd_image = true;

struct myclass_b {
	bool operator()(cv::Point pt1, cv::Point pt2) {
		return (pt1.x < pt2.x);
	}
} xsort_a;

// struct myclass_a {
//	bool operator()(cv::Point pt1, cv::Point pt2) {
//		return (pt1.y < pt2.y);
//	}
// } ysort_a;
//
// struct myclass_c {
//	bool operator()(cv::Point pt1, cv::Point pt2) {
//		return (pt1.x > pt2.x);
//	}
// } xsort_d;
//
// struct myclass_d {
//	bool operator()(cv::Point pt1, cv::Point pt2) {
//		return (pt1.y > pt2.y);
//	}
// } ysort_d;
//
// bool sortbysec(const pair<pair<int, int>, int> &a,
//		const pair<pair<int, int>, int> &b) {
//	return (a.second > b.second);
// }
//// comparison function object
// bool compareContourAreas(std::vector<cv::Point> contour1,
//		std::vector<cv::Point> contour2) {
//	double i = fabs(contourArea(cv::Mat(contour1)));
//	double j = fabs(contourArea(cv::Mat(contour2)));
//	return (i < j);
// }

// cigar - Final, MixPOD, Classic Refresh, Gold Wills - Red
// working vector<int> graph_global = std::vector<int>({67,67,70,73,75,76,77,78,80,82,85,87,88,90,91,93,95,96,97,98,97,99,100,101,103,103,104,106,106,107,108,110,110,111,113,113,114,115,116,117,117,116,115,115,113,113,111,110,110,109,107,106,104,103,103,102,102,101,99,98,97,97,94,93,92,90,86,84,80,78,75,70,68,66,64,60,58,-1,-1,-1,-1});
////10 March 23
// vector<int> graph_global = std::vector<int>( { 70, 70, 71, 74, 77, 81, 85, 87,
//		89, 91, 93, 94, 95, 97, 99, 101, 103, 106, 108, 108, 107, 107, 107, 108,
//		109, 111, 112, 111, 111, 112, 113, 114, 116, 118, 119, 119, 118, 117,
//		118, 117, 116, 116, 114, 111, 111, 110, 110, 111, 111, 111, 110, 108,
//		108, 107, 106, 106, 105, 102, 100, 99, 98, 97, 96, 94, 92, 90, 87, 84,
//		83, 81, 79, 78, 77, 75, 74, 73, 72, -1, -1 });

////-------25 July 2023-- New setup -----------For 100 Pixels value
// vector<int> graph_global = std::vector<int>( { 68, 68, 69, 69, 70, 70, 71, 74, 77, 81, 83, 85, 86, 87, 88,
//		89, 91, 92, 93, 94, 95, 97, 98, 99, 100, 101, 103, 106, 108, 108, 107, 107, 107, 108,
//		109, 111, 112, 111, 111, 112, 113, 114, 116, 118, 119, 119, 118, 117,
//		118, 117, 116, 116, 114, 111, 111, 110, 110, 111, 111, 111, 110, 108,
//		108, 107, 106, 106, 105, 104, 103, 102, 100, 99, 98, 97, 96, 95, 94, 92, 90, 89, 88, 87, 86, 84,
//		83, 81, 79, 78, 77, 75, 74, 73, 72, 72, 71, 70, 69, 69, 68, 68 });

//-------26 July 2023-- New setup -----------For 95 Pixels value

// vector<int> graph_global = std::vector<int>( { 68, 69,  70, 70, 71, 74, 77, 81, 83, 85, 86, 87, 88,
//		89, 91, 93, 94, 95, 97, 98, 99, 100, 101, 103, 106, 108, 107, 107, 108,
//		109, 111, 112, 111, 111, 112, 113, 114, 116, 118, 119, 119, 118, 117,
//		118, 117, 116, 116, 114, 111, 111, 110, 110, 111, 111, 111, 110, 108,
//		108, 107, 106, 106, 105, 104, 103, 102, 100, 99, 98, 97, 96, 95, 94, 92, 90, 89, 88, 87, 86, 84,
//		83, 81, 79, 78, 77, 75, 74, 73, 72, 72, 71, 70, 69, 69, 68, 68 });

void readLiveCounter(struct nuera::app_configs *get) {
	std::ifstream file(LIVE_COUNTER_PATH);
	if (!file.is_open()) {
		std::cerr << "Error opening the file!" << std::endl;
		return;
	}

	// Read the first line
	std::string firstLine;
	std::getline(file, firstLine);

	// Vector to store parsed integers from the first line
	std::vector<int> integers;

	// Use a string stream to parse the comma-separated values
	std::istringstream ss(firstLine);
	std::string token;
	// Iterate through the comma-separated values
	while (std::getline(ss, token, ',')) {
		// Convert each token to an integer and add it to the vector
		try {
			integers.push_back(std::stoi(token));
		} catch (const std::exception &e) {
			std::cerr << "Error: " << e.what() << '\n';
			return; // Exit on error
		}
	}

	// Close the file
	file.close();

	// Display the parsed integers from the first line
	std::cout << "\nParsed integers from the first line: ";
	for (size_t num = 0; num < integers.size(); num++) {
		std::cout << num << ":" << integers[num] << " ";
	}
	std::cout << std::endl;

	// Check if there are enough integers in the line
	if (integers.size() > 8) {
		// Assuming `get` is a pointer to a CounterData struct
		cout << "Updating Counter!" << endl;
		get->no_of_pass = integers[3];
		get->no_of_fail = integers[4];
		width_counter = integers[5];
		angle_counter = integers[6];
		wander_counter = integers[7];
		color_counter = integers[8];
		// Other operations based on parsed values
	} else {
		std::cerr << "Not enough integers in the line!" << std::endl;
		// Handle the case where there are not enough integers in the line
	}
}

vector<int> readCSVFileint(const string &filename) {
	vector<int> data;
	ifstream file(filename);
	cout << "======>>>>ReadingFile" << endl;

	if (!file) {
		cerr << "Error opening file: " << filename << std::endl;
		return data;
	}

	string line;
	while (getline(file, line)) {
		// cout << line << endl;
		istringstream iss(line);
		string token;
		while (std::getline(iss, token, ',')) {
			// cout<<token<<' ';
			data.push_back(stoi(token));
		}
		// cout<<endl;
	}
	file.close();
	return data;
}
string csvFilePath = "/home/ubilinux/data/calib.csv";
static vector<int> graph_global = readCSVFileint(csvFilePath);

vector<int> graph_global_r = graph_global;

std::string time_in_YYYY_MM_DD() {
	using namespace std::chrono;

	auto now = system_clock::now();
	auto timer = system_clock::to_time_t(now);
	std::tm bt = *std::localtime(&timer);

	std::ostringstream oss;

	oss << std::put_time(&bt, "%Y_%m_%d");  // HH:MM:SS

	return oss.str();
}

std::string time_in_YYYY_MM_DD_HH_MM_SS_MMM() {
	using namespace std::chrono;

	auto now = system_clock::now();
	auto timer = system_clock::to_time_t(now);
	std::tm bt = *std::localtime(&timer);

	auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;

	std::ostringstream oss;

	oss << std::put_time(&bt, "%Y_%m_%d_%H_%M_%S_");  // HH:MM:SS
	oss << '.' << std::setfill('0') << std::setw(3) << ms.count();

	return oss.str();
}

bool FileExists(const std::string &name) {
	struct stat buffer;
	return (stat(name.c_str(), &buffer) == 0);
}

// void CCONV setStateDone(PhidgetHandle phid, void *ctx, PhidgetReturnCode res) {
//   usleep(1000);
//   PhidgetDigitalOutput_setState((PhidgetDigitalOutputHandle)phid, 0);
//// PhidgetDigitalOutput_setState(ch0, 0);
//// Async call completed
//}

int init_image_processing(struct nuera::app_configs *get) {
	std::cout << "Init Image Processing" << std::endl;
	// add all the required initializing sequences below
	APRINT("initializing sequence");
	//  PhidgetDigitalOutput_create(&ch0);
	//  Phidget_setIsHubPortDevice((PhidgetHandle)ch0, 1);
	//  Phidget_setHubPort((PhidgetHandle)ch0, 0);
	//  res = Phidget_openWaitForAttachment((PhidgetHandle)ch0, PHIDGET_TIMEOUT_DEFAULT);
	//  if (res != EPHIDGET_OK)
	//  return 1; // Exit in error

	fd = open("/dev/ttyACM0", O_RDWR | O_NOCTTY | O_NDELAY);
	/* ttyUSB0 is the FT232 based USB2SERIAL Converter   */
	/* O_RDWR Read/Write access to serial port          */
	/* O_NOCTTY - No terminal will control the process   */
	/* O_NDELAY -Non Blocking Mode,Does not care about-  */
	/* -the status of DCD line,Open() returns immediatly */

	if (fd == -1) /* Error Checking */
		printf("\n  Error! in Opening ttyACM0  ");
	else
		printf("\n  ttyUSB0 Opened Successfully ");
	struct termios SerialPortSettings; /* Create the structure                          */
	tcgetattr(fd, &SerialPortSettings); /* Get the current attributes of the Serial port */
	cfsetispeed(&SerialPortSettings, B115200); /* Set Read  Speed as 9600                       */
	cfsetospeed(&SerialPortSettings, B115200); /* Set Write Speed as 9600                       */
	SerialPortSettings.c_cflag &= ~PARENB; /* Disables the Parity Enable bit(PARENB),So No Parity   */
	SerialPortSettings.c_cflag &= ~CSTOPB; /* CSTOPB = 2 Stop bits,here it is cleared so 1 Stop bit */
	SerialPortSettings.c_cflag &= ~CSIZE; /* Clears the mask for setting the data size             */
	SerialPortSettings.c_cflag |= CS8; /* Set the data bits = 8                                 */
	SerialPortSettings.c_cflag &= ~CRTSCTS; /* No Hardware flow Control                         */
	SerialPortSettings.c_cflag |= CREAD | CLOCAL; /* Enable receiver,Ignore Modem Control lines       */
	SerialPortSettings.c_iflag &= ~(IXON | IXOFF | IXANY); /* Disable XON/XOFF flow control both i/p and o/p */
	SerialPortSettings.c_iflag &= ~(ICANON | ECHO | ECHOE | ISIG); /* Non Cannonical mode                            */
	SerialPortSettings.c_oflag &= ~OPOST; /*No Output Processing*/

	if ((tcsetattr(fd, TCSANOW, &SerialPortSettings)) != 0) /* Set the attributes to the termios structure*/
		printf("\n  ERROR ! in Setting attributes");
	else
		printf("\n  BaudRate = B115200 \n  StopBits = 1 \n  Parity   = none");

	scale = 1;
	roi.x = (int) get->roi[ROI_1].x * scale;
	roi.y = (int) get->roi[ROI_1].y * scale;
	roi.width = (int) get->roi[ROI_1].width * scale;
	roi.height = (int) get->roi[ROI_1].height * scale;

	int pass = 0, fail = 0;
	ifstream myfile;
	myfile.open("/home/ubilinux/.pass");
	myfile >> pass;
	myfile.close();
	ifstream f_file;
	f_file.open("/home/ubilinux/.fail");
	f_file >> fail;
	f_file.close();

	get->no_of_fail = 0;
	get->no_of_pass = 0;

	// std::cout << "entered initializing the process" << std::endl;
	//  TODO: provide a valid path for Template image w.r.t the Ubilinux platform
	//   update_path = path + "template.png";
	//   cout <<"File path   : "<<update_path<<endl;
	//   template_image = cv::imread(update_path, CV_LOAD_IMAGE_COLOR);
	templ = cv::imread("/home/ubilinux/config_files/template.bmp", 1);
	a_check_ref = imread("/home/ubilinux/config_files/template.bmp", 1);
	update_path = path + "mask.png";
	mask_image = cv::imread(update_path, 1);
	//  //cv::imshow("mask", mask_image);
	//  //cv::waitKey(100);

	if (not mask_image.empty()) {
		cv::inRange(mask_image, cv::Scalar(0, 0, 254), cv::Scalar(0, 0, 255), mask_image);
		cv::bitwise_not(mask_image, mask_image);
		// cv::resize(mask_image,mask_image,cv::Size (1280,960));
		//		cv::resize(mask_image, mask_image,
		//				cv::Size(template_image.cols, template_image.rows));
		cv::cvtColor(mask_image, mask_image, CV_GRAY2RGB);
		cv::resize(mask_image, mask_image, cv::Size(), scale, scale);
	}
	if (not template_image.empty()) {
		cv::resize(template_image, template_image, cv::Size(), scale, scale);
		pat_mat.initialize_engine(template_image, get);
		cv::Rect myROI(get->roi[0].x * scale, get->roi[0].y * scale, get->roi[0].width * scale, get->roi[0].height * scale);
		if (myROI.x + myROI.width > template_image.cols) {
			myROI.x = 0;
			myROI.width = template_image.cols;
		}
		if (myROI.y + myROI.height > template_image.rows) {
			myROI.y = 0;
			myROI.height = template_image.rows;
		}

		cv::Mat croppedImage = template_image(myROI);
		cv::resize(croppedImage, temp_resize, cv::Size(200, 150), 0, 0);
		cv::line(temp_resize, cv::Point(1, 1), cv::Point(199, 1), cv::Scalar(0, 138, 236), 3, 8);
		cv::line(temp_resize, cv::Point(199, 1), cv::Point(199, 149), cv::Scalar(0, 138, 236), 3, 8);
		cv::line(temp_resize, cv::Point(1, 149), cv::Point(199, 149), cv::Scalar(0, 138, 236), 3, 8);
		cv::line(temp_resize, cv::Point(1, 1), cv::Point(1, 149), cv::Scalar(0, 138, 236), 3, 8);
		//		cout << "Initialize done" << endl;
	}

	/*********************    DO NOT MODIFY THE BELOW CONTENTS    *************************************/
#ifdef ENABLE_MODBUS
    /* Initializing MODBUS communication */
    mb.modbus_set_slave_id(1);  // set slave id
    mb.modbus_connect();        // connect with the server
#endif

#ifdef ENABLE_CUSTOM_TCP
    for (int i = 0; i < 3; i++) {
        if (custom_tcp.start_server()) {  // trying to start the server
            break;
        }
        usleep(5000000);
    }  // try for 3 counts
#endif
	readLiveCounter(get);
	std::cout << "Pass:" << get->no_of_pass << std::endl;
	std::cout << "Fail:" << get->no_of_fail << std::endl;
	std::cout << "Width:" << width_counter << std::endl;
	std::cout << "Angle:" << angle_counter << std::endl;
	std::cout << "Wander:" << wander_counter << std::endl;
	std::cout << "Flag:" << color_counter << std::endl;
	//---------------------------------------------------------------------------------------------------//
	return 0;
}

int reinit_image_processing(struct nuera::app_configs *get) {
	APRINT("reinit");
	// add all the required re-initializing sequences below
	roi.x = (int) get->roi[ROI_1].x * scale;
	roi.y = (int) get->roi[ROI_1].y * scale;
	roi.width = (int) get->roi[ROI_1].width * scale;
	roi.height = (int) get->roi[ROI_1].height * scale;
	a_check_ref = imread("/home/ubilinux/config_files/template.bmp", 0);

	//    update_path = path + "template.png";
	//    cout <<"File path   : "<<update_path<<endl;
	//    template_image = cv::imread(update_path, CV_LOAD_IMAGE_COLOR);
	//    templ = cv::imread("/home/ubilinux/config_files/template.bmp", CV_LOAD_IMAGE_COLOR);
	update_path = path + "mask.png";
	mask_image = cv::imread(update_path, 1);
	//
	//    //cv::imshow("mask1", mask_image);
	//    //cv::waitKey(0);
	if (not mask_image.empty()) {
		cv::inRange(mask_image, cv::Scalar(0, 0, 254), cv::Scalar(0, 0, 255), mask_image);
		cv::bitwise_not(mask_image, mask_image);
		//  cv::resize(mask_image,mask_image,cv::Size (1280,960));
		cv::cvtColor(mask_image, mask_image, CV_GRAY2RGB);
		//		cv::resize(mask_image, mask_image,
		//				cv::Size(template_image.cols, template_image.rows));
		cv::resize(mask_image, mask_image, cv::Size(), scale, scale);
	}
	if (not template_image.empty()) {
		cv::resize(template_image, template_image, cv::Size(), scale, scale);
		pat_mat.initialize_engine(template_image, get);
		cv::Rect myROI(get->roi[0].x * scale, get->roi[0].y * scale, get->roi[0].width * scale, get->roi[0].height * scale);

		if (myROI.x + myROI.width > template_image.cols) {
			myROI.x = 0;
			myROI.width = template_image.cols;
		}
		if (myROI.y + myROI.height > template_image.rows) {
			myROI.y = 0;
			myROI.height = template_image.rows;
		}

		cv::Mat croppedImage = template_image(myROI);
		cv::resize(croppedImage, temp_resize, cv::Size(200, 150), 0, 0);
		cv::line(temp_resize, cv::Point(1, 1), cv::Point(199, 1), cv::Scalar(0, 8, 236), 3, 8);
		cv::line(temp_resize, cv::Point(199, 1), cv::Point(199, 149), cv::Scalar(0, 138, 236), 3, 8);
		cv::line(temp_resize, cv::Point(1, 149), cv::Point(199, 149), cv::Scalar(0, 138, 236), 3, 8);
		cv::line(temp_resize, cv::Point(1, 1), cv::Point(1, 149), cv::Scalar(0, 138, 236), 3, 8);
	}
	return 0;
}

//int inc = 0;
bool status = false;
cv::Mat process_image(cv::Mat &input_image, struct nuera::app_configs *get, string &result, string &report, string &result_out) {
	std::cout << "Processing Image" << std::endl;
	auto t1 = std::chrono::high_resolution_clock::now();
	even_odd_image = !even_odd_image;
#ifndef LOCAL_IMAGE
	if (get->Rotate_img != 3) {
		rotate(input_image, input_image, get->Rotate_img);
	}
#endif
	bool isFailed[5] = { true, true, true, true, true };
	result = "dontlog";
	int height = 0;
	std::string result_string = "FAIL";
	if ((get->no_of_fail == 0 && get->no_of_pass == 0) || get->reset_counter) {
		width_counter = 0;
		wander_counter = 0;
		angle_counter = 0;
		color_counter = 0;
		creese_counter = 0;
		get->no_of_fail = 0;
		get->no_of_pass = 0;
		get->reset_counter = false;
	}

	if (get->calib_update)  // update_template
	{
		graph_global = graph_global_r;
		get->calib_update = false;
		calib = 0;
	}
//#define LOCAL_IMAGE
//#ifdef LOCAL_IMAGE  //Check and Change in constants.hpp
//	inc++;
//	std::string load_path = "/home/prem/ITC_MachineFiles/ITC_HDC_M31/2025_03_17/";
//	std::string path1 = load_path + to_string(inc) + ".jpg";
//	if (inc == 1)
//		inc = 0;
//
//	std::cout << path1 << std::endl;
//	input_image = imread(path1, 1);
//#endif

	Mat master;
	input_image.copyTo(master);
	output_image = input_image.clone();

	if (get->img_display == 0) {
		output_image = input_image.clone();
//		inc = 0;
		return output_image;
	}

	if (get->Save_Raw == 1) {
		std::string folder_path = "/home/ubilinux/data/orign/" + time_in_YYYY_MM_DD();
		mkdir(folder_path.c_str(), 0700);
		std::string path_ref = folder_path + "/" + time_in_YYYY_MM_DD_HH_MM_SS_MMM() + ".jpg";
//		std::cout << "Save Raw image : " << path_ref << std::endl;
		imwrite(path_ref, input_image);
	}

	//-----------------------Creese start -----------------------------------///

	//------------------------another_angle_check------started-------------------//
	//	if (false) { //get->creese_check == 1
	//		isFailed[4] = false;
	//		cv::Rect crop_region4(get->roi[2].x, get->roi[2].y, get->roi[2].width,
	//				get->roi[2].height); //roi-0 - Width
	//		Mat roi4 = input_image(crop_region4); //mask_icon
	//		// tmp_gray1 = gray_color.clone();
	//		Mat roi4_gray;
	//		cvtColor(roi4, roi4_gray, CV_BGR2GRAY);
	//		Mat dil, thres, sobelxy11;
	//		Mat dilthr;
	//		Sobel(roi4_gray, sobelxy11, 0, 0, 1, 3, 1, 0, BORDER_REPLICATE);
	//
	//		threshold(sobelxy11, dilthr, get->threshold_value, 255,
	//				get->threshold_type);	//THRESH_BINARY THRESH_OTSU
	//
	//		bitwise_and(Result_img, dilthr, dilthr);
	//
	//		int morph_size = 2;
	//		Mat element = getStructuringElement(MORPH_RECT,
	//				Size(1 * morph_size + 1, 1 * morph_size + 1),
	//				Point(morph_size, morph_size));
	//
	//		vector<Vec4i> lines;
	//		vector<vector<Point> > contours1;
	//		vector<Vec4i> hierarchy1;
	//		//vector <cv::Point> center_wander, distance_angle;
	//		//vector< pair<pair<int, int>,int> > center_distance;
	//		findContours(dilthr, contours1, hierarchy1, CV_RETR_EXTERNAL,
	//				CHAIN_APPROX_SIMPLE, Point(-1, -1));
	//		Mat drawing1 = Mat::zeros(dilthr.size(), CV_8UC3);
	//		std::cout << "Contour size of wander :" << contours1.size();
	//		for (size_t i = 0; i < contours1.size(); i++) {
	//			int area = contourArea(contours1[i]);
	//			RotatedRect minRect = minAreaRect(contours1[i]);
	//			Point2f rect_points[4];
	//			minRect.points(rect_points);
	//			int width = minRect.size.width;
	//			if (minRect.size.width < minRect.size.height) {
	//				minRect.angle = minRect.angle - 90;
	//			}
	//			if (minRect.angle >= -90) {
	//				width = minRect.size.width;
	//			} else {
	//				width = minRect.size.height;
	//			}
	//			if (minRect.angle < -90)
	//				minRect.angle = minRect.angle + 180;
	//
	//			//std::cout<<"W  :"<<width<<" H: "<<minRect.size.height<<" A:"<<minRect.angle<<std::endl;
	//			//drawContours( input, contours1, (int)i, Scalar(0,0,255), 2, LINE_8, hierarchy1, 0 );
	//			if (width > (get->max_area)
	//					&& (abs(minRect.angle) > 95 || abs(minRect.angle) < 85))
	//					//max_area is length value
	//					{
	//				//drawContours( input, contours1, (int)i, color, 2, LINE_8, hierarchy1, 0 );
	//				//center_wander.push_back(minRect.center);
	//				//distance_angle.push_back(Point(int(minRect.angle),width));
	//				//center_distance.push_back(make_pair(make_pair(int(minRect.center.x), int(minRect.center.y)), width));
	//				for (int j = 0; j < 4; j++) {
	//					line(roi4, rect_points[j], rect_points[(j + 1) % 4],
	//							Scalar(0, 0, 255), 3);
	//				}
	//				isFailed[4] = true;
	//				//cout<<"Angle  :"<<minRect.angle<<endl;
	//				//std::cout<<"W  :"<<width<<" H: "<<minRect.size.height<<" A:"<<minRect.angle<<std::endl;
	//			}
	//		}
	//		roi4.copyTo(output_image(crop_region4));
	////      imshow("roi4", roi4);
	//	}

	//------------------------Width_check------------//
	cv::Rect crop_region1(get->roi[0].x, get->roi[0].y, get->roi[0].width, get->roi[0].height);  // roi-0 - Width
	Mat crop_input1;
	try {
		crop_input1 = input_image(crop_region1);
	} catch (...) {
		putText(master, "ROI Error", Point(0, master.rows / 2 - 30), 1, 2, Scalar(0, 0, 255), 2, 8);
		return master;
	}
	Mat gray1;
	Mat imgParticle = crop_input1.clone();

	// cout<<"mask_input.size() 1= "<<mask_image.size()<<endl<<"crop_input1.size() 1= "<<crop_input1.size()<<endl;

	resize(mask_image, mask_image, input_image.size());
	Mat mask_input = mask_image(crop_region1);
	bitwise_and(mask_input, crop_input1, crop_input1);

	// cout<<"mask_input.size() = "<<mask_input.size()<<endl<<"crop_input1.size() = "<<crop_input1.size()<<endl;
	cvtColor(crop_input1, gray1, CV_BGR2GRAY);

	if (get->img_display == 2) {
		output_image = crop_input1.clone();
		return output_image;
	}  // width_input

	threshold(gray1, gray1, get->width_threshold_variation, 255, THRESH_BINARY); // 40 --- width
	if (get->img_display == 3) {
		output_image = gray1.clone();
		return output_image;
	}  // width_threshold

	int noneZeroGray1 = cv::countNonZero(gray1);
//	std::cout << "noneZeroGray1:" << noneZeroGray1 << std::endl;
//	namedWindow("noneZeroGray1", WINDOW_NORMAL);
//	imshow("noneZeroGray1", gray1);
//	namedWindow("crop_input1", WINDOW_NORMAL);
//	imshow("crop_input1", crop_input1);
//	waitKey();

	vector<vector<Point>> contours;
	vector<Point2f> wander_refP(4, Point(0.0, 0.0));

	findContours(gray1, contours, RETR_LIST, CHAIN_APPROX_SIMPLE);
	Mat drawing = Mat::zeros(gray1.size(), CV_8UC3);
	int img_area = (gray1.rows * gray1.cols);
	int counter = 0;
	int angle_pos_rslt = 0;

	vector<Point> justContour;

	for (size_t i = 0; i < contours.size(); i++) {
		double area = contourArea(contours[i]);
		if (area > get->threshold_value) {
			for (size_t j = 0; j < contours[i].size(); j++) {
				justContour.push_back(contours[i][j]);
			}
		}
	}
//	int area = 0;2
	Rect bound_area;
	RotatedRect minRect;
	if (justContour.size() != 0) {
		bound_area = boundingRect(justContour);
		minRect = minAreaRect(justContour);
//		area = bound_area.area();
	}

//	std::cout << "Area=>" << area << endl;
//	std::cout << "ImgArea=>" << img_area << endl;
//	std::cout << "ImgArea=>" << img_area * 0.3 << endl;

	if ((noneZeroGray1 > (int) img_area * 0.4)) {  // 0.25
		counter++;
		if (float(bound_area.area()) < (0.99 * img_area)) {

//            if (bound_area.height > bound_area.width) {
//                width = bound_area.width;
//                height = bound_area.height;
//            } else {
//                width = bound_area.height;
//                height = bound_area.width;
//            }

			Point2f rect_points[4];
			minRect.points(rect_points);

			wander_refP[0] = rect_points[0]; //Point2f(rect_points[i].x, rect_points[i].y));
			wander_refP[1] = rect_points[1];
			wander_refP[2] = rect_points[2];
			wander_refP[3] = rect_points[3];

			// wander_refP[0] = Point2f(bound_area.x, bound_area.y);
			// wander_refP[1] = Point2f(bound_area.x + width, bound_area.y);
			// wander_refP[2] = Point2f(bound_area.x, bound_area.y + height);
			// wander_refP[3] = Point2f(bound_area.x + width, bound_area.y + height);
			int width, width_angle;
			if (minRect.size.width < minRect.size.height) {
				width_angle = minRect.angle + 180;
				//printf("Angle along longer side: %7.2f\n", minRect.angle+180);
			} else {
				width_angle = minRect.angle + 90;
				//printf("Angle along longer side: %7.2f\n", minRect.angle+90);
			}
			width = minRect.size.width;
			height = minRect.size.height;
			if (minRect.size.width > minRect.size.height) {
				width = minRect.size.height;
				height = minRect.size.width;
			}
			int width_x = bound_area.x;
			int width_x1 = bound_area.x + width;
			int roi_w = get->roi[0].width;
			//       cout << "Width_ x    =  " << width_x << endl;
			//       cout << "width x+ w  = " << width_x1 << endl;
			Scalar width_color = Scalar(0, 0, 255);

//			//-----------------------------------------------------Width Particle------------------------------------------------------//
////			Mat imgParticle; //This is Cloned on the top
//			cvtColor(imgParticle, imgParticle, COLOR_BGR2GRAY);
//			if (get->img_display == 9) {
//				output_image = imgParticle.clone();
//				return output_image;
//			}  // widthParticle_Input
//
//			cv::Point2f verticesParticle[4];
//			std::vector<std::vector<cv::Point>> fillContours(1);
//
//			RotatedRect rotatedRectSmall(minRect.center, Size(minRect.size.width - 10, minRect.size.height - 10), minRect.angle);
//			rotatedRectSmall.points(verticesParticle);
//			// Draw the rotated rectangle by connecting the vertices
//			for (int i = 0; i < 4; i++) {
//				fillContours[0].push_back(verticesParticle[i]);
//			}
//			Mat imgMask(imgParticle.size(), CV_8UC1, Scalar(255));
//			cv::fillPoly(imgMask, fillContours, Scalar(0));
//			add(imgMask, imgParticle, imgParticle);
//			Mat imgDebug = imgParticle.clone();
//			threshold(imgParticle, imgParticle, 10, 255, THRESH_BINARY);
//			Mat kernelParticle = getStructuringElement(MORPH_RECT, Size(9, 9));
//			dilate(imgParticle, imgParticle, kernelParticle);
//
////cout<<"\t\tSize(imgParticle):"<<imgParticle.size()<<endl;
////cout<<"\t\tWidth:"<<width<<endl;
////cout<<"\t\tHeight:"<<crop_region3.height<<endl;
//
//			imgParticle(Range(0, crop_region1.height), Range(0, width)).copyTo(imgParticle);
//
//			int particleSize = (imgParticle.rows * imgParticle.cols) - countNonZero(imgParticle);
//			if (get->img_display == 10) {
//				vector<vector<Point>> contoursParticle;
//				output_image = master.clone();
//				bitwise_not(imgParticle, imgParticle);
//				findContours(imgParticle, contoursParticle, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
//				cvtColor(imgParticle, imgParticle, COLOR_GRAY2BGR);
//				drawContours(imgParticle, contoursParticle, -1, Scalar(255, 0, 255), 2);
//				/*
//				 if (!(particleSize < 10)) {
//				 putText(output_image, "WP:" + to_string(particleSize), Point(0, output_image.rows / 2 - 30), 1, 2, Scalar(0, 0, 255), 2, 8);
//				 putText(imgParticle, "WP:" + to_string(particleSize), Point(0, imgParticle.rows / 2), 1, 2, Scalar(0, 0, 255), 2, 8);
//				 namedWindow("ImgParticle", WINDOW_NORMAL);
//				 imshow("ImgParticle", imgParticle);
//
//				 namedWindow("imgDebug", WINDOW_NORMAL);
//				 imshow("imgDebug", imgDebug(Range(0, crop_region3.height), Range(0, width)));
//
//				 waitKey();
//				 } else {
//				 putText(output_image, "WP:" + to_string(particleSize), Point(0, output_image.rows / 2 - 30), 1, 2, Scalar(0, 255, 0), 2, 8);
//				 }
//				 */
//				if (!(particleSize < 150)) {
//					putText(imgParticle, "WP:" + to_string(particleSize), Point(0, output_image.rows / 2 - 30), 1, 2, Scalar(0, 0, 255), 2, 8);
//				} else {
//					putText(imgParticle, "WP:" + to_string(particleSize), Point(0, output_image.rows / 2 - 30), 1, 2, Scalar(0, 255, 0), 2, 8);
//				}
//
//				return imgParticle;
//			}  // widthParticle_Input
//
////			int particleSize = 0;
			//-------------------------------------------------------------------------------------------------------------------------//

//			if (abs(get->width_ref - width) <= get->width_var && (width_x > 5 && (roi_w - width_x1 > 5)) && height > (get->roi[0].height * 0.3) && (height > (crop_region1.height - 15)) && (particleSize < 150)) {
			if (abs(get->width_ref - width) <= get->width_var && (width_x > 5 && (roi_w - width_x1 > 5)) && height > (get->roi[0].height * 0.3) && (height > (crop_region1.height - 15))) {
				isFailed[0] = false;
				width_color = Scalar(0, 255, 0);
				//       cout << "Width Passed" << endl;
			}

			get->width_result = width;
			//   rectangle(crop_input1, bound_area, width_color, 2);
			for (int j = 0; j < 4; j++) {
				line(crop_input1, rect_points[j], rect_points[(j + 1) % 4], width_color, 2);
			}

			crop_input1.copyTo(output_image(crop_region1));
			if (get->width_check || get->debug) {
				putText(output_image, "W:" + to_string(width), Point(0, output_image.rows / 2 - 30), 1, 2, width_color, 2, 8);
			}
		} else {
			putText(output_image, "W: Fail", Point(0, output_image.rows / 2 - 30), 1, 2, Scalar(0, 0, 255), 2, 8);
			isFailed[0] = true;
		}
	} else {
		putText(output_image, "No PCT", Point(0, output_image.rows / 2 - 30), 1, 2, Scalar(0, 0, 255), 2, 8);
		isFailed[0] = true;
	}

	if (wander_refP[0].x != 0) {
		std::sort(wander_refP.begin(), wander_refP.end(), xsort_a);
		//		cout << "wander_refP Starting   -----  " << wander_refP.front() << endl;
		//		cout << "wander_refP Ending   -----  " << wander_refP.back() << endl;
		//		cout << "First wander_refP 1----------------  " << wander_refP[0]<< endl;
		//		cout << "Second wander_refP 2----------------  " << wander_refP[1]<< endl;
		//		cout << "Third wander_refP 3----------------  " << wander_refP[2]<< endl;
		//		cout << "Fourth wander_refP 4----------------  " << wander_refP[3]<< endl;

		//    angle_pos_rslt = int( (wander_refP[0].x + wander_refP[1].x)/2);

		if (wander_refP[1].y > wander_refP[0].y)
			angle_pos_rslt = int((wander_refP[1].x));
		else
			angle_pos_rslt = int((wander_refP[0].x));
	} else {
		angle_pos_rslt = get->roi[1].x - get->roi[0].x - 10;
	}

	// cout << "Counter value  :" << counter << endl;
	if (counter == 0) {
		result = "dontlog";
		return output_image;
	}

	//	cout << "angle_pos_rslt -----  " << angle_pos_rslt << endl;

	// cv::Rect crop_region3_angle((get->roi[0].x + angle_pos_rslt + 10), get->roi[1].y, get->roi[1].width, get->roi[1].height); //13

	// Added extra 15 pixels from initial wander to Calib 26jul2023
	cv::Rect crop_region3_angle((get->roi[0].x + angle_pos_rslt + 15), get->roi[1].y, get->roi[1].width, get->roi[1].height);
	Mat input;
	Mat input_angle;
	try {
		input = master(crop_region3_angle);
		input_angle = master(crop_region3_angle);  // Wander and angle
	} catch (...) {
		putText(master, "ROI Error", Point(0, master.rows / 2 - 30), 1, 2, Scalar(0, 0, 255), 2, 8);
		return master;
	}
	// cv::Rect crop_region2(get->roi[1].x, get->roi[1].y, get->roi[1].width, get->roi[1].height); //roi-1 - Wander, angle

	// changed from crop_region2 to crop_region3_angle - For Black PCT Wander Detection //Wander and angle

	if (get->img_display == 4) {
		output_image = input.clone();
		return output_image;
	}  // wander_Input

	// Mat sobelxy1;
	//	cout << "Height Value  :" << height << endl;
	//	cout << "ROI Height Value  :" << (get->roi[0].height * 0.7) << endl;

	//  if height is passed check the wander and angle   //height > (get->roi[0].height * 0.7)

	if (height > (get->roi[0].height * 0.7)) {
		//		if (get->algo == 2) //3rd algorithm
		if (true) {
			bool white = false;
			bool multi_color = false;
			bool black = false;
			int black_reverse = 1;

			if (get->algo == 0)  // To check white color_PCT
					{
				white = true;
			}
			if (get->algo == 1)  // To check multi color_PCT
					{
				multi_color = true;
			}
			if (get->algo == 2)  // To check black color_PCT
					{
				black = true;
				black_reverse = -1;
			}

			int diff_value = 255, max_diff_val = 0, count_diff = 0, cont_cnt = 0;
			bool below_check = false;
			bool above_check = false;
			vector<int> repeat;
			bool count_status = true;
			img = input.clone();
			Mat img_angle = input_angle.clone();
			Mat img_black, black_o;

//			namedWindow("img_angle", cv::WINDOW_NORMAL);
//			imshow("img_angle", img_angle);

			cvtColor(img_angle, img_angle, CV_BGR2GRAY);
			cvtColor(img, img, CV_BGR2GRAY);

			Scalar angle_color = Scalar(0, 0, 255);
			Scalar wander_color = Scalar(0, 0, 255);

			Mat a_check, a_check_b, a_check_b1;
			Mat match_temp = Mat::zeros(tmp_gray1.size(), CV_8UC1);
			Mat wander_rect = Mat::zeros(img.size(), CV_8UC1);

			int match_index = 0;
			Mat roi;
			vector<int> graph(img.rows);
			for (int c = 0; c < img.rows - 10; c++) {
				if (white) {
					roi = img(Rect(0, c, img.cols, 4)); // 5 //Windows size of 5px// 4 by thirisha as 5
					graph[c] = int(mean(roi)[0]);
				} else if (black) {
					roi = img(Rect(0, c, img.cols, 4)); // 5 //Windows size of 5px// 4 by thirisha as 5
					graph[c] = int(mean(roi)[0]);
				} else if (multi_color) {
					cvtColor(input, img_black, COLOR_BGR2HSV); // COLOR_BGR2HSV_FULL
					// inRange(img_black, Scalar(0,0,0), Scalar(255,100,160),black_o);
					inRange(img_black, Scalar(0, 0, 0), Scalar(get->Hue_value, get->Saturation_value, get->Luminance_value), black_o);  // 180
					roi = black_o(Rect(0, c, black_o.cols, 4)); // 5 //Windows size of 5px
					int sum = cv::sum(roi)[0];
					graph[c] = sum / (3 * 255);
				}
				//	mean_peak = graph[c - 10];
			}

////			// ---- SMOOTH THE GRAPH TO REMOVE NOISE ----
//			for (int i = 2; i < img.rows - 2; i++) {
//			    graph[i] = (graph[i-2] + graph[i-1] + graph[i] + graph[i+1] + graph[i+2]) / 5;
//			}
//// BY thirisha

			if (get->img_display == 5) {
				output_image = img_black.clone();
				return output_image;
			}

			if (get->img_display == 6) {
				output_image = black_o.clone();
				return output_image;
			}

			Mat mgraph = Mat::zeros(img.rows, 255, CV_8UC3);
			int mean_peak;
			float mean_peak1;
			float mean_peak2;
			mean_peak1 = *max_element((graph.begin()), graph.end());
			mean_peak2 = *max_element((graph.end() - 30), graph.end());
			//		  cout << " mean_peak1      =" << mean_peak1 << endl;
			//		  cout << " mean_peak2      =" << mean_peak2 << endl;

			mean_peak = int((mean_peak1 + mean_peak2) / 2); // Avg of mean_peak1 & 2 value.
			// Mat mgraph(  src.rows+10, 260, CV_8UC1);
			int count_size = graph.size() - 10; // 11 is the mean value from bottom of image
			int local_peak;
			for (int i = count_size; i > 0; i--) {
				local_peak = graph[i];
				//			  cout<<"IDX = "<<i<<" :mean Peak  :"<<mean_peak<<" : count Peak  :"<<local_peak<<endl;

				if (white)  // Wander local value for white_PCT
				{
					//		        if (local_peak > 0 && local_peak < 70 )	//black cigar - (mean_peak -local_peak) < get->wander_noise_reduction //abs(local_peak - mean_peak) >  get->wander_noise_reduction + 2) // 20 is the difference b/w mean value and max first value (rod and filter difference)
					//				 {
					//					cout << "white_PCT match_index = " << i << ", count Peak    :"<<local_peak<<endl;
					//					img_angle(Rect(0, i - 2, img_angle.cols, 2)).copyTo(a_check); //5
					//					img_angle(Rect(0, i + 2, img_angle.cols, 7)).copyTo(a_check_b); //5
					//					match_index = i;
					//					break;
					//				 } else
					if (local_peak > 0 && local_peak > (mean_peak)) // black cigar - (mean_peak -local_peak) < get->wander_noise_reduction //abs(local_peak - mean_peak) >  get->wander_noise_reduction + 2) // 20 is the difference b/w mean value and max first value (rod and filter difference)
							{
						//			cout << "else white_PCT match_index = " << i <<", count Peak   = "<<local_peak<<endl;
						img_angle(Rect(0, i - 2, img_angle.cols, 2)).copyTo(a_check);    // 5
						img_angle(Rect(0, i + 2, img_angle.cols, 7)).copyTo(a_check_b);  // 5
						match_index = i;
						break;
					}
				} else if (black)  // Wander local value for black_PCT
				{
					if (local_peak > 0 && (mean_peak - local_peak) > 30) // 35  //black cigar - (mean_peak -local_peak) < get->wander_noise_reduction //abs(local_peak - mean_peak) >  get->wander_noise_reduction + 2) // 20 is the difference b/w mean value and max first value (rod and filter difference)
							//				  if (local_peak > 0 && local_peak < (mean_peak - 25))
							{
						//			cout << "black_PCT match_index = " << i << ", count Peak  :"<<local_peak<<endl;
						img_angle(Rect(0, i - 2, img_angle.cols, 2)).copyTo(a_check);     // 5
						img_angle(Rect(0, i + 10, img_angle.cols, 5)).copyTo(a_check_b);  // 5
						match_index = i;
						break;
					}
					//			     cout<<"--- end---"<<endl;
				} else if (multi_color) // Wander local value for multi_color_PCT
				{
					if (local_peak > 0 && local_peak < (mean_peak2 - 15)) // black cigar - (mean_peak -local_peak) < get->wander_noise_reduction //abs(local_peak - mean_peak) >  get->wander_noise_reduction + 2) // 20 is the difference b/w mean value and max first value (rod and filter difference)
							{
						//		   cout << "multi_color_PCT match_index = " << i << ", count Peak  :"<<local_peak<<endl;
						img_angle(Rect(0, i - 2, img_angle.cols, 2)).copyTo(a_check);    // 5
						img_angle(Rect(0, i + 2, img_angle.cols, 7)).copyTo(a_check_b);  // 5
						match_index = i;
						break;
					}
				}
				//      if (local_peak > 50 && local_peak > mean_peak+14)
				//		{
				//		  src(Rect (0,i-5, src.cols,5)).copyTo(a_check);
				//		  circle(src, Point(50, i),5,Scalar(0,0,255));
				//		  break;
				//		 }
			}
			//		  cout<<"match_index = "<<match_index<<endl;

			int j = 0;
			// this is to avoid the cigar curvature at the start and end (moving 2 pixel above)
			if (match_index > 4) {
				for (int i = 0; i < a_check.cols; i++) {
					if (i < 4) {
						j = 2; // shifting 2 pixel above the index at start and end of the cigar
					} else if (i >= (a_check.cols - 4)) {
						j = 2;
					} else
						j = 0;
					Mat local;
					img_angle(Rect(i, match_index - 2 - j, 1, a_check.rows)).copyTo(local);  // 5
					local.col(0).copyTo(a_check.col(i));
				}
			}
			// img_angle(Rect(0, match_index - 3 -1, img_angle.cols, 3)).copyTo(a_check); //5

			//			string filelog;
			//			filelog = to_string(inc) + "," + to_string(local_peak)+ ",";
			//			if (get->update_template) {
			//				cv::imwrite("/home/ubilinux/config_files/template.bmp",
			//						a_check);
			//				get->update_template = false;
			//				a_check_ref = imread("/home/ubilinux/config_files/template.bmp", 0);
			//			}
			//
			//			imshow("mean img", a_check);
			//			imshow("refimg", a_check_ref);

			////          ------------- For Debug ---------------------------------

//						for (int c = 0; c < img.rows - 1; c++)
//						{
//							line(mgraph, Point(0, c), Point(graph[c], c), Scalar(255, 0, 0),1, CV_AA);
//						}
//						line(mgraph, Point(0, match_index), Point(120, match_index), Scalar(0, 0, 255), 1, CV_AA);
//						line(mgraph, Point(local_peak, 0), Point(local_peak, mgraph.rows), Scalar(0, 0, 255), 1, CV_AA);
//						namedWindow("mgraph", cv::WINDOW_NORMAL);
//						imshow("mgraph", mgraph);
			//
			////          ------------- For Debug ---------------------------------

			vector<int> graph1(a_check.cols);
			vector<int> graph1_ref(a_check.cols);
			vector<int> graph2_ref(a_check.cols);

			//		cout << "difference :" << endl;
			//		imshow("difference", a_check);
			// waitKey(0);
			//		cout<<"a_check.row() = "<<a_check.rows<<endl;
			//		for (int c = 0; c < a_check.cols - 10; c++)
			//		 {
			//		   Mat roi = a_check_b(Rect(c, 0, 10, a_check.rows));
			//		   graph1_ref[c] = int(mean(roi)[0]); //1
			//		 }
			//		int middle = (graph1_ref.size()/2)-3;
			//		for (int i=1; i< middle;i++)
			//		 {
			//			graph1_ref[middle+i] = graph1_ref[middle]-(i*1.75);
			//			graph1_ref[middle-i] = graph1_ref[middle]-(i*1.25);
			//		}
			//		cout << "Below Originaal :";

			for (int c = 0; c < a_check.cols - 3; c++) {
				Mat roi = a_check_b(Rect(c, 0, 3, a_check_b.rows));
				graph1_ref[c] = int(mean(roi)[0]);  // 1
				//			roi = a_check_b1(Rect(c, 0, 3, a_check_b1.rows));
				//			graph2_ref[c] = int(mean(roi)[0]); //1
				//			cout<<graph1_ref[c]<<",";
			}
			//		cout << endl;
			vector<int> graph1_orign = graph1_ref;

			//		int max_value;
			//		int index;
			//		//int max_value = *max_element(graph1_ref.begin(), graph1_ref.end());
			//      int search_loc = graph1_ref.size()*0.4;
			//      cout<<"search Location Size  :"<<search_loc<<endl;
			//		auto it = std::max_element(graph1_ref.begin(), graph1_ref.begin()+search_loc);
			//
			//     if(it != graph1_ref.end())
			//	    {
			//	      // Get the distance of iterator from the beginning of vector
			//	      index = std::distance(graph1_ref.begin(), it);
			////      std::cout<<"Index of Maximum Value: "<< index << std::endl;
			////      std::cout<<"Maximum Value: "<<*it << std::endl;
			//	      max_value = *it;
			//	   }

			////Curve correction
			//	  for (int i=0; i< graph1_ref.size()-1;i++)
			//		{
			//		if (i <= index)
			// 		 {
			//			if (graph1_ref[i+1] > (graph1_ref[i] + 4) )
			//				graph1_ref[i+1] = graph1_ref[i] +1;
			//		}
			//		else
			//		{
			//			if (graph1_ref[i+1] + 1 >= graph1_ref[i] )
			//			 {
			// 			   graph1_ref[i+1] = graph1_ref[i] -1;
			//		   	}
			//		}
			//	}

			//		 graph1_ref= graph_global;

			repeat.clear();
			int l = 0;
			cout <<get->min_diff_angle<<endl;
			cout <<diff_value<<endl;
			for (int c = 0; c < a_check.cols - 5; c++) {
//			for (int c = 5; c < a_check.cols - 5; c++) {
				int temp = 0;
				Mat roi = a_check(Rect(c, 0, 3, a_check.rows));  // 3
				graph1[c] = int(mean(roi)[0]);                   // 1
				//			roi = a_check_b(Rect(c, 0, 10, a_check.rows));
				//			graph1_ref[c] = int(mean(roi)[0]); //1

				//			cout<<graph1[c] - graph_global[c]<<endl;
				max_diff_val = black_reverse * (graph1[c] - graph_global[c]);
				//			max_diff_val = graph1[c] - graph_global[c];

				cout << "," << max_diff_val;

				//			if (c < 10 )
				//				temp  = 2 ;
				//			else
				//				temp =0;
				//	        if( max_diff_val > (get->bottom_line_cap - temp))

				if (max_diff_val < get->min_diff_angle)  // 16 with new algo
						{
					count_diff++;
					cont_cnt++;
					//				cout <<" cont_cnt = " << cont_cnt << endl;
					l++;
					// to check for 3 repeat, if 3 continuous repeat is equal to 2 make it as fail //comnsidered total 7 pixel ex (1,1,1,0,1,1,1)
					if (l == 3) {
						repeat.push_back(cont_cnt);
						l = 0;
					}
				} else if (cont_cnt < 5)  // reset if cnt didnt reaches 6
						{
					cont_cnt = 0;
					l = 0;
				}

				//	filelog = filelog + to_string(max_diff_val) + ",";

				if (max_diff_val < diff_value)
					diff_value = max_diff_val;

				//		  cout<<"Before Below check graph_global[c] - graph1_ref[c] = "<<graph_global[c] - graph1_ref[c]<<endl;
				// Check for character at bottom----------
				if ((graph_global[c] - graph1_ref[c]) > 20) { // if bottom diff value is going down make fail
					below_check = true;
								 cout << "Below Check failed = " <<graph_global[c] - graph1_ref[c]<< endl;
				}
			}

			//   		cout << "diff_val = " << diff_value << "   , cont_cnt = " << cont_cnt << endl;
			//		filelog = filelog + to_string(diff_value) + "   ,   " + to_string(count_diff);

			Mat mgraph1 = Mat::zeros(255, a_check.cols, CV_8UC3);
			//		cout << "Graph _ global :";
			int l_calib = 0;
			for (int c = 0; c < a_check.cols - 1; c++) {
				////------------- For Debug ---------------------------------
//				          line(mgraph1, Point(c, 0), Point(c, graph1[c]),	Scalar(255, 0, 0), 1, CV_AA);
//				            circle(mgraph1, Point(c, graph1[c]), 2, Scalar(255, 0, 0), -1);
//				            circle(mgraph1, Point(c, graph_global[c]), 1, Scalar(0, 255, 255), -1);
//							circle(mgraph1, Point(c, graph1_ref[c]), 1, Scalar(0, 255, 0),-1);
//				    		circle(mgraph1, Point(c, graph_global_r[c]), 1,	Scalar(0, 0, 255), -1);
//				    		namedWindow("mgraph1", cv::WINDOW_NORMAL);
//				    		imshow("mgraph1",mgraph1);

				////------------- For Debug ---------------------------------

				if (!black) {
					if (graph1_orign[c] <= (graph_global[c]) && abs(match_index - get->wander_ref) < get->wander_var && count_diff == 0 && cont_cnt == 0) {
						if (calib < 100 && graph_global[c] >= 67)  // 100
								{
							if ((graph_global[c] - graph1_orign[c]) < 3)
								graph_global[c] = graph1_orign[c] - 2;
							l_calib++;
						}
					}
				}
			}

			if (l_calib > 0)
				calib++;

			float max_angle = 0;
			Mat a_mat;
			int wander_pos;
			cv::Rect a_rect;

			if (get->img_display == 7) {
				output_image = mgraph1.clone();
				return output_image;
			}  // Wander_Threshold

			wander_pos = match_index;
			avg_wander_pos.push_back(wander_pos);

			//Avg and update the ref position when update template pressed
			if (avg_wander_pos.size() >= 10) {
				int sum = accumulate(avg_wander_pos.begin(), avg_wander_pos.end(), 0);
				get->wander_result = int(sum / avg_wander_pos.size());
				avg_wander_pos.clear();
			}

			// get->wander_result = wander_pos;

			vector<vector<Point>> final_res;
			vector<Vec4i> hierarchy_final_res;
			RotatedRect minRect_res;
			float angle = 45.0;
			angle = max_angle;

			std::cout << "Wander Position = " << wander_pos << std::endl;
			cout << "repeat count  = " << repeat.size() << endl;
			std::cout << "angle    = " << angle << std::endl;

			// cont_cnt <=4 means if it 5 count(0.5mm), make it fail
			// repeat size() >= 2 means if fail check is discontinuous with more than or equal to two with cont-cnt =3, make it fail
			// below_check - bwlow wander detection line if any dark particle amke it fial

			//To remove tobacco under the wander point
			if (white && below_check) {
				Mat temp;

				threshold(a_check_b, temp, 80, 255, 1);

				int count = countNonZero(temp);

				if (count > 9)
					below_check = false;

//				namedWindow("a_check_b", cv::WINDOW_NORMAL);
//				imshow("a_check_b", temp);
//
//				namedWindow("a_check_b_OG", cv::WINDOW_NORMAL);
//				imshow("a_check_b_OG", a_check_b);
			}
			if (white && !above_check) {
				Mat temp;

				threshold(a_check, temp, 80, 255, 1);

				int count = countNonZero(temp);

				if (count < 9)
					above_check = true;

//				namedWindow("a_check", cv::WINDOW_NORMAL);
//				imshow("a_check", temp);
//
//				namedWindow("a_check_OG", cv::WINDOW_NORMAL);
//				imshow("a_check_OG", a_check);

			}

			if (cont_cnt <= 4 && diff_value > get->least_diff_angle && repeat.size() < 2 && !below_check && above_check) { // Condition to check angle
				isFailed[1] = false;
				angle = cont_cnt;
				angle_color = Scalar(0, 255, 0);
				cout << "Entering to the angle pass.. = " << diff_value << " , " << angle << " ," << repeat.size() << " , " << below_check << endl;
			} else {
				angle = cont_cnt;  // 999 ;//999
				cout << "Entering to the angle fail.. = " << diff_value << " , " << angle << " ," << repeat.size() << " , " << below_check << endl;
				status = true;
			}

			if (multi_color) {
				isFailed[1] = false;
				angle = cont_cnt;
				angle_color = Scalar(0, 255, 0);
			}

			if (abs(wander_pos - get->wander_ref) < get->wander_var) { // Condition to check Wander
				isFailed[2] = false;
				wander_color = Scalar(0, 255, 0);
				//	cout << "Entering to the wander pass = "<<abs(wander_pos - get->wander_ref)<<endl;
			} else {
				//	cout << "Entering to the wander fail = "<<abs(wander_pos - get->wander_ref)<<endl;

				status = true;
			}

			// For angle check
			cout << "angle_wander value ------" << abs(get->wander_ref - wander_pos) - get->wander_var << endl;

			if ((abs(get->wander_ref - wander_pos) - get->wander_var) > 30) // Condition to check angle_wander
					{
				cout << "Entering to the angle_wander fail = " << abs(get->wander_ref - wander_pos) - get->wander_var << endl;
				isFailed[1] = true;
				angle = 45;
			}

			if (even_odd_image) {
				wander_error_even = get->wander_ref - wander_pos;
			} else {
				wander_error_odd = get->wander_ref - wander_pos;
			}
//			cv::Mat angleDraw = output_image(crop_region3_angle);
			line(output_image(crop_region3_angle), Point(0, get->wander_ref - get->wander_var), Point(input_angle.cols, get->wander_ref - get->wander_var), Scalar(0, 255, 0), 2, cv::LINE_8);
			line(output_image(crop_region3_angle), Point(0, get->wander_ref + get->wander_var), Point(input_angle.cols, get->wander_ref + get->wander_var), Scalar(0, 255, 0), 2, cv::LINE_8);
			line(output_image(crop_region3_angle), Point(0, wander_pos), Point(input_angle.cols, wander_pos), angle_color, 2, cv::LINE_8);
			circle(output_image(crop_region3_angle), Point(input_angle.cols / 2, wander_pos), 10, wander_color, -1, cv::LINE_8);

			int decimalPlaces1 = 2;
			std::ostringstream stream1;
			stream1 << std::fixed << std::setprecision(decimalPlaces1) << angle;
			std::string angle_result = stream1.str();
//			input_angle.copyTo(output_image(crop_region3_angle));

//			if (get->angle_check == 0) {
//				angle_color = Scalar(0, 255, 0);
//			}
//
//			if (get->wander_check == 0) {
//				wander_color = Scalar(0, 255, 0);  // wander
//			}

			if (!isFailed[1]) {
				angle_color = Scalar(0, 255, 0);
			}

			if (!isFailed[2]) {
				wander_color = Scalar(0, 255, 0);  // wander
			}

			if (get->angle_check || get->debug) {
				putText(output_image, "A:" + to_string(diff_value) + "," + to_string(int(angle)) + "," + to_string(repeat.size()) + "," + to_string(below_check) + "," + to_string(above_check), Point(0, 30 + output_image.rows / 2), 1, 2, angle_color, 2, 8);
			}
			//		putText(output_image, "A:" + to_string(diff_value) + "," + angle_result + ","
			//					+ to_string(repeat.size()) + "," + to_string(below_check), Point(0, 30 + output_image.rows / 2), 1, 2, angle_color, 2,	8);
			if (get->wander_check || get->debug) {
				putText(output_image, "Wand: " + to_string(wander_pos), Point(0, output_image.rows / 2), 1, 2, wander_color, 2, 8);
			}
			//		if ( get->wander_post_reduction  == 1)
			//		 {
			//			imshow("result_out", output_image);
			//			waitKey(0);
			//		  }
		}

	}  // if height is passed check the wander and angle

	//---------------Start--------------Color_Check---------------------------------//

	cv::Rect crop_region3(get->roi[2].x, get->roi[2].y, get->roi[2].width, get->roi[2].height);  // roi-2
	Mat color_check;
	try {
		color_check = input_image(crop_region3);                  // color_check
	} catch (...) {
		putText(master, "ROI Error", Point(0, master.rows / 2 - 30), 1, 2, Scalar(0, 0, 255), 2, 8);
		return master;
	}

	Mat gray_color, thresh_check;
	vector<vector<Point>> color_contours;
	vector<Vec4i> color_hierarchy;
	int Color_area = 0;
	cvtColor(color_check, gray_color, CV_BGR2GRAY);

	if (get->check_for == 0)  // Brown
			{
		threshold(gray_color, thresh_check, get->flagging_thresh_value, 255, THRESH_BINARY);
	} else {
		threshold(gray_color, thresh_check, get->flagging_thresh_value, 255, THRESH_BINARY_INV);
	}

	Mat Result_img = Mat::zeros(Size(color_check.cols, color_check.rows),
	CV_8UC1);
	Result_img.setTo(cv::Scalar(255, 255, 255));

	/*CV_EXPORTS_W void rectangle(InputOutputArray img, Point pt1, Point pt2,
	 const Scalar& color, int thickness = 1,
	 int lineType = LINE_8, int shift = 0);*/

	rectangle(Result_img, Point((get->roi[3].x - get->roi[2].x), get->roi[3].y - get->roi[2].y), Point((get->roi[3].x - get->roi[2].x) + get->roi[3].width, (get->roi[3].y - get->roi[2].y) + get->roi[3].height), Scalar(0), CV_FILLED);
	bitwise_and(Result_img, thresh_check, thresh_check);

	if (get->img_display == 1) {
		output_image = thresh_check.clone();
		return output_image;
	}  // Color_check

	findContours(thresh_check, color_contours, color_hierarchy, CV_RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
	Scalar Top_color = Scalar(0, 0, 255);
	isFailed[3] = false;
	Top_color = Scalar(0, 255, 0);
	for (int i = 0; i < color_contours.size(); i++) {
		Color_area = contourArea(color_contours[i], false);
		if (Color_area > get->flagging_area) {
			isFailed[3] = true;
			Top_color = Scalar(0, 0, 255);
			//			cout << "Failed" << endl;
			break;
		}
	}

	if (get->flag_check || get->debug) {
		if (isFailed[3]) {
			putText(output_image, "Flg:" + to_string(Color_area), Point(0, output_image.rows / 2 - 60), 1, 2, Scalar(0, 0, 255), 2, 8);
		} else {
			putText(output_image, "Flg:" + to_string(Color_area), Point(0, output_image.rows / 2 - 60), 1, 2, Scalar(0, 255, 0), 2, 8);
		}
	}
	//-----------------------------Color_Check----------------Ended-----------------//

	color = cvScalar(0, 255, 0);
	//	cout << "Enabled condition :" << get->width_check << "," << get->angle_check<< "," << get->wander_check << "," << get->flag_check << endl;
	if (get->debug) {
		if ((isFailed[0] && !get->width_check) || (isFailed[1] && !get->angle_check) || (isFailed[2] && !get->wander_check) || (isFailed[3] && !get->flag_check)) {
			write_string = "d_";
		} else {
			write_string = "";
		}
	} else {
		write_string = "";
	}

	if (get->width_check == 0) {
		isFailed[0] = false;  // width_check
	}
	if (get->angle_check == 0) {
		isFailed[1] = false;  // angle
	}
	if (get->wander_check == 0) {
		isFailed[2] = false;  // wander
	}
	if (get->flag_check == 0) {
		isFailed[3] = false;  // color_check
	}
	//	if (get->creese_check == 0)
	//	{
	//		isFailed[4] = false; //creese_check
	//	}

	// isFailed[4] = false;

	if ((isFailed[0] || isFailed[1] || isFailed[2] || isFailed[3])) {
		result_string = "FAIL";
		//   write_string = "Passed";
		color = Scalar(0, 0, 255);
		write_string += "Failed";
		get->no_of_fail++;
		//	cout << "Failed cases :" << isFailed[0] << ";" << isFailed[1] << ";"<< isFailed[2] << ";" << isFailed[3] << ";" << isFailed[4]<< endl;

		if (isFailed[0])
			width_counter++;
		if (isFailed[1])
			angle_counter++;
		if (isFailed[2])
			wander_counter++;
		if (isFailed[3])
			color_counter++;
		//	if (isFailed[4])
		//	   creese_counter++;
		// getchar();
	} else {
		result_string = "PASS";
		color = Scalar(0, 255, 0);
		write_string += "Passed";
		get->no_of_pass++;
	}

	cout << "Write_string ------------- " << write_string << endl;
	std::string P_total_result = "P:" + to_string(get->no_of_pass);
	std::string F_total_result = "F:" + to_string(get->no_of_fail);
	double Total_val = get->no_of_pass + get->no_of_fail;
	double Fail_val = get->no_of_fail;
	float Total = (Fail_val / Total_val) * 100;
	//	cout << "total value  = " << Total << endl;

	int decimalPlaces = 2;
	std::ostringstream stream;
	stream << std::fixed << std::setprecision(decimalPlaces) << Total;
	std::string F_per_result = "T_F%:" + stream.str() + "%";
	std::string T_F = stream.str() + "%";

	//	cout << "total percentage  = " << F_per_result << endl;
	//	cout << "total value  = " << fixed << setprecision(2) << Total << endl;
	if (get->print_counter) {
		cv::putText(output_image, result_string, cvPoint(10, 30), 2, 1, color, 2, CV_AA);                       // FONT_HERSHEY_COMPLEX_SMALL
		cv::putText(output_image, "W:" + to_string(width_counter), cvPoint(10, 60), 2, 1, color, 2, CV_AA); // FONT_HERSHEY_COMPLEX_SMALL
		cv::putText(output_image, "A:" + to_string(angle_counter), cvPoint(10, 90), 2, 1, color, 2, CV_AA); // FONT_HERSHEY_COMPLEX_SMALL
		cv::putText(output_image, "WD:" + to_string(wander_counter), cvPoint(10, 120), 2, 1, color, 2, CV_AA); // FONT_HERSHEY_COMPLEX_SMALL
		cv::putText(output_image, "F:" + to_string(color_counter), cvPoint(10, 150), 2, 1, color, 2, CV_AA); // FONT_HERSHEY_COMPLEX_SMALL

		// cv::putText(output_image, "C:" + to_string (creese_counter), cvPoint(10,180), 2, 1 , color, 2, CV_AA);//FONT_HERSHEY_COMPLEX_SMALL
		cv::putText(output_image, P_total_result, cvPoint(0, output_image.rows - 80), 2, 1, color, 2, CV_AA);
		cv::putText(output_image, F_per_result, cvPoint(0, output_image.rows - 50), 2, 1, color, 2, CV_AA);
		cv::putText(output_image, F_total_result, cvPoint(0, output_image.rows - 20), 2, 1, color, 2, CV_AA);
	}

	int time = 100;
	string temp = "Count";
	auto t2 = std::chrono::high_resolution_clock::now();
//    report = "T:" + to_string(get->no_of_pass + get->no_of_fail) + ":F:" + to_string(get->no_of_fail) + ":W:" + to_string(width_counter) + ":A:" + to_string(angle_counter) + ":WD:" + to_string(wander_counter) + ":FG:" + to_string(color_counter) + ":T_F%:" + T_F;
//
//    result_out = "T: " + to_string(get->no_of_pass + get->no_of_fail) + ",P: " + to_string(get->no_of_pass) + ",F: " + to_string(get->no_of_fail) + ",W: " + to_string(width_counter) + ",A: " + to_string(angle_counter) + ",WD: " + to_string(wander_counter) + ",FG: " + to_string(color_counter) + ",T_F% : " + T_F;
	report = to_string(get->no_of_pass + get->no_of_fail) + "\t" + to_string(get->no_of_fail) + "\t" + to_string(width_counter) + "\t" + to_string(angle_counter) + "\t" + to_string(wander_counter) + "\t" + to_string(color_counter) + "\t" + T_F + "\t" + to_string(wander_error_even) + "\t" + to_string(wander_error_odd);

	result_out = to_string(get->no_of_pass + get->no_of_fail) + "," + to_string(get->no_of_pass) + "," + to_string(get->no_of_fail) + "," + to_string(width_counter) + "," + to_string(angle_counter) + "," + to_string(wander_counter) + "," + to_string(color_counter) + "," + T_F;

	std::cout << "result_out  = " << result_out << std::endl;
	/* Getting number of milliseconds as an integer. */
	auto ms_int = std::chrono::duration_cast<std::chrono::microseconds>(t2 - t1);
	std::cout << "Algo Time  :" << ms_int.count() << "us\n";

	auto cycle_end = std::chrono::high_resolution_clock::now();
	// double process_time = (double (cycle_end - cycle_start)) / CLOCKS_PER_SEC;
	auto process_time = std::chrono::duration_cast<std::chrono::nanoseconds>(cycle_end - cycle_start).count() / 1000000;
	std::cout << "Process Time  :" << to_string(process_time) << "ms\n";
	cycles = 1000 / float(process_time);
	std::cout << "Cycles:" << cycles << "Hz\n";
	get->cycle_speed = cycles * 60;  // cycle per minute

	//	if(cycles > 10.0 && cycles < 200.0){
	//	std::cout << "\n cycle speed : " << cycles;
	////	std::cout<<"\n Process start time taken\n"<<cycle_start;
	////	std::cout<<"\n Process end time taken\n"<<cycle_end;
	//
	//	std::cout << "\n Process time taken\n" << process_time;
	////	getchar();
	//	}
	cycle_start = cycle_end;
	// updating fps

#ifdef ENABLE_EXAMPLE
    int result = 0;
    cv::Mat tmp_gray;
    std::string status = "NIL";
    nuera::data_pair new_data;

    switch (get->selection) {
        default:
        case 0: {  // Streaming, without doing any processing
            result = 0;
            status = "STREAMING";
            break;
        }

        case 1: {  // Thresholding, after converting to Grayscale(from RGB)
            if (input_image.channels() == 3) {
                cv::Mat tmp_gray;
                cv::cvtColor(input_image, tmp_gray, cv::COLOR_RGB2GRAY);
                cv::threshold(tmp_gray, output_image, get->threshold_limit, 255, get->threshold_type);
            } else {
                cv::threshold(input_image, output_image, get->threshold_limit, 255, get->threshold_type);
            }
            result = countNonZero(output_image);
            status = "THRESHOLDING";
            break;
        }

        case 2: {  // Brightness factor, calculating for the selected ROI
            result = int(1000 * get_brightness(input_image, get->roi[ROI_1]));
            status = "BRIGHTNESS CHECK";
            break;
        }

        case 3: {                                                             // Drawing selected ROI's
            rectangle(output_image, get->roi[ROI_1], COLOR_BLUE, 1, CV_AA);   // drawing ROI 1
            rectangle(output_image, get->roi[ROI_2], COLOR_GREEN, 1, CV_AA);  // drawing ROI 2
            result = 0;
            status = "ROI FEEDBACK";
            break;
        }
    }

    // sending the tcp data only if there is a change in the value
    get->result = result;
    new_data.id = RESULT;
    new_data.data = std::to_string(result);
    get->tcp_data.push_back(new_data);
#ifdef ENABLE_MODBUS
    // updating ROI_1 values to PLC using MODBUS
    mb.modbus_write_register(2, result);
#endif

    // push the status for updating GUI, if there is a change in the value
    get->status = status;
    new_data.id = STATUS;
    new_data.data = status;
    get->tcp_data.push_back(new_data);
#endif
	tcp_counter++;
#ifdef ENABLE_CUSTOM_TCP
    std::string custom_tcp_data = report;
    if (custom_tcp.is_client_connected() && tcp_counter > 5) {
        custom_tcp.send_data((char *)custom_tcp_data.c_str(), strlen(custom_tcp_data.c_str()));
        tcp_counter = 0;
    }
#endif

#ifdef LOCAL_IMAGE
//	if (write_string != "Passed") {
	namedWindow("FinalOutput", WINDOW_NORMAL);
	imshow("FinalOutput", output_image);
	waitKey(5);
//	}
#endif
	// returns an image needs to displayed in the Web-GUI
	result = write_string;
	return output_image;
}

void exit_image_processing() {
	// Add required shutdown/exit sequences here

	/*********************    DO NOT MODIFY THE BELOW CONTENTS    *************************************/
#ifdef ENABLE_MODBUS
	/* close connection and free the memory */
	mb.modbus_close();
#endif

#ifdef ENABLE_CUSTOM_TCP
	custom_tcp.close_server();
	custom_tcp.close_stream();
#endif
	/**************************************************************************************************/

	return;
}

double get_brightness(const cv::Mat &frame, cv::Rect roi) {
	cv::Mat temp, color[3], lum;
	temp = frame(roi);

	cv::split(temp, color);

	color[0] = color[0] * 0.299;
	color[1] = color[1] * 0.587;
	color[2] = color[2] * 0.114;

	lum = color[0] + color[1] + color[2];

	cv::Scalar summ = cv::sum(lum);

	double brightness = summ[0] / ((pow(2, 8) - 1) * frame.rows * frame.cols) * 2;  //-- percentage conversion factor

	return brightness;
}

/* Sample function calls for Custom TCP communication

 // send TCP data
 char send_buf[200];
 fill --> send_buf
 if(custom_tcp.is_client_connected()) {
 custom_tcp.send_data(send_buf, sizeof(send_buf));
 }

 // receive TCP data
 char recv_buf[200];
 if(custom_tcp.is_client_connected()) {
 custom_tcp.recv_data(recv_buf, sizeof(recv_buf));
 }
 recv_buf --> decipher data

 */

/* Sample function calls for MODBUS communication

 // read coil
 bool read_coil;
 mb.modbus_read_coils(0, 1, &read_coil);


 // read input bits(discrete input)
 bool read_bits;
 mb.modbus_read_input_bits(0, 1, &read_bits);


 // read holding registers
 uint16_t read_holding_regs[1];
 mb.modbus_read_holding_registers(0, 1, read_holding_regs);



 // read input registers
 uint16_t read_input_regs[1];
 mb.modbus_read_input_registers(0, 1, read_input_regs);


 // write single coil
 mb.modbus_write_coil(0, true);



 // write single register
 mb.modbus_write_register(0, 123);


 // write multiple coils
 bool write_cols[4] = {true, true, true, true};
 mb.modbus_write_coils(0,4,write_cols);


 // write multiple registers
 uint16_t write_regs[4] = {123, 123, 123, 222};
 mb.modbus_write_registers(0, 4, write_regs);

 */
