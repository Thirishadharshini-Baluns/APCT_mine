/**************************************************************************************************/
/*
 * @Company     : Baluns Technologies
 * @Description : functions necessary for running the application sequence
 */
/**************************************************************************************************/
#include "application.hpp"

#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>  // std::sort
#include <atomic>
#include <cctype>
#include <chrono>
#include <csignal>
#include <cstdlib>
#include <ctime>
#include <deque>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <opencv2/opencv.hpp>
#include <opencv2/photo.hpp>
#include <sstream>
#include <string>
#include <thread>
#include <vector>

#include "application_configurations/app_config.hpp"
#include "constants.hpp"
#include "serial_communication/serial.hpp"
#include "system_configurations/globals.hpp"
#include "system_configurations/sys_config.hpp"
#include "tcp_communication/tcp_client.hpp"
#include "tcp_communication/tcp_communication.hpp"
#include "tcp_communication/tcp_stream.hpp"
#ifdef NUERA
#include "camera_streamer/camera_streamer.hpp"
#else
//#include "basler_camera/basler_camera.hpp"
#include "basler_camera/hikv_camera.hpp"
#endif

#include "image_processing/process_image.hpp"

#ifdef ENABLE_VPU_BASED_ENCODING
extern "C" {
#include "vpu_encoding/conv.h"
#include "vpu_encoding/ipu_.h"
}
#endif

int counter = 0;
int train = 0;
int iterator = 0;

time_t rawtime_d;
struct tm *timeinfo_d;
char buffer_d[80];
int date_create_counter = 0;

std::string result_path;
bool logData_Shift1 = false;
bool logData_Shift2 = false;
bool logData_Shift3 = false;
std::string result_out;
//bool imgReady = false;
std::string image_path = "";
cv::Mat global_image;
bool HB_status = false;
//bool debugStatus = false;
bool checkStatus[4];

auto begin_record = std::chrono::high_resolution_clock::now();
auto labviewDisplayLast = std::chrono::high_resolution_clock::now();
auto timerCSV_last = std::chrono::high_resolution_clock::now();
auto timerLiveCounter_last = std::chrono::high_resolution_clock::now();

std::string Good_date_path;
std::string orign_date_path;
std::string analysis_date_path;
std::string analysis_shift_path;
std::string NG_date_path;
std::string NG_shift_path;
std::string NG_shift_batch_path;
std::string debug_NG_date_path;
std::string debug_NG_shift_path;

std::string liveCounter_rm = "rm -f " + std::string(LIVE_COUNTER_PATH);

int logImgCount = 0;
bool isLogImgCont = false;
long int longlogImgCount = 0;

#define BATCH_SIZE 2000

bool isCapTimeout = true;

enum imageToDisplay {
	ODD, EVEN, BOTH
};

using namespace nuera;
using namespace std;
using namespace cv;

/*************************************************************************************************/
/**               Instantiating Class Objects and Initializing Global Variables                 **/

// Instance of Camera streamer class
#ifdef NUERA
CameraStreamer cam(CameraStreamer::PARALLEL_1);
#else
// BaslerCamera Bascam(true);
HIKVCamera Hikcam;
#endif

// Instance of Serial communication class
SerialCommunication serial;

/****************       VARIABLES TO STORE APP & SYSTEM CONFIGURATIONS            *****************/
struct camera_info cam_info;        ///< SW, HW & FW details of the Camera
struct app_configs app_parameters;  ///< APP parameters
struct sensor_config sensor_1;      ///< Sensor_1 parameters
struct sensor_config sensor_2;      ///< Sensor_2 parameters
struct ethernet_config eth0;        ///< Ethernet parameters
struct wifi_config wlan0;           ///< WiFi parameters
struct strobe_config strobe;        ///< Strobe parameters
struct tcpserver_config tcpserver;  ///< TCP parameters
struct serial_config serialcomm;    ///< Serial parameters
struct encoder_config encoder;      ///< Encoder parameters

cv::Mat tcp_image;  ///< image to display img_srvr thread
//cv::Mat dummy_white(sensor_1.image_height, sensor_1.image_width, CV_8UC3, cv::Scalar(0, 255, 0));
cv::Mat dummy_fail(sensor_1.image_height, sensor_1.image_width, CV_8UC3, cv::Scalar(255, 0, 255));
cv::Mat waitingForTrigger = cv::imread(WAITING_TRIGGER_IMAGE, cv::IMREAD_COLOR);
std::deque<cv::Mat> failq;

std::vector<cv::Mat> image2save;          ///< image to be saved support_thread
std::vector<std::string> image_name;      ///< image name support_thread
std::vector<int> tcp_data_id;             ///< id of the data data_srvr_thread
std::vector<std::string> tcp_data_value;  ///< data for data_srvr_thread
std::vector<std::string> serial_data;     ///< data for Serial communication
std::vector<std::string> send_2_plc;      ///< data for plc_srvr_thread
std::vector<error_log> err_list;          ///< list of errors
std::mutex imgSave;
std::mutex cap;                           ///< to handle camera capture calls
std::mutex app;                           ///< to handle app variable updates
std::mutex mutexGlobalImage;
std::atomic<bool> program_running { true }; ///< to handle program running status

bool cmd_thrd_running = false;            ///< to check thread running status
bool img_thrd_running = false;
bool data_thrd_running = false;
bool spt_thrd_running = false;
bool take_snapshot = false;

std::string old_msg = "NIL";  ///< to handle status msg update rate
unsigned int msg_count = 0, file_no = 1, error_catch_tried = 0;

cv::Mat train_image[3];
data_pair pair_data[TOTAL_INDICATORS];
clock_t sent_t[TOTAL_INDICATORS], status_t;

#ifdef ENABLE_VPU_BASED_ENCODING
struct Context_JPEG* cntxt_jpeg;
struct ipu_data* ipudata;
uint8_t* jpeg_buf;
unsigned int img_width = 0,  ///< to handle IPU&VPU configuration
    img_height = 0,
             img_channels = 1,
             jpeg_quality = 90;
volatile bool image_ready = false,  ///< to handle Image server state
    image_sent = true;
#else
std::mutex imgMutex;
std::mutex data_send;
std::vector<uchar> buff;
std::vector<int> params;

#endif

nuera::FileLogger status_log;  ///< File logger instance
namespace chr = std::chrono;
///< cut-shorting the namespace name
auto prev_begin = chr::high_resolution_clock::now();
std::string cmd;

bool image_Even_Odd_App = true;
std::string currentShift;

auto toggleTimerStart = std::chrono::high_resolution_clock::now();
auto toggleTimerEnd = std::chrono::high_resolution_clock::now();

std::string time_DD_MM_YYY_HH_MM_SS_MMM() {
	using namespace std::chrono;

	auto now = system_clock::now();
	auto currentTime = system_clock::to_time_t(now);
	std::tm timeinfo = *std::localtime(&currentTime);

	std::ostringstream oss;

	oss << std::put_time(&timeinfo, "%d-%m-%Y_%H:%M:%S");

	return oss.str();
}

std::string dateTime_YYYY_MM_DD_HH_MM_SS() {
	using namespace std::chrono;

	auto now = system_clock::now();
	auto currentTime = system_clock::to_time_t(now);
	std::tm timeinfo = *std::localtime(&currentTime);

	std::ostringstream oss;

	oss << std::put_time(&timeinfo, "%Y_%m_%d_%H_%M_%S");

	return oss.str();
}

std::string time_HH_MM_SS_MMM() {
	using namespace std::chrono;

	auto now = system_clock::now();
	auto currentTime = system_clock::to_time_t(now);
	std::tm timeinfo = *std::localtime(&currentTime);

	std::ostringstream oss;

	oss << std::put_time(&timeinfo, "%H_%M_%S_");
	auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
	oss << std::setfill('0') << std::setw(3) << ms.count();

	return oss.str();
}

std::string time_YYYY_MM_DD_HH_MM_SS_mmm() {
	using namespace std::chrono;

	auto now = system_clock::now();
	auto currentTime = system_clock::to_time_t(now);
	std::tm timeinfo = *std::localtime(&currentTime);

	std::ostringstream oss;

	oss << std::put_time(&timeinfo, "%Y_%m_%d_%H_%M_%S_");
	auto ms = duration_cast<milliseconds>(now.time_since_epoch()) % 1000;
	oss << std::setfill('0') << std::setw(3) << ms.count();

	return oss.str();
}

std::string DATE_YYYY_MM_DD() {
	using namespace std::chrono;

	auto now = system_clock::now();
	auto currentTime = system_clock::to_time_t(now);
	std::tm timeinfo = *std::localtime(&currentTime);

	std::ostringstream oss;

	oss << std::put_time(&timeinfo, "%Y_%m_%d");

	return oss.str();
}

std::string DATE_YYYY_MM_DD_Previous() {
	using namespace std::chrono;

	auto now = system_clock::now();
	auto currentTime = system_clock::to_time_t(now);
	std::tm timeinfo = *std::localtime(&currentTime);

	std::ostringstream oss_year;
	oss_year << std::put_time(&timeinfo, "%Y");
	int year = stoi(oss_year.str());
	oss_year.str("");

	std::ostringstream oss_month;
	oss_month << std::put_time(&timeinfo, "%m");
	int month = stoi(oss_month.str());
	oss_month.str("");

	std::ostringstream oss_date;
	oss_date << std::put_time(&timeinfo, "%d");
	int date = stoi(oss_date.str());
	oss_date.str("");

	std::vector<int> longMonths = { 1, 3, 5, 7, 8, 10, 12 };
	if (date == 1) {
		if (month == 1) {
			year--;
			month = 12;
		} else {
			month--;
		}
		if (month == 2) {
			if ((year % 4 == 0) && (year % 100 != 0)) {
				date = 29;
			} else {
				date = 28;
			}
		} else {
			auto it = std::find(longMonths.begin(), longMonths.end(), month);
			if (it != longMonths.end()) {
				date = 31;
			} else {
				date = 30;
			}
		}
	} else {
		date--;
	}

	oss_month << std::setw(2) << std::setfill('0') << month;
	oss_date << std::setw(2) << std::setfill('0') << date;

	return std::to_string(year) + "_" + oss_month.str() + "_" + oss_date.str();
}

int add15Min(int hour, int min) {
	if (min + 15 >= 60) {
		hour++;
		min = (min + 15) - 60;
	}
	min += 15;
	return hour * 100 + min;
}

int sendMail() {
	std::string email;
	std::string machinneName;

	std::ifstream fileName("/home/ubilinux/config_files/machineName.txt");
	if (fileName.is_open()) {
		if (std::getline(fileName, machinneName)) {
			// Successfully read a line from the file into 'line'.
			cout << "Sending Mail from " << machinneName << endl;
		} else {
			std::cerr << "Failed to read a line from the file." << std::endl;
			// Handle the error or consider it as the end of the file.
		}
		fileName.close();
	} else {
		std::cerr << "Failed to open the file." << std::endl;
		// Handle the error.
	}

	std::ifstream file("/home/ubilinux/config_files/reportEmailID.txt");

	if (file.is_open()) {
		if (std::getline(file, email)) {
			// Successfully read a line from the file into 'line'.
			cout << "Sending Mail to " << email << endl;
			string cmd = "mutt -s \"Report Generated - " + machinneName + "\" -a /home/ubilinux/data/result_log/data_log.csv -- " + email + ",reports@balunstech.com < /home/ubilinux/config_files/emailBody.txt";
			cout << "System:" << system(cmd.c_str()) << endl;
			cout << cmd << endl;

		} else {
			std::cerr << "Failed to read a line from the file." << std::endl;
			// Handle the error or consider it as the end of the file.
		}
		file.close();
	} else {
		std::cerr << "Failed to open the file." << std::endl;
		// Handle the error.
	}

	return 0;
}

void shiftChange(std::string shiftName) {
	app_parameters.reset_counter = true;
	app_parameters.no_of_fail = 0;
	app_parameters.no_of_pass = 0;

	std::string shiftNameForLogData;

	if (shiftName == FIRST_SHIFT_NAME)
		shiftNameForLogData = THIRD_SHIFT_NAME;
	else if (shiftName == SECOND_SHIFT_NAME)
		shiftNameForLogData = FIRST_SHIFT_NAME;
	else if (shiftName == THIRD_SHIFT_NAME)
		shiftNameForLogData = SECOND_SHIFT_NAME;

	std::string log_data = time_DD_MM_YYY_HH_MM_SS_MMM();
	log_data += "," + shiftNameForLogData;
	log_data += "," + result_out + "\n";
	std::ofstream file(DATA_LOG_PATH, std::ios_base::app);
	file << log_data;
	file.close();
	result_out = "";

	longlogImgCount = 0;
	NG_shift_path = NG_date_path + shiftName + "/";
	NG_shift_batch_path = NG_shift_path + to_string(longlogImgCount / BATCH_SIZE) + "/";
	if (app_parameters.log_img) {
		mkdir(NG_shift_path.c_str(), 0700);
		mkdir(NG_shift_batch_path.c_str(), 0700);
	}
	system(liveCounter_rm.c_str());

	analysis_shift_path = analysis_date_path + shiftName + ".csv";
	currentShift = shiftName;

	debug_NG_shift_path = debug_NG_date_path + shiftName + "/";

	if (app_parameters.debug) {
		mkdir(debug_NG_date_path.c_str(), 0700);
		mkdir(debug_NG_shift_path.c_str(), 0700);
	}
}

void writeAnalysisFile(std::string filePath) {
	std::ofstream file(filePath, std::ios::app);
	// Check if the file is opened successfully
	if (!file.is_open()) {
		std::cerr << "Error opening the file!" << std::endl;
	} else {
		std::string analysisReport = dateTime_YYYY_MM_DD_HH_MM_SS() + ',' + result_out;
		// Write the string to the file
		file << analysisReport << std::endl;
	}
	// Close the file
	file.close();
}

void writeLiveCounterFile() {
	int shiftNumber;

	if (currentShift == FIRST_SHIFT_NAME)
		shiftNumber = 1;
	else if (currentShift == SECOND_SHIFT_NAME)
		shiftNumber = 2;
	else if (currentShift == THIRD_SHIFT_NAME)
		shiftNumber = 3;

	std::string liveCounter = time_YYYY_MM_DD_HH_MM_SS_mmm() + ',' + std::to_string(shiftNumber) + ',' + result_out;
	std::ofstream file(std::string(LIVE_COUNTER_PATH).c_str(), std::ios::trunc);
	if (!file.is_open()) {
		std::cerr << "Error opening the file!" << std::endl;
	} else {
		file << liveCounter << std::endl;
	}
	file.close();
}

long int fileCount() {
	std::string command = "find " + std::string(NG_shift_path) + " -type f | wc -l";
	std::cout << "File Count Command:" << command << std::endl;
// Open a pipe to the command
	FILE *pipe = popen(command.c_str(), "r");
	if (!pipe) {
		std::cerr << "Error executing command." << std::endl;
		return 0;
	}

// Read the output of the command
	char buffer[128];
	std::string result;
	while (!feof(pipe)) {
		if (fgets(buffer, 128, pipe) != NULL)
			result += buffer;
	}

// Close the pipe
	pclose(pipe);

// Print the result
//	std::cout << "Number of files in directory and subdirectories: " << result;
	try {
		return std::stol(result);
	} catch (...) {
		return 0; // Default value if conversion fails
	}
}

void initialize_settings() {
	status_log << FileLogger::e_logType::INFO << "*****  Initializing APP  *****";
	/*************************** SIGNAL HANDLERS TO CATCH AND RE-DIRECT SYSTEM SIGNALS & OPENCV ERRORS*/
#ifdef ENABLE_SIGNAL_HANDLING
	signal(SIGHUP, exit_application);         ///< Hangup (POSIX) signal
	signal(SIGINT, exit_application);         ///< Interrupt (ANSI) signal
	signal(SIGSEGV, exit_application);         ///< Segmentation violation (ANSI) signal
	signal(SIGTERM, exit_application);         ///< Termination (ANSI) signal
	signal(SIGABRT, exit_application);         ///< Abort (ANSI) signal
	cv::redirectError(opencv_error_handler);         ///< redirecting OpenCV Exceptions
#endif
	/******************************************************************** POPULATING XML FILE CONTENTS*/
	SystemConfiguration sys_config(SYS_CONFIG);
	ApplicationConfiguration app_config(APP_CONFIG);
	/*********************************************************** CLEARING VECTORS & ALLOCATING RESERVE*/
	err_list.clear();
	err_list.reserve(10);
	image2save.reserve(10);
	image_name.reserve(10);
	/************************************************************************** INITIALIZING VARIABLES*/
#ifdef NUERA
	// initializing the IO peripherals
	catch_err(Init_IO_Peripheral(&cam_info.io_fw_version));

	// loading camera info from nuera_sysinfo
	catch_err(sys_config.read_camera_info(&cam_info));
#endif

// loading sensor configurations from XML file
	catch_err(sys_config.read_sensor_parameters(&sensor_1, &sensor_2));

// loading network configurations from XML file
	catch_err(sys_config.read_network_parameters(&eth0, &wlan0));

// loading strobe configurations from XML file
	catch_err(sys_config.read_strobe_parameters(&strobe));

// loading TCP configurations from XML file
	catch_err(sys_config.read_tcp_parameters(&tcpserver));

// loading serial configurations from XML file
	catch_err(sys_config.read_serial_parameters(&serialcomm));

// loading application configurations from XML file
	catch_err(app_config.read_app_configs());

// loading ROI info from XML file
	catch_err(app_config.read_roi_selection(app_parameters.roi, TOTAL_NO_OF_ROI));

// updating app_parameters
	catch_err(app_config.update_app_variables(&app_parameters));

// initializing image processing parameters
	catch_err(init_image_processing(&app_parameters));

	if (not waitingForTrigger.empty()) {
//		rotate(waitingForTrigger, waitingForTrigger, app_parameters.Rotate_img);
		if (app_parameters.Rotate_img % 2 == 0) {
			cv::resize(waitingForTrigger, waitingForTrigger, cv::Size(sensor_1.image_height, sensor_1.image_width));
		} else {
			cv::resize(waitingForTrigger, waitingForTrigger, cv::Size(sensor_1.image_width, sensor_1.image_height));
		}
	}

	/*************************************************************************** INITIALIZING HARDWARE*/
#ifdef NUERA
	// updating Ethernet configurations to the system
	catch_err(sys_config.configure_ethernet(&eth0));

	// updating WiFi configurations to the system
	catch_err(sys_config.configure_wifi(&wlan0));

	// updating strobe configurations to the system
	catch_err(sys_config.configure_strobe(&strobe));

	// updating sensor_1 configurations
	char snsr_config[200];
	catch_err(cam.init_device(&sensor_1, TRIGGER_TIMEOUT, V4L2_PIX_FMT_SBGGR8));
	sprintf(snsr_config, "INIT_SNSR_1: %d,%d,%d,%d,%d,%d,%.3f,%d,%.2f",
			sensor_1.enable_trigger_mode, sensor_1.image_start_x,
			sensor_1.image_start_y, sensor_1.image_width, sensor_1.image_height,
			sensor_1.enable_auto_exposure, sensor_1.exposure_time,
			sensor_1.enable_auto_again, sensor_1.again_value);
	status_log << FileLogger::e_logType::INFO << snsr_config;
#else
#ifndef NO_CAMERA
	Hikcam.openCamera(0);
	int ret = 1;
	Mat temp;
	while (ret == 1) {
		Hikcam.configureCapture(0, sensor_1.image_width, sensor_1.image_height, sensor_1.image_start_x, sensor_1.image_start_y, sensor_1.enable_auto_exposure, sensor_1.exposure_time, sensor_1.enable_white_balancing, sensor_1.high_value, sensor_1.low_value);
		Hikcam.startCapture();
		ret = Hikcam.getImage(temp);
		usleep(100000);
		std::cout << "-------Initial Settings---------\n" << ret << std::endl;
		Hikcam.stopCapture();
	}
//	cvtColor(temp, dummy_white, cv::COLOR_BayerRG2RGB);
	Hikcam.configureCapture(sensor_1.enable_trigger_mode, sensor_1.image_width, sensor_1.image_height, sensor_1.image_start_x, sensor_1.image_start_y, sensor_1.enable_auto_exposure, sensor_1.exposure_time, sensor_1.enable_white_balancing, sensor_1.high_value, sensor_1.low_value);
	Hikcam.startCapture();
#endif
#endif

	for (int i = 0; i < TOTAL_INDICATORS; i++) {
		pair_data[i] = { 0, "NULL" };
	}

	struct std::tm localTimeInfo;
	time_t currentTime = std::time(nullptr);
	localtime_r(&currentTime, &localTimeInfo);
	int hour = localTimeInfo.tm_hour;
	int min = localTimeInfo.tm_min;
	int HHMM = hour * 100 + min;

	int firstShiftStart = app_parameters.first_hour * 100 + app_parameters.first_min;
	int secondShiftStart = app_parameters.second_hour * 100 + app_parameters.second_min;
	int thirdShiftStart = app_parameters.third_hour * 100 + app_parameters.third_min;

	if ((HHMM >= 0000) && (HHMM < firstShiftStart)) {
		NG_date_path = NG_FOLDER_PATH + DATE_YYYY_MM_DD_Previous() + "/";
		Good_date_path = GOOD_FOLDER_PATH + DATE_YYYY_MM_DD_Previous() + "/";
		orign_date_path = ORIGINAL_FOLDER_PATH + DATE_YYYY_MM_DD_Previous() + "/";
		analysis_date_path = ANALYSIS_DATA_FOLDER + DATE_YYYY_MM_DD_Previous() + "/";
		debug_NG_date_path = DEBUG_NG_FOLDER_PATH + DATE_YYYY_MM_DD_Previous() + "/";
	} else {
		NG_date_path = NG_FOLDER_PATH + DATE_YYYY_MM_DD() + "/";
		Good_date_path = GOOD_FOLDER_PATH + DATE_YYYY_MM_DD() + "/";
		orign_date_path = ORIGINAL_FOLDER_PATH + DATE_YYYY_MM_DD() + "/";
		analysis_date_path = ANALYSIS_DATA_FOLDER + DATE_YYYY_MM_DD() + "/";
		debug_NG_date_path = DEBUG_NG_FOLDER_PATH + DATE_YYYY_MM_DD() + "/";
	}

	if (HHMM >= firstShiftStart && HHMM < secondShiftStart) {
		currentShift = FIRST_SHIFT_NAME;
	} else if (HHMM >= secondShiftStart && HHMM < thirdShiftStart) {
		currentShift = SECOND_SHIFT_NAME;
	} else if ((HHMM >= thirdShiftStart) || (HHMM < firstShiftStart)) {
		currentShift = THIRD_SHIFT_NAME;
	}

	NG_shift_path = NG_date_path + currentShift + "/";
	debug_NG_shift_path = debug_NG_date_path + currentShift + "/";
	analysis_shift_path = analysis_date_path + currentShift + ".csv";

	longlogImgCount = fileCount();
	std::cout << "longlogImgCounts:" << longlogImgCount << std::endl;
	std::cout << "app_parameters.debug:" << app_parameters.debug << std::endl;
	NG_shift_batch_path = NG_shift_path + to_string(longlogImgCount / BATCH_SIZE) + "/";

	if (app_parameters.log_img) {
		mkdir(NG_date_path.c_str(), 0700);
		mkdir(NG_shift_path.c_str(), 0700);
		mkdir(NG_shift_batch_path.c_str(), 0700);
	}

	if (app_parameters.log_good) {
		mkdir(Good_date_path.c_str(), 0700);
	}

	if (app_parameters.Save_Raw) {
		mkdir(Good_date_path.c_str(), 0700);
	}

	if (app_parameters.debug) {
		std::cout << "Creating debug Folder" << std::endl;
		std::cout << "debug_NG_date_path:" << debug_NG_date_path << std::endl;
		std::cout << "debug_NG_shift_path:" << debug_NG_shift_path << std::endl;
		mkdir(debug_NG_date_path.c_str(), 0700);
		mkdir(debug_NG_shift_path.c_str(), 0700);
	}

	if (app_parameters.fail_out) {
		system("touch /home/ubilinux/.digitalIO/.FAILOUT");
	} else {
		system("rm /home/ubilinux/.digitalIO/.FAILOUT");
	}

	HB_status = app_parameters.fail_out;
//	debugStatus = app_parameters.debug;
	mkdir(std::string(ANALYSIS_DATA_FOLDER).c_str(), 0700);
	mkdir(analysis_date_path.c_str(), 0700);

	/****************************************************************** UPDATING INITIALIZATION STATUS*/
	// checking for errors
	if (err_list.empty()) {
		// updating SYSTEM & USER LED status
#ifdef NUERA
			Set_SYS_R_LED_OFF();
			Set_SYS_G_LED_ON();
	#endif
		status_log << FileLogger::e_logType::INFO << "System Initialized :)";
	} else {
		for (auto const &value : err_list) {
			status_log << FileLogger::e_logType::ERROR << value.msg.c_str();
		}
	}
	/**************************************************************************************************/

}
int inc = 0;
void application(int caller_id) {
// skip APP routine if there is an error in initialization
	if (err_list.size() > 0) {
		update_status(err_list.back().msg);
		usleep(10000);
		return;
	}

	cv::Mat src_img, dst_img;
	bool captured = false;
	static bool shiftedResults = false;

	/***************************************************************************************** CAPTURE*/
	auto begin_cap = chr::high_resolution_clock::now();

	cap.lock();
#ifdef ENABLE_GRAYSCALE
	captured = cam.read_gray_img(src_img);
#else
#ifdef NUERA
	captured = cam.read_rgb_img(src_img);
#else
#ifndef NO_CAMERA
	if (app_parameters.fail_out) {
		toggleTimerEnd = std::chrono::high_resolution_clock::now();
		auto toggleTimerPast = std::chrono::duration_cast<std::chrono::milliseconds>(toggleTimerEnd - toggleTimerStart).count();
		if (toggleTimerPast > 2000) {
			toggleTimerStart = toggleTimerEnd;
			Hikcam.toggleline1();
		}
	}

	int ret = 2;

//   std::cout << "entering the capture" << std::endl;

	ret = Hikcam.getImage(src_img);
#else
	int ret = 0;

#ifdef LOCAL_IMAGE  //Check and Change in constants.hpp
	inc++;
//	inc=7;
//	std::string load_path = "/home/thirishadharshini/git_workspace_APCT/GSGV_INDIEMINT/2025_10_16/";//4500
//	std::string load_path = "/home/thirishadharshini/git_workspace_APCT/munger 40 p2c/2025_11_12/1(";//1250
	std::string load_path = "/home/thirishadharshini/git_workspace_APCT/munger 40 p2c/2025_11_17/1(";//1250
//	std::string load_path = "/home/thirishadharshini/git_workspace_APCT/ITC_Sorted/gfk_red3/good/";

	std::string path1 = load_path + to_string(inc) + ").jpg";
	if (inc == 800){
		inc = 0;
//		exit(-5);
	}
	std::cout << path1 << std::endl;
	src_img = imread(path1, 1);

	std::cout << "Src Img" << src_img.size() << std::endl;
	std::cout << "src_img.rows:" << src_img.rows << std::endl;
	std::cout << "sensor_1.image_height:" << sensor_1.image_height << std::endl;

	usleep(500000);

#endif
#endif

//  std::cout << "leaving the capture :" << ret << std::endl;

//	std::cout << "return value :" << ret << std::endl;

//Line2 => Red
	if (ret == 0) {
//    	Hikcam.toggleline2(app_parameters.output1_active_time);
#ifndef LOCAL_IMAGE

		if(Hikcam.pixelFormat == BayerGB8){
			cvtColor(src_img, src_img, cv::COLOR_BayerGB2RGB);
		}
		else if(Hikcam.pixelFormat == BayerRG8){
			cvtColor(src_img, src_img, cv::COLOR_BayerRG2RGB);
		}
#endif
	} else if (ret == -1) {
		abort();
	}
// captured = true;
	if (src_img.rows == sensor_1.image_height) {
		captured = true;
	} else {
		captured = false;
	}
#endif
#endif
	cap.unlock();

	if (!captured) {
//		APRINT("capture failed");
//		std::cout << "Cap Failed" << std::endl;
//    update_status("Acquiring..");
#ifdef NUERA
		usleep(100000);
#endif
//   return;   ///< return if capture fails
	} else if (take_snapshot) {
		std::string file_name = "SNAPSHOT_" + std::to_string(file_no);
		save_image(file_name, src_img);
		file_no += 1;
		take_snapshot = false;
		usleep(1000);
	}
	/***************************************************************************************** PROCESS*/
	auto begin_proc = chr::high_resolution_clock::now();

	if (captured) {
#ifdef ENABLE_IMAGE_PROCESSING
//        if (app.try_lock()) {
		isCapTimeout = false;
		try {
			// processing the image and extracting the required result
			std::string result;
			std::string report;
			/*std::string ref_p = "/home/ubilinux/data/" + to_string(app_parameters.width_var) + ".jpg";
			 src_img = imread(ref_p);*/
			dst_img = process_image(src_img, &app_parameters, result, report, result_out);
			if (app_parameters.image_to_display == imageToDisplay::BOTH) {
				mutexGlobalImage.try_lock();
				global_image = dst_img.clone();
				mutexGlobalImage.unlock();
			} else {
				image_Even_Odd_App = !image_Even_Odd_App;
				if (app_parameters.image_to_display == imageToDisplay::ODD) {
					if (!image_Even_Odd_App) {
						mutexGlobalImage.try_lock();
						global_image = dst_img.clone();
						mutexGlobalImage.unlock();
					}
				} else {
					if (image_Even_Odd_App) {
						mutexGlobalImage.try_lock();
						global_image = dst_img.clone();
						mutexGlobalImage.unlock();
					}
				}
			}
			std::cout << "Entering to the trigger process---------------" << std::endl;
			time_t rawtime;
			struct tm *timeinfo;
			char buffer[100];
			char create_buffer[100];

			if (app_parameters.fail_out) {
				if (result == "Failed" || result == "d_Failed") {
					Hikcam.toggleline2(app_parameters.output1_active_time);
				}
			}

			if (result == "Failed" || result == "d_Failed") {
				std::cout << "Entering to the Fail---------------" << result << std::endl;
				if (app_parameters.log_img && result != "dontlog") {
					if (!isLogImgCont) {
						image_path = NG_shift_batch_path + time_YYYY_MM_DD_HH_MM_SS_mmm();
						cout << "isLogImgCont=>" << isLogImgCont << endl;
						imgSave.lock();
						save_image(image_path + ".jpg", dst_img);
						imgSave.unlock();

						logImgCount++;
						if (logImgCount > 499) {
							isLogImgCont = true;
						}

						longlogImgCount++;
						if (longlogImgCount % BATCH_SIZE == 0) {
							NG_shift_batch_path = NG_shift_path + to_string(longlogImgCount / BATCH_SIZE) + "/";
							mkdir(NG_shift_batch_path.c_str(), 0700);
						}
					}
				}

//				dummy_white = dst_img.clone();
			}
			if (result == "Passed" || result == "d_Passed") {
				std::cout << "Entering to the pass---------------" << result << std::endl;
				isLogImgCont = false;
				logImgCount = 0;
				if (app_parameters.log_good) {
					image_path = Good_date_path + time_YYYY_MM_DD_HH_MM_SS_mmm();
					imgSave.lock();
					save_image(image_path + ".jpg", dst_img);
					imgSave.unlock();
				}
//				dummy_white = dst_img.clone();
			}
			if (result == "d_Passed" || result == "d_Failed") {
				if (app_parameters.debug) {
					image_path = debug_NG_shift_path + time_YYYY_MM_DD_HH_MM_SS_mmm();
					imgSave.lock();
					save_image(image_path + ".jpg", dst_img);
					imgSave.unlock();
				}
			}
			auto cycle_duration = (chr::duration_cast<chr::nanoseconds>(begin_cap - prev_begin).count()) / 1000000;

			auto end_proc = chr::high_resolution_clock::now();
			auto process_duration = chr::duration_cast<chr::microseconds>(end_proc - begin_proc).count();
			process_duration += 2000; //2000 Standard Capture Time
			prev_begin = begin_cap;

			auto t2 = std::chrono::high_resolution_clock::now();
			auto diff_t = std::chrono::duration_cast<std::chrono::milliseconds>(t2 - begin_record);

			std::cout << "diff_t.count()  = " << diff_t.count() << std::endl;
			std::string status = "Time" + std::to_string(process_duration) + "us Processing..." + report + "\t" + currentShift;
			if (diff_t.count() > 500) {
				std::cout << "status   =          " << status << std::endl;
				update_status(status.c_str());
				begin_record = t2;
			}
//                std::string status1 = "Time" + std::to_string(cycle_duration) + "ms Processing..." + report;
			std::cout << status << std::endl;

			std::cout << "cycle_duration ---- " << cycle_duration << "ms" << std::endl;
			std::cout << "process_duration --- " << process_duration << "us" << std::endl;
		} catch (...) {
			dst_img = src_img.clone();
			if (app_parameters.fail_out) {
				Hikcam.toggleline2(app_parameters.output1_active_time);
			}
			// add necessary steps to handle exception
			APRINT("Unexpected error while processing the image");
			update_status("Unexpected error while processing the image");
		}

//            app.unlock();
//		} else {
//			// skipping image processing if APP is locked
//			APRINT("Skipping Image Processing...");
//			update_status("Skipping Image Processing...");
//			dst_img = src_img.clone();
//		}
	} else {
		dst_img = waitingForTrigger.clone();
		mutexGlobalImage.try_lock();
		global_image = waitingForTrigger.clone();
		mutexGlobalImage.unlock();
		isCapTimeout = true;
	}

#else
	// skipping Image processing if Disabled
	dst_img = src_img.clone();
	update_status("Live Streaming...");
#endif

	/*********************************************************************************** COMMUNICATION*/
	auto begin_comm = chr::high_resolution_clock::now();

// sending data through TCP to update Indicator value
	send_tcp_data(&app_parameters.tcp_data);

// sending data to Serial client
	if (!app_parameters.serial_data.empty()) {
		send_serial_data(app_parameters.serial_data.back());
		app_parameters.serial_data.pop_back();
	}

// sending image to TCP client
	send_tcp_image(dst_img);

	/******************************************************************************************* DEBUG*/
	auto end_cycle = chr::high_resolution_clock::now();
	auto duration_cap = chr::duration_cast<chr::nanoseconds>(begin_proc - begin_cap).count();
	auto duration_proc = chr::duration_cast<chr::nanoseconds>(begin_comm - begin_proc).count();
	auto duration_comm = chr::duration_cast<chr::nanoseconds>(end_cycle - begin_comm).count();

	std::string cycle_time = "capT: " + std::to_string(duration_cap / 1000000) + ", " + "procT: " + std::to_string(duration_proc / 1000000) + ", " + "commT: " + std::to_string(duration_comm / 1000000);
	APRINT(cycle_time);
	return;
	/**************************************************************************************************/
}

void manage_application() {
	status_log << FileLogger::e_logType::INFO << "Starting APP_THRD...";

#ifdef NUERA
	// indicating the status to USER
	Set_USR_R_LED_OFF();
	Set_USR_G_LED_ON();
#endif

#ifdef ENABLE_VPU_BASED_ENCODING
	// JPEG (IPU & VPU based) encoder should be initialized here to avoid failure
	init_jpeg_encoder(sensor_1.image_width, sensor_1.image_height, 3, tcpserver.display_image_quality);
#else
	params.push_back(cv::IMWRITE_JPEG_QUALITY);
	params.push_back(tcpserver.display_image_quality);
#endif

#ifdef NUERA
	// Initializing Trigger Mechanism
	Init_Trigger(application, sensor_1.enable_trigger_mode);
#endif

// loop which continuously calls the application routine when in continuous capture mode
	while (program_running) {
#ifdef NUERA
		if (sensor_1.enable_trigger_mode) {
			usleep(500000);
			continue;
		}
#endif
// call APP routine with -1(as ID) to denote continuous call
		application(-1);
	}

	status_log << FileLogger::e_logType::INFO << "Terminating APP_THRD...";
}

void manage_cmd_srvr() {
// initializing required variables for managing application
	int err = 0;
	char info[500];
	struct command sys_cmd;
	struct command sys_ack;
	bool app_config_updated = false, roi_selection_updated = false, sensor_config_updated = false, eth0_config_updated = false, wlan0_config_updated = false, strobe_config_updated = false, tcpserver_config_updated = false, serial_config_updated = false, encoder_config_updated = false;

	/******************************************************************** POPULATING XML FILE CONTENTS*/
	SystemConfiguration sys_config(SYS_CONFIG);
	ApplicationConfiguration app_config(APP_CONFIG);
	std::ifstream mypath1;
	mypath1.open("/home/ubilinux/data/file_path.txt");

// Use a while loop together with the getline() function to read the file line by line
	getline(mypath1, result_path);         // Close the file
	mypath1.close();

	/*********************************************************************** INITIATING COMMAND SERVER*/
	TCPCommunication cmd_srvr(CMD_SERVER_PORT, CMD_BUF_SIZE, CMD_TIMEOUT,
	CMD_SERVER_KEEPALIVE);
	status_log << FileLogger::e_logType::INFO << "Starting CMD_SRVR...";
	cmd_thrd_running = true;
	app_parameters.variable_should_be_saved = false;

	/****************************************************************** TRYING TO START COMMAND SERVER*/
	while (program_running) {
		if (cmd_srvr.start_server()) {
			// proceed if server has started
			break;
		}  // if(cmd_srvr.start_server())
		usleep(50000);
	}  // while(program_running)

	/************************************* RECEIVES COMMAND FROM CLIENT(if available) AND PROCESS THEM*/
	while (program_running) {
// resetting the command structure
		sys_cmd = { 0, 0, 0, 0 };
		sys_ack = { };

// receiving command from CMD Client (if any)
		int cmd_size = sizeof(sys_cmd);
		if (cmd_size == cmd_srvr.recv_data((char*) &sys_cmd, cmd_size)) {
			std::string command = "CMD: " + std::to_string(sys_cmd.command_id) + "," + std::to_string(sys_cmd.sub_command) + "," + std::to_string(sys_cmd.param_size);
			SPRINT(command);
			std::ifstream mypath1;
			mypath1.open("/home/ubilinux/data/file_path.txt");

			// Use a while loop together with the getline() function to read the file line by line
			getline(mypath1, result_path);  // Close the file
			mypath1.close();

			int param_size = 0;
			if (sys_cmd.param_size % 2 != 0) {
				param_size = sys_cmd.param_size + 1;
			} else {
				param_size = sys_cmd.param_size;
			}

			char parameter[param_size];

			if ((param_size == cmd_srvr.recv_data(parameter, param_size)) || (param_size == 0)) {
				// processing the commands
				switch (sys_cmd.command_id) {
				case CONFIGURE_APP_CONFIGS:
					app.lock();
					err = app_config.process_app_commands(&sys_cmd, parameter, &sys_ack, &app_parameters);
					if (sys_cmd.sub_command == LOG_IMG) {
						if (app_parameters.log_img) {
							mkdir(NG_date_path.c_str(), 0700);
							mkdir(NG_shift_path.c_str(), 0700);
							mkdir(NG_shift_batch_path.c_str(), 0700);
						}
					}
					if (sys_cmd.sub_command == LOG_GOOD) {
						if (app_parameters.log_good) {
							mkdir(Good_date_path.c_str(), 0700);
						}
					}
					if (sys_cmd.sub_command == SAVE_RAW) {
						if (app_parameters.Save_Raw) {
							mkdir(orign_date_path.c_str(), 0700);
						}
					}
					if (sys_cmd.sub_command == DEBUG) {
						if (app_parameters.debug) {
							mkdir(debug_NG_date_path.c_str(), 0700);
							mkdir(debug_NG_shift_path.c_str(), 0700);
						}
					}

					app.unlock();
					if (err == 0)
						app_config_updated = true;
					break;

				case CONFIGURE_ROI_SELECTION:
					err = app_config.process_roi_selection(&sys_cmd, parameter, &sys_ack, app_parameters.roi);
					if (err == 0)
						roi_selection_updated = true;
					break;

				case CONFIG_SENSOR_1:
					err = sys_config.set_sensor_configuration(&sys_cmd, parameter, &sys_ack, &sensor_1);
					if (err == 0)
						sensor_config_updated = true;
					break;

				case CONFIG_SENSOR_2:
					// not applicable for single sensor interface
					sys_ack = sys_cmd;
					break;

				case CONFIG_ETH0:

					err = sys_config.set_ethernet_configuration(&sys_cmd, parameter, &sys_ack, &eth0);
					if (err == 0)
						eth0_config_updated = true;
					break;

				case CONFIG_WLAN0:
					err = sys_config.set_wifi_configuration(&sys_cmd, parameter, &sys_ack, &wlan0);
					if (err == 0)
						wlan0_config_updated = true;
					break;

				case CONFIG_STROBE:
					err = sys_config.set_strobe_configuration(&sys_cmd, parameter, &sys_ack, &strobe);
					if (err == 0)
						strobe_config_updated = true;
					break;

				case CONFIG_TCPSERVER:
					err = sys_config.set_tcpserver_configuration(&sys_cmd, parameter, &sys_ack, &tcpserver);
					if (err == 0)
						tcpserver_config_updated = true;
					break;

				case CONFIG_SERIAL:
					err = sys_config.set_serial_configuration(&sys_cmd, parameter, &sys_ack, &serialcomm);
					if (err == 0)
						serial_config_updated = true;
					break;

				case CONFIG_ENCODER:
					err = sys_config.set_encoder_configuration(&sys_cmd, parameter, &sys_ack, &encoder);
					if (err == 0)
						encoder_config_updated = true;
					break;

				case READ_SENSOR_1_CONFIG:
					err = sys_config.get_sensor_1_configuration(&sys_cmd, parameter, &sys_ack, &sensor_1);
					break;

				case READ_ETH0_CONFIG:
					err = sys_config.get_eth0_configuration(&sys_cmd, parameter, &sys_ack, &eth0);
					break;

				case READ_STROBE_1_CONFIG:
					err = sys_config.get_strobe_1_configuration(&sys_cmd, parameter, &sys_ack, &strobe);
					break;

				case READ_CAMERA_INFO:
					// TODO (soliton):
					break;

				case SOFTWARE_TRIGGER:
					// TODO (soliton):
					break;

				case SEND_MAIL:
					sendMail();
					break;

				case TAKE_SNAPSHOT:
					take_snapshot = true;
					break;

				case UPDATE_TEMPLATE:
					app_parameters.update_template = true;
					app_parameters.width_ref = app_parameters.width_result;
					app_parameters.wander_ref = app_parameters.wander_result;
					//
					//        	  if ( app_parameters.train == false)
					//        	   {
					//        		  app_parameters.train = false;
					//        	  }
					//        	      app_parameters.train = true;

					//              app.lock();
					err = app_config.process_app_commands(&sys_cmd, parameter, &sys_ack, &app_parameters);
					//              app.unlock();
					if (err == 0)
						app_config_updated = true;

					app_config.record_current_app_variables(&app_parameters);
					app_config.write_app_configs();
					break;

				case LOAD_JOB:

					cap.lock();
					err = 0;
					if (err == 0)
						err = sys_config.read_sensor_parameters(&sensor_1, &sensor_2);
//					cout<<"ExpoTime:"<<sensor_1.exposure_time<<endl;
//					cout<<"TrigMode:"<<sensor_2.enable_trigger_mode<<endl;
					Hikcam.stopCapture();
					Hikcam.configureCapture(sensor_1.enable_trigger_mode, sensor_1.image_width, sensor_1.image_height, sensor_1.image_start_x, sensor_1.image_start_y, sensor_1.enable_auto_exposure, sensor_1.exposure_time, sensor_1.enable_white_balancing, sensor_1.high_value, sensor_1.low_value);
					Hikcam.startCapture();

					cap.unlock();

					app.lock();
					catch_err(app_config.read_app_configs());

					// loading ROI info from XML file
					catch_err(app_config.read_roi_selection(app_parameters.roi,
					TOTAL_NO_OF_ROI));

					// updating app_parameters
					catch_err(app_config.update_app_variables(&app_parameters));

					// initializing image processing parameters
					catch_err(init_image_processing(&app_parameters));
					std::cout << "init image proc camera";
					app.unlock();
					break;

				case SAVE_JOB:
					app.lock();
					app_parameters.job_cfg = app_parameters.change_name;
					app_config.record_current_app_variables(&app_parameters);
					app_config.write_app_configs();
					cmd = "cp /home/ubilinux/application_configurations.xml /home/ubilinux/config_files/";
					cmd += app_parameters.job_cfg;
					cmd += ".xml";
					std::cout << cmd << std::endl;
					system(cmd.c_str());
					// for template copy
					cmd = "cp /home/ubilinux/config_files/template.png /home/ubilinux/config_files/";
					cmd += app_parameters.job_cfg;
					cmd += ".png";
					std::cout << cmd << std::endl;
					system(cmd.c_str());
					// for mask copy
					cmd = "cp /home/ubilinux/config_files/mask.png /home/ubilinux/config_files/";
					cmd += app_parameters.job_cfg;
					cmd += "_mask.png";
					std::cout << cmd << std::endl;
					system(cmd.c_str());

					app.unlock();
					break;

				case RESET_COUNTER:
					app_parameters.no_of_fail = 0;
					app_parameters.no_of_pass = 0;
					app_parameters.reset_counter = true;
					break;

				case UPDATE_CONFIG:
					if (app_config_updated) {
						app_config.write_app_configs();
						reinit_image_processing(&app_parameters);
					}
					if (roi_selection_updated) {
						app_config.write_roi_selection(app_parameters.roi,
						TOTAL_NO_OF_ROI);
						reinit_image_processing(&app_parameters);
					}
					if (sensor_config_updated) {
						cap.lock();
#ifdef NUERA
						cam.stop_capture();
						Stop_Trigger_Monitor();
						err = cam.configure_sensor(&sensor_1);
						if (sensor_1.enable_trigger_mode) {
							Start_Trigger_Monitor();
						}
#else
						err = 0;  // needed to reset this error variable
						Hikcam.stopCapture();
						Hikcam.configureCapture(sensor_1.enable_trigger_mode, sensor_1.image_width, sensor_1.image_height, sensor_1.image_start_x, sensor_1.image_start_y, sensor_1.enable_auto_exposure, sensor_1.exposure_time, sensor_1.enable_white_balancing, sensor_1.high_value, sensor_1.low_value);
						Hikcam.startCapture();
#endif
						if (err == 0)
							err = sys_config.write_sensor_1_config(&sensor_1);

						cap.unlock();
					}
					if (eth0_config_updated) {
						err = sys_config.configure_ethernet(&eth0);
						if (err == 0)
							err = sys_config.write_eth0_config(&eth0);
					}
					if (wlan0_config_updated) {
#ifdef NUERA
						err = sys_config.configure_wifi(&wlan0);
#endif
						if (err == 0)
							err = sys_config.write_wlan0_config(&wlan0);
					}
					if (strobe_config_updated) {
#ifdef NUERA
						err = sys_config.configure_strobe(&strobe);
#endif
						if (err == 0)
							err = sys_config.write_strobe_config(&strobe);
					}
					if (tcpserver_config_updated) {
						err = sys_config.write_tcpserver_config(&tcpserver);
					}
					if (serial_config_updated) {
						err = serial.set_attributes(serialcomm.baud_rate, serialcomm.parity, serialcomm.bits, serialcomm.stop_bits, serialcomm.flow_control);
						if (err == 0)
							err = sys_config.write_serial_config(&serialcomm);
					}
					if (encoder_config_updated) {
						err = update_encoder_interface_module();
						if (err == 0)
							err = sys_config.write_encoder_config(&encoder);
						if (err < 0)
							err = ENCODER_CONFIG_UPDATE_FAILED;
					}
					sys_ack = sys_cmd;

					app_config_updated = false;
					roi_selection_updated = false;
					sensor_config_updated = false;
					eth0_config_updated = false;
					wlan0_config_updated = false;
					strobe_config_updated = false;
					tcpserver_config_updated = false;
					serial_config_updated = false;
					encoder_config_updated = false;
					break;

				default:
					status_log << FileLogger::e_logType::INFO << command.c_str();
					sys_ack.command_id = sys_cmd.command_id;
					sys_ack.sub_command = sys_cmd.sub_command;
					sys_ack.param_size = 0;
					err = INVALID_COMMAND;
					break;
				}  // switch(sys_cmd.command_id)
				sys_ack.error_code = err;
			} // if((param_size == cmd_srvr.recv_data(parameter, param_size)) || (param_size == 0))
			else {
				// if not able to receive command properly, acknowledge accordingly with error
				sys_ack.command_id = sys_cmd.command_id;
				sys_ack.sub_command = sys_cmd.sub_command;
				sys_ack.param_size = 0;
				sys_ack.error_code = RECEIVE_PARAMETER_FAILED;
			}

			// frame Acknowledgment for the received command and send it
			int ack_size = sizeof(sys_ack);
			if (ack_size == cmd_srvr.send_data((char*) &sys_ack, ack_size)) {
				std::string acknowledge = "ACK: " + std::to_string(sys_ack.command_id) + "," + std::to_string(sys_ack.sub_command) + "," + std::to_string(sys_ack.error_code);
				SPRINT(acknowledge);
			}  // if(ack_size == cmd_srvr.send_data((char*) &sys_ack, ack_size))
		}      // if(cmd_size == cmd_srvr.recv_data((char*) &sys_cmd, cmd_size))
		else {
			err = cmd_srvr.check_comm_status();
			if (err == 0)
				status_log << FileLogger::e_logType::INFO << "cmd_srvr, connected";
			else if (err > 0) {
				sprintf(info, "cmd_srvr, err: %d", err);
				status_log << FileLogger::e_logType::ERROR << info;
			}
			//      else
			usleep(10000);
		}

		if (app_parameters.variable_should_be_saved) {
			app_config.record_current_app_variables(&app_parameters);
		}
	}  // while(program_running)

	/************************************************************************** CLOSING COMMAND SERVER*/
	cmd_srvr.close_server();
	cmd_srvr.close_stream();
	cmd_thrd_running = false;
	status_log << FileLogger::e_logType::INFO << "Terminating CMD_SRVR";
}

void manage_img_srvr() {
	int err = 0;
	int skipped = 0;
	bool disconnected = true;
	char info[500];
	cv::Mat snd_img, tmp_img;
	struct img_res {
		unsigned char hdr = 0xAA;
		unsigned short w = 0;
		unsigned short h = 0;
		unsigned int size = 0;
		unsigned char ftr = 0x55;
	} __attribute__((packed, aligned(1)));

	/************************************************************************* INITIATING IMAGE SERVER*/
	TCPCommunication img_srvr(IMG_SERVER_PORT, IMG_BUF_SIZE, IMG_TIMEOUT,
	IMG_SERVER_KEEPALIVE);
	status_log << FileLogger::e_logType::INFO << "Starting IMG_SRVR...";
	img_thrd_running = true;

	/******************************************************************** TRYING TO START IMAGE SERVER*/
	while (program_running) {
		if (img_srvr.start_server()) {
			break;
		}  // if(img_srvr.start_server())
		usleep(10000);
	}  // while(program_running)

	struct img_res image_header;

	/************************************** SENDS IMAGE TO CLIENT(if connected) AFTER JPEG COMPRESSION*/
	while (program_running) {
		if (tcpserver.enable_image_server) {
#ifdef ENABLE_VPU_BASED_ENCODING
			if ((image_ready) && (img_srvr.is_client_connected())) {
				auto begin_encoding = chr::high_resolution_clock::now();
				image_ready = false;

				// converting RGB image to YUV format using IPU
				if (convert_ipu(ipudata) < 0) {
					APRINT("IPU conversion Failed");
					image_sent = true;
					continue;
				}

				// compressing YUV image to JPEG format using VPU
				if (convert_jpeg(cntxt_jpeg, (uint8_t*)ipudata->buf_out, jpeg_buf, &image_header.size) < 0) {
					APRINT("VPU conversion Failed");
					image_sent = true;
					continue;
				}
				auto end_encoding = chr::high_resolution_clock::now();

				image_header.w = img_width;
				image_header.h = img_height;
				if ((image_header.size < 250000) || (skipped > 5)) {
					// sending Image Header
					err = img_srvr.send_data((char*)&image_header, sizeof(struct img_res));
					if (err > 0) {
						// sending Image Data
						err = img_srvr.send_data((char*)jpeg_buf, image_header.size);
					}
					skipped = 0;
				} else {
					APRINT("Skipping TCP Image send");
					skipped += 1;
				}

				image_sent = true;
				auto end_tcp = chr::high_resolution_clock::now();
				auto duration_encoding = chr::duration_cast<chr::nanoseconds>(end_encoding - begin_encoding).count();
				auto duration_tcp = chr::duration_cast<chr::nanoseconds>(end_tcp - end_encoding).count();
				std::string encoding_time = "encT: " + std::to_string(duration_encoding / 1000000) + ", tcpT: " + std::to_string(duration_tcp / 1000000) + ", sizeJpeg: " + std::to_string(image_header.size);
				APRINT(encoding_time);
			}  // if((!send_image.empty()) && (err != -1))
#else
			if ((!tcp_image.empty()) && (img_srvr.is_client_connected())) {
				imgMutex.lock();
				tmp_img = tcp_image.clone();
				tcp_image.release();
				imgMutex.unlock();
#ifdef RESCALE_DISPLAY_IMAGE
				// resizing image if the resolution is more than 640x480
				if (tmp_img.cols > 640 || tmp_img.rows > 480) {
					double width_ratio = 640.0 / tmp_img.cols;
					double height_ratio = 480.0 / tmp_img.rows;
					double rescale_factor = width_ratio < height_ratio ? width_ratio : height_ratio;
					resize(tmp_img, snd_img, Size(0, 0), rescale_factor, rescale_factor, INTER_LINEAR);
				} else
				snd_img = tmp_img.clone();
#else
				snd_img = tmp_img.clone();
#endif
				auto begin_encoding = chr::high_resolution_clock::now();
				struct img_res image_header;
				image_header.w = snd_img.rows;
				image_header.h = snd_img.cols;
				buff.clear();
				//    cv::fastNlMeansDenoisingColored	(snd_img, snd_img, 3.0, 3.0, 7, 7);
				cv::GaussianBlur(snd_img, snd_img, cv::Size(3, 3), 5);
				/** Encoding the resultant image into JPG format **/
				bool result = imencode(".jpg", snd_img, buff, params);
//				std::cout << "Encode done :" << buff.size() << std::endl;
				if (!result) {
					std::cout << "Encode failed" << std::endl;
					buff.clear();
					snd_img.release();
					continue;
				}
				auto end_encoding = chr::high_resolution_clock::now();
				image_header.size = buff.size();
				err = img_srvr.send_data((char*) &image_header, sizeof(struct img_res));
				if (err > 0) {
					err = img_srvr.send_data((char*) buff.data(), buff.size());
				}
				// buff.clear();
				//   snd_img.release();
				auto end_tcp = chr::high_resolution_clock::now();
				auto duration_encoding = chr::duration_cast<chr::nanoseconds>(end_encoding - begin_encoding).count();
				auto duration_tcp = chr::duration_cast<chr::nanoseconds>(end_tcp - end_encoding).count();
				std::string encoding_time = "encT: " + std::to_string(duration_encoding / 1000000) + ", tcpT: " + std::to_string(duration_tcp / 1000000) + ", sizeJpeg: " + std::to_string(image_header.size);

			}  // if((!send_image.empty()) && (err != -1))
#endif
			else {
				usleep(10000); // Wait 100ms for atleast one image to get pipelined
			}
		}  // if(communication.enable_image_server)
		else {
			usleep(10000);  // do nothing if Image Server is disabled
		}
	}  // while(program_running)

	/**************************************************************************** CLOSING IMAGE SERVER*/
	img_srvr.close_server();
	img_srvr.close_stream();
	img_thrd_running = false;
	status_log << FileLogger::e_logType::INFO << "Terminating IMG_SRVR";
}

void manage_data_srvr() {
	int err = 0;
	char info[500];
	char client_data[DATA_BUF_SIZE];
	struct command tcp_data_cmd;

	tcp_data_cmd.command_id = CONFIGURE_APP_CONFIGS;
	tcp_data_cmd.error_code = 0;

// data_srvr for sending the resultant data to the client
	TCPCommunication data_srvr(DATA_SERVER_PORT, DATA_BUF_SIZE, DATA_TIMEOUT, DATA_SERVER_KEEPALIVE);
	serial.set_attributes(serialcomm.baud_rate, serialcomm.parity, serialcomm.bits, serialcomm.stop_bits, serialcomm.flow_control);
	status_log << FileLogger::e_logType::INFO << "Starting DATA_SRVR...";
	data_thrd_running = true;

	/********************************************************************* TRYING TO START DATA SERVER*/
	while (program_running) {
		if (data_srvr.start_server()) {  // waiting for the server to start
			break;
		}  // if(data_srvr.start_server())
		usleep(10000);
	}  // while(program_running)

	/************************************************ SENDS DATA TO TCP & SERIAL CLIENTs(if connected)*/
	while (program_running) {
// sending data(if available) through serial(if enabled)
		if (!serial_data.empty() && serialcomm.enable_serial) {
			std::string sdt = serial_data.back();
			if (serialcomm.enable_serial) {
				if (serial.write_data((char*) sdt.c_str(), strlen(sdt.c_str())) < 0) {
					// TODO: handle failure case for serial write if needed
				}
				serial_data.pop_back();
			} else {
				serial_data.clear();
			}
		}

// sending data(if available) through tcp(if client is connected)
		if (!tcp_data_id.empty() && !tcp_data_value.empty()) {
			if (tcp_data_id.back() == -1) { // if id is -1, then consider it as status message
				tcp_data_cmd.command_id = 0;
				tcp_data_cmd.sub_command = 0;
			} else {
				tcp_data_cmd.command_id = 1;
				tcp_data_cmd.sub_command = tcp_data_id.back();
			}

			// sending the value as string to Data Client
			std::string tcp_value = tcp_data_value.back();
			tcp_data_cmd.param_size = strlen(tcp_value.c_str());
			if (tcpserver.enable_data_server) {
				if (data_srvr.is_client_connected()) {
					int cmd_size = sizeof(tcp_data_cmd);
					std::cout << "sent the data command" << std::endl;
					if (cmd_size == data_srvr.send_data((char*) &tcp_data_cmd, cmd_size)) {
						data_srvr.send_data((char*) tcp_value.c_str(), strlen(tcp_value.c_str()));
						std::cout << "sent the data value" << std::endl;
					}
				}

				if (data_send.try_lock()) {
					std::cout << "POP back the data" << std::endl;
					if (!tcp_data_id.empty())
						tcp_data_id.pop_back();
					if (!tcp_data_value.empty())
						tcp_data_value.pop_back();
					data_send.unlock();
				}
			} else {
				tcp_data_id.clear();
				tcp_data_value.clear();
			}
		}  // if(!tcp_data_id.empty() && !tcp_data_value.empty())
		else {
			usleep(20000);
		}
	}  // while(program_running)

	/***************************************************************************** CLOSING DATA SERVER*/
	data_srvr.close_server();
	data_srvr.close_stream();
	data_thrd_running = false;
	status_log << FileLogger::e_logType::INFO << "Terminating DATA_SRVR";
}

void manage_support() {
	TCPCommunication labview_srvr(LABVIEW_SERVER_PORT, LABVIEW_BUF_SIZE, LABVIEW_TIMEOUT, LABVIEW_SERVER_KEEPALIVE);

	/******************************************************************** TRYING TO START LABVIEW SERVER*/
	while (program_running) {
		if (labview_srvr.start_server()) {
			break;
		}  // if(img_srvr.start_server())
		usleep(10000);
	}  // while(program_running)
	status_log << FileLogger::e_logType::INFO << "Initiating SUPPORT...";
	spt_thrd_running = true;

	struct lab_img {
		unsigned char hdr = 0xAA;
		unsigned short w = 0;
		unsigned short h = 0;
		unsigned int size = 0;
		unsigned char ftr = 0x55;
	} __attribute__((packed, aligned(1)));

// loop which performs support actions like saving image, etc.
	while (program_running) {
		auto manageSupportNow = std::chrono::high_resolution_clock::now();

		if (app_parameters.fail_out != HB_status) {
			HB_status = app_parameters.fail_out;
			if (HB_status) {
				system("touch /home/ubilinux/.digitalIO/.FAILOUT");
			} else {
				system("rm /home/ubilinux/.digitalIO/.FAILOUT");
			}
		}

//		if (app_parameters.debug != debugStatus) {
//			debugStatus = app_parameters.debug;
//			if (app_parameters.debug) {
//				checkStatus[0] = app_parameters.width_check;
//				checkStatus[1] = app_parameters.wander_check;
//				checkStatus[2] = app_parameters.angle_check;
//				checkStatus[3] = app_parameters.flag_check;
//				app_parameters.width_check = false;
//				app_parameters.wander_check = false;
//				app_parameters.angle_check = false;
//				app_parameters.flag_check = false;
//			} else {
//				app_parameters.width_check = checkStatus[0];
//				app_parameters.wander_check = checkStatus[1];
//				app_parameters.angle_check = checkStatus[2];
//				app_parameters.flag_check = checkStatus[3];
//			}
//		}

		if (!image2save.empty()) {
			if (imgSave.try_lock()) {
				cv::Mat sv_img = image2save.back().clone();
				image2save.pop_back();
				string name = image_name.back();
				image_name.pop_back();
				imgSave.unlock();
				imwrite(name, sv_img);

			}
		}

		auto timerCSV_Diff_ms = std::chrono::duration_cast<std::chrono::milliseconds>(manageSupportNow - timerCSV_last);
		if (timerCSV_Diff_ms >= std::chrono::milliseconds(1000 * 60)) {
			timerCSV_last = std::chrono::high_resolution_clock::now();
			writeAnalysisFile(analysis_shift_path);
		}

		auto timerLiveCounter_Diff_ms = std::chrono::duration_cast<std::chrono::milliseconds>(manageSupportNow - timerLiveCounter_last);
		if (timerLiveCounter_Diff_ms >= std::chrono::milliseconds(500) && !isCapTimeout) {
			timerLiveCounter_last = std::chrono::high_resolution_clock::now();
			writeLiveCounterFile();
		}

		auto process_time = std::chrono::duration_cast<std::chrono::milliseconds>(manageSupportNow - labviewDisplayLast).count();
		if (process_time >= 40) {
			labviewDisplayLast = std::chrono::high_resolution_clock::now();

			if (labview_srvr.is_client_connected()) {
				mutexGlobalImage.lock();
				if (!global_image.empty()) {
					Mat lab_image;
					cvtColor(global_image, lab_image, COLOR_BGR2RGB);
					struct lab_img image_header;
					image_header.w = lab_image.cols;
					image_header.h = lab_image.rows;
					unsigned int img_s = lab_image.cols * lab_image.rows * 3;
					image_header.size = img_s;
					int data = labview_srvr.send_data((char*) &image_header, sizeof(struct lab_img));
					if (data > 0) {
						data = labview_srvr.send_data((char*) lab_image.data, image_header.size);
					}
				}
				mutexGlobalImage.unlock();
			}
		}

		std::time_t currentTime = std::time(nullptr);
		struct std::tm localTimeInfo;
		if (localtime_r(&currentTime, &localTimeInfo) == nullptr) {
			break;
		}
//		std::cout<<"Time_____________________________________________________________"<<endl;
//		std::cout<<"tm_hour=>"<<timeinfo->tm_hour<<endl;
//		std::cout<<"tm_min=>"<<timeinfo->tm_min<<endl;
		int hour = localTimeInfo.tm_hour;
		int min = localTimeInfo.tm_min;
		int HHMM = hour * 100 + min;

		int firstShiftStart = app_parameters.first_hour * 100 + app_parameters.first_min;
		int secondShiftStart = app_parameters.second_hour * 100 + app_parameters.second_min;
		int thirdShiftStart = app_parameters.third_hour * 100 + app_parameters.third_min;

		int firstShift_15Min = add15Min(app_parameters.first_hour, app_parameters.first_min);
		int secondShift_15Min = add15Min(app_parameters.second_hour, app_parameters.second_min);
		int thirdShift_15Min = add15Min(app_parameters.third_hour, app_parameters.third_min);

		if ((HHMM >= firstShiftStart && HHMM < firstShift_15Min) && logData_Shift1 == false) {
			if (sendMail() != 0) {
				cout << "Error Sending Mail" << endl;
			}
			//Removing Old Files
			auto const now = std::chrono::system_clock::now();
			auto const in_time_t = std::chrono::system_clock::to_time_t(now);
			// Convert the time point to milliseconds since the epoch
			auto millisecondsSinceEpoch = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch());
			// Extract the count of milliseconds
			long long milliseconds = millisecondsSinceEpoch.count();
			std::cout << "Current time in milliseconds: " << milliseconds << std::endl;
			for (int backDate = 60; backDate < 600; backDate++) {
				long long time60DaysBack = milliseconds - ((long long) backDate * 24 * 60 * 60 * 1000);
				std::cout << "60DaysBack in milliseconds: " << time60DaysBack << std::endl;
				std::chrono::milliseconds duration(time60DaysBack);
				std::chrono::system_clock::time_point timePoint = std::chrono::time_point<std::chrono::system_clock>(duration);
				std::time_t time = std::chrono::system_clock::to_time_t(timePoint);
				std::tm *timeInfo = std::localtime(&time);
				char buffer2[100];
				strftime(buffer2, sizeof(buffer2), "%Y_%m_%d", timeInfo);
				std::cout << "Converted time: " << buffer2 << std::endl;
				std::string fail_Path = "/home/ubilinux/data/NG/";
				std::string b = buffer2;
				std::string F_path = " " + fail_Path + buffer2;
				std::string rm_F = "rm -rf" + F_path;  // rmdir
				std::cout << "rm_F = " << rm_F << std::endl;
				system(rm_F.c_str());
			}
			//        getchar();
			for (int G_backDate = 30; G_backDate < 600; G_backDate++) {
				long long time30DaysBack = milliseconds - ((long long) G_backDate * 24 * 60 * 60 * 1000);
				std::cout << "30DaysBack in milliseconds: " << time30DaysBack << std::endl;
				std::chrono::milliseconds duration(time30DaysBack);
				std::chrono::system_clock::time_point timePoint = std::chrono::time_point<std::chrono::system_clock>(duration);
				std::time_t time = std::chrono::system_clock::to_time_t(timePoint);
				std::tm *timeInfo = std::localtime(&time);
				char buffer2[100];
				strftime(buffer2, sizeof(buffer2), "%Y_%m_%d", timeInfo);
				std::cout << "Converted time: " << buffer2 << std::endl;
				std::string Good_Path = "/home/ubilinux/data/Good/";
				std::string b = buffer2;
				std::string G_path = " " + Good_Path + buffer2;
				std::string rm_G = "rm -rf" + G_path;  // rmdir
				std::cout << "rm_G = " << rm_G << std::endl;
				system(rm_G.c_str());
			}

			//Creating New Days Folders
			NG_date_path = NG_FOLDER_PATH + DATE_YYYY_MM_DD() + "/";
			debug_NG_date_path = DEBUG_NG_FOLDER_PATH + DATE_YYYY_MM_DD() + "/";
			Good_date_path = GOOD_FOLDER_PATH + DATE_YYYY_MM_DD() + "/";
			orign_date_path = ORIGINAL_FOLDER_PATH + DATE_YYYY_MM_DD() + "/";
			analysis_date_path = ANALYSIS_DATA_FOLDER + DATE_YYYY_MM_DD() + "/";

			if (app_parameters.log_img) {
				cout << "NG_date_path = " << NG_date_path << endl;
				mkdir(NG_date_path.c_str(), 0700);
			}
			if (app_parameters.log_good) {
				cout << "Good_date_path = " << Good_date_path << endl;
				mkdir(Good_date_path.c_str(), 0700);
			}
			if (app_parameters.Save_Raw) {
				cout << "orign_date_path = " << orign_date_path << endl;
				mkdir(orign_date_path.c_str(), 0700);
			}
			if (app_parameters.debug) {
				cout << "debug_NG_date_path = " << debug_NG_date_path << endl;
				mkdir(debug_NG_date_path.c_str(), 0700);
			}

			mkdir(analysis_date_path.c_str(), 0700);
			std::cout << "Entering to the Result_log data : 1\n";
			shiftChange(FIRST_SHIFT_NAME);
			logData_Shift1 = true;
		} else if (HHMM >= firstShift_15Min && HHMM < secondShiftStart) {
			logData_Shift1 = false;
		} else if ((HHMM >= secondShiftStart && HHMM < secondShift_15Min) && logData_Shift2 == false) {
			std::cout << "Entering to the Result_log data : 2\n";
			shiftChange(SECOND_SHIFT_NAME);
			logData_Shift2 = true;
		} else if (HHMM >= secondShift_15Min && HHMM < thirdShiftStart) {
			logData_Shift2 = false;
		} else if ((HHMM >= thirdShiftStart && HHMM < thirdShift_15Min) && logData_Shift3 == false) {
			std::cout << "Entering to the Result_log data : 3\n";
			shiftChange(THIRD_SHIFT_NAME);
			logData_Shift3 = true;
		} else if ((HHMM >= thirdShift_15Min)) {
			logData_Shift3 = false;
		}
		usleep(10);

	}  // while(program_running)

	spt_thrd_running = false;
	status_log << FileLogger::e_logType::INFO << "Terminating SUPPORT";
}

void send_tcp_image(const cv::Mat &image) {
// pushing the image for broadcasting to IMG Client (TCP)
#ifdef IMG_SERVER
	if (image.empty() || !tcpserver.enable_image_server) {
// skip if image is empty or image server is disabled
		APRINT("empty image || tcpserver_disabled");
		return;
	}
#ifdef ENABLE_VPU_BASED_ENCODING
	if (image_sent) {
		// if the previous image is sent then send the next latest image
		cv::Mat ready_img;
		if (image.channels() == 1) {
			// convert to RGB if not an RGB image
			cv::cvtColor(image, ready_img, cv::COLOR_GRAY2BGR);
		} else {
			ready_img = image.clone();
		}
		if ((ready_img.cols != img_width) || (ready_img.rows != img_height) || (tcpserver.display_image_quality != jpeg_quality)) {
			// re-initialize the JPEG encoder configurations if there is a change in the resolution/image quality
			reinit_jpeg_encoder(ready_img.cols, ready_img.rows, ready_img.channels(), tcpserver.display_image_quality);
			return;
		}

		image_sent = false;
		// copying the image into the IPU input buffer for conversion
		memcpy(ipudata->buf_in, ready_img.data, ready_img.cols * ready_img.rows * ready_img.channels());
		image_ready = true;
	}
#else
	if (tcpserver.display_image_quality != params.back()) {
		params.clear();
		params.push_back(cv::IMWRITE_JPEG_QUALITY);
		params.push_back(tcpserver.display_image_quality);
	}
	imgMutex.lock();
	tcp_image = image.clone();
	imgMutex.unlock();
#endif
#endif
}

void send_serial_data(const std::string &serialdata) {
#ifdef DATA_SERVER
	if (serialcomm.enable_serial) {
// pushing data for broadcasting to DATA Client (TCP)
		serial_data.clear();
		serial_data.push_back(serialdata);
	}
#endif
}

void update_status(std::string msg) {
#ifdef DATA_SERVER
	if (tcpserver.enable_data_server) {
		clock_t now_t = clock();
		if (((msg == old_msg) || (msg.find("] Processing...") != std::string::npos)) && ((now_t - status_t) / CLOCKS_PER_SEC) < 2.0) {
			return;
		} else {
			old_msg = msg;
			// pushing status for broadcasting to DATA Client (TCP)s
			data_send.lock();
			tcp_data_id.push_back(STATUSBAR_MSG);
			tcp_data_value.push_back(msg);
			data_send.unlock();
			msg_count = 0;
			status_t = clock();
		}
	}
#endif
}

void send_tcp_data(std::vector<data_pair> *list) {
#ifdef DATA_SERVER
	if (tcpserver.enable_data_server) {
		data_send.lock();
//		std::cout << "locked the data" << std::endl;
		for (auto element : *list) {
			// pushing data for broadcasting to DATA Client (TCP)
			if (!element.data.empty()) {
				for (int i = 0; i < TOTAL_INDICATORS; i++) {
					if (pair_data[i].id == 0) {
						pair_data[i].id = element.id;
						pair_data[i].data = element.data;
						break;
					} else if (pair_data[i].id == element.id) {
						if (pair_data[i].data != element.data) {
							clock_t curr_t = clock();

							tcp_data_id.insert(tcp_data_id.begin(), element.id);
							tcp_data_value.insert(tcp_data_value.begin(), element.data);

							pair_data[i].id = element.id;
							pair_data[i].data = element.data;
							sent_t[i] = clock();
						} else if (pair_data[i].data == element.data) {
							clock_t curr_t = clock();
							if (((curr_t - sent_t[i]) / CLOCKS_PER_SEC) > 2.0) {
								tcp_data_id.insert(tcp_data_id.begin(), element.id);
								tcp_data_value.insert(tcp_data_value.begin(), element.data);

								pair_data[i].id = element.id;
								pair_data[i].data = element.data;
								sent_t[i] = clock();
							}
						}
						break;
					}
				}
			}
		}
		data_send.unlock();
//		std::cout << "unlocked the data" << std::endl;
	}
#endif
	list->clear();
}

void inline save_image(std::string name, const cv::Mat &image) {
#ifdef SPT_THREAD
// pushing image for broadcasting to IMAGE Client (TCP)
	image2save.push_back(image.clone());
	image_name.push_back(name);
#endif
}

void init_jpeg_encoder(int width, int height, int channels, int quality) {
#ifdef ENABLE_VPU_BASED_ENCODING
	APRINT("Initializing VPU based JPEG Encoding....");
	try {
		ipudata = init_ipu(width, height);
		cntxt_jpeg = init_vpu_jpeg(width, height, quality);
		jpeg_buf = (uint8_t*)calloc(width * height * 3, sizeof(uint8_t));
	} catch (...) {
		std::cout << "Error while Initializing VPU based JPEG Encoding !!!!" << std::endl;
		return;
	}

	img_width = width;
	img_height = height;
	img_channels = channels;
	jpeg_quality = quality;
#endif
}

void reinit_jpeg_encoder(int width, int height, int channels, int quality) {
#ifdef ENABLE_VPU_BASED_ENCODING
	APRINT("Initializing VPU based JPEG Encoding....");
	try {
		reinit_ipu(width, height, ipudata);
		reinit_vpu(&cntxt_jpeg, width, height, quality);
		if (jpeg_buf != NULL) free(jpeg_buf);
		jpeg_buf = (uint8_t*)malloc(sensor_1.image_width * sensor_1.image_height * 3);
	} catch (...) {
		std::cout << "Error while Initializing VPU based JPEG Encoding !!!!" << std::endl;
		return;
	}

	img_width = width;
	img_height = height;
	img_channels = channels;
	jpeg_quality = quality;
#endif
}

void exit_jpeg_encoder(void) {
#ifdef ENABLE_VPU_BASED_ENCODING
	APRINT("Shutting down VPU based JPEG Encoding....");
	release_ipu(ipudata);
	shutdown_vpu_jpeg(cntxt_jpeg);
	if (jpeg_buf != NULL) free(jpeg_buf);
#endif
}

int update_encoder_interface_module(void) {
	TCPClient *encoder_client = new TCPClient;
	TCPStream *encoder_stream = NULL;
	encoder_stream = encoder_client->connect(ENCODER_DATA_SOCKET, encoder.ip_addr.c_str(), 100, 20000);
	if (encoder_stream == NULL) {
		SPRINT("Failed to connect to Encoder Module");
		delete encoder_client;
		encoder_client = NULL;
		return -1;
	}
	SPRINT("Connected to Encoder Module, trying to Write configs");

	int err = 0;
	unsigned char buf[20] = { };
	unsigned char data[10] = { };

// Unlocking register
	buf[0] = FPGA_LOCK_REGISTER;
	if (encoder_stream->send_dt((char*) buf, 1) != 1) {
		SPRINT("Unlock Reg CMD failed");
		err = -2;
		goto EXIT;
	}
	usleep(10000);

	buf[0] = UNLOCK_CMD_LOWER;
	buf[1] = UNLOCK_CMD_HIGHER;
	if (encoder_stream->send_dt((char*) buf, 2) != 2) {
		SPRINT("Unlock Reg CMD failed");
		err = -3;
		goto EXIT;
	}
	usleep(10000);

// Port operation
	if (encoder.operation == 0 /* READ */) {
		if (encoder.port != 0) {
			// Reading PORT Position
			switch (encoder.port) {
			case 0:
			default:
				buf[0] = 0x00;
				break;

			case 1:
				buf[0] = PORT_1_READ_CMD;
				break;

			case 2:
				buf[0] = PORT_2_READ_CMD;
				break;

			case 3:
				buf[0] = PORT_3_READ_CMD;
				break;

			case 4:
				buf[0] = PORT_4_READ_CMD;
				break;

			case 5:
				buf[0] = PORT_5_READ_CMD;
				break;

			case 6:
				buf[0] = PORT_6_READ_CMD;
				break;

			case 7:
				buf[0] = PORT_7_READ_CMD;
				break;

			case 8:
				buf[0] = PORT_8_READ_CMD;
				break;

			case 9:
				buf[0] = PORT_9_READ_CMD;
				break;

			case 10:
				buf[0] = PORT_10_READ_CMD;
				break;

			case 11:
				buf[0] = PORT_11_READ_CMD;
				break;

			case 12:
				buf[0] = PORT_12_READ_CMD;
				break;

			case 13:
				buf[0] = PORT_13_READ_CMD;
				break;

			case 14:
				buf[0] = PORT_14_READ_CMD;
				break;
			}
			if (encoder_stream->send_dt((char*) buf, 1) != 1) {
				SPRINT("Port Read CMD failed");
				err = -4;
				goto LOCK_REG_AND_EXIT;
			}
			usleep(50000);

			if (encoder_stream->receive_dt((char*) data, 2) != 2) {
				SPRINT("Port Read Data failed");
				err = -5;
				goto LOCK_REG_AND_EXIT;
			} else {
				unsigned short result = 0;
				char2short(data, &result);
				encoder.position = result;
			}
		}
	} else /* if WRITE mode */{
		if (encoder.port != 0) {
			// Setting PORT Position
			switch (encoder.port) {
			case 0:
			default:
				buf[0] = 0x00;
				break;

			case 1:
				buf[0] = PORT_1_WRITE_CMD;
				break;

			case 2:
				buf[0] = PORT_2_WRITE_CMD;
				break;

			case 3:
				buf[0] = PORT_3_WRITE_CMD;
				break;

			case 4:
				buf[0] = PORT_4_WRITE_CMD;
				break;

			case 5:
				buf[0] = PORT_5_WRITE_CMD;
				break;

			case 6:
				buf[0] = PORT_6_WRITE_CMD;
				break;

			case 7:
				buf[0] = PORT_7_WRITE_CMD;
				break;

			case 8:
				buf[0] = PORT_8_WRITE_CMD;
				break;

			case 9:
				buf[0] = PORT_9_WRITE_CMD;
				break;

			case 10:
				buf[0] = PORT_10_WRITE_CMD;
				break;

			case 11:
				buf[0] = PORT_11_WRITE_CMD;
				break;

			case 12:
				buf[0] = PORT_12_WRITE_CMD;
				break;

			case 13:
				buf[0] = PORT_13_WRITE_CMD;
				break;

			case 14:
				buf[0] = PORT_14_WRITE_CMD;
				break;
			}
			if (encoder_stream->send_dt((char*) buf, 1) != 1) {
				SPRINT("Port Write CMD failed");
				err = -6;
				goto LOCK_REG_AND_EXIT;
			}
			usleep(50000);

			short position = encoder.position;
			unsigned char *temp;
			temp = (unsigned char*) &position;
			buf[0] = temp[1];
			buf[1] = temp[0];
			if (encoder_stream->send_dt((char*) buf, 2) != 2) {
				SPRINT("Port Write Data failed");
				err = -7;
				goto LOCK_REG_AND_EXIT;
			}
			usleep(50000);
		}
	}

	if (encoder.update_mode == 0 /* READ mode */) {
// Reading PPR
		buf[0] = PPR_READ_CMD;
		if (encoder_stream->send_dt((char*) buf, 1) != 1) {
			SPRINT("PPR Read CMD failed");
			err = -8;
			goto LOCK_REG_AND_EXIT;
		}
		usleep(50000);

		if (encoder_stream->receive_dt((char*) data, 2) != 2) {
			SPRINT("PPR Read Data failed");
			goto LOCK_REG_AND_EXIT;
		} else {
			unsigned short result = 0;
			char2short(data, &result);
			encoder.encoder_ppr = result;
		}

// Reading TRIG_REF & GEAR_RATIO
		buf[0] = TRIG_REF_READ_CMD;
		if (encoder_stream->send_dt((char*) buf, 1) != 1) {
			SPRINT("TR&GR Read CMD failed");
			err = -9;
			goto LOCK_REG_AND_EXIT;
		}
		usleep(50000);

		if (encoder_stream->receive_dt((char*) data, 2) != 2) {
			SPRINT("TR&GR Read Recv failed");
			err = -10;
			goto LOCK_REG_AND_EXIT;
		} else {
			unsigned short result = 0;
			char2short(data, &result);
			encoder.trigger_reference = result & 0x0001;
			int temp_gr = result & 0x0002;
			if (temp_gr == 0) {
				encoder.gear_ratio = 1;  // gear_ratio = 1:2
			} else if (temp_gr == 2) {
				encoder.gear_ratio = 0;  // gear_ratio = 1:1
			}
		}
	} else /* if WRITE mode */{
// Setting PPR
		buf[0] = PPR_WRITE_CMD;
		if (encoder_stream->send_dt((char*) buf, 1) != 1) {
			SPRINT("PPR Write CMD failed");
			err = -10;
			goto LOCK_REG_AND_EXIT;
		}
		usleep(50000);

		short PPR = encoder.encoder_ppr;
		unsigned char *temp;
		temp = (unsigned char*) &PPR;
		buf[0] = temp[1];
		buf[1] = temp[0];
		if (encoder_stream->send_dt((char*) buf, 2) != 2) {
			SPRINT("PPR Write Data failed");
			err = -12;
			goto LOCK_REG_AND_EXIT;
		}
		usleep(50000);

// Setting TRIG_REF & GEAR_RATIO
		buf[0] = TRIG_REF_WRITE_CMD;
		if (encoder_stream->send_dt((char*) buf, 1) != 1) {
			SPRINT("TRIG REF Write CMD failed");
			err = -13;
			goto LOCK_REG_AND_EXIT;
		}
		usleep(50000);

		buf[0] = 0x00;
		buf[1] = 0x00;
		if (encoder.trigger_reference == 1) {
			buf[1] = 0x01;
		}
		if (encoder.gear_ratio == 0) {
			buf[1] |= 0x02;
		}
		if (encoder_stream->send_dt((char*) buf, 2) != 2) {
			SPRINT("TRIG REF Write Data failed");
			err = -14;
			goto LOCK_REG_AND_EXIT;
		}
		usleep(50000);
	}

	LOCK_REG_AND_EXIT:
// Locking register
	buf[0] = FPGA_LOCK_REGISTER;
	if (encoder_stream->send_dt((char*) buf, 1) != 1) {
		SPRINT("Lock Reg CMD failed");
		err = -15;
		goto EXIT;
	}
	usleep(50000);

	buf[0] = LOCK_CMD_LOWER;
	buf[1] = LOCK_CMD_HIGHER;
	if (encoder_stream->send_dt((char*) buf, 2) != 2) {
		SPRINT("Unlock Reg CMD failed");
		err = -16;
		goto EXIT;
	}
	usleep(50000);

	EXIT: delete encoder_client;
	encoder_client = NULL;
	delete encoder_stream;
	encoder_stream = NULL;

	return err;
}

void char2short(unsigned char *pchar, unsigned short *pshort) {
	*pshort = (pchar[0] << 8) | pchar[1];
}

void exit_application(int signum) {
	char info[500];
	system("echo 777>/home/ubilinux/.shutdown");

	std::string cmd("echo ");
	cmd += std::to_string(app_parameters.no_of_fail);
	cmd += "> /home/ubilinux/.fail";
	system(cmd.c_str());

	std::string cmd1("echo ");
	cmd1 += std::to_string(app_parameters.no_of_pass);
	cmd1 += "> /home/ubilinux/.pass";
	system(cmd1.c_str());

	sprintf(info, "****** [Exit Signal: %d] Initiating APP Shutdown ******", signum);
	status_log << FileLogger::e_logType::INFO << info;

// calling threads to terminate
	program_running = false;
#ifdef NUERA
	cam.stop_capture();

	Set_Strobe_1_OFF();
	Set_SYS_R_LED_ON();
	Set_SYS_G_LED_OFF();
	Set_USR_R_LED_ON();
	Set_USR_G_LED_OFF();

	usleep(5000);
	Shut_Down_Gpio();
#endif

	while (cmd_thrd_running || img_thrd_running || data_thrd_running || spt_thrd_running)
		usleep(5000);

	exit_jpeg_encoder();
	exit_image_processing();

	status_log << FileLogger::e_logType::INFO << "Graceful Exit :)";

	exit(0);
}

int catch_err(int err) {
	error_catch_tried += 1;
	char err_msg[60];
	if (err < 0) {
		sprintf(err_msg, "Encountered an Error @ %d, ID: %d", error_catch_tried, err);
		struct error_log err_log;
		err_log.id = err;
		err_log.msg = err_msg;
		err_list.clear();
		err_list.push_back(err_log);

#ifdef NUERA
		if (err == (INIT_CAM_FAILED || START_CAPTURE_FAILED || SYS_XML_PARSE_FAILED || SYS_XML_NULL_DOC || SYS_XML_NULL_ROOT || SYS_XML_WRONG_ROOT || SYS_CONFIG_LOAD_FAILED ||
						APP_XML_PARSE_FAILED || APP_XML_NULL_DOC || APP_XML_NULL_ROOT || APP_XML_WRONG_ROOT || APP_CONFIG_LOAD_FAILED))
		Set_SYS_R_LED_ON();
		else
		Toggle_SYS_R_LED(500);
#endif
	}
	return err;
}

int opencv_error_handler(int status, const char *func_name, const char *err_msg, const char *file_name, int line, void*) {
// capture opencv errors/exceptions and display properly
	char info[500];

	sprintf(info, "[OpenCV Error/Exception]\nStatus: %d\nSource: %s\nMessage: %s", status, func_name, err_msg);
	std::cout << info << std::endl;

	update_status(info);

	return OPENCV_ERROR_EXCEPTION;
}
