/*MvCameraControl
 * hikv_camera.cpp
 *
 *  Created on: 15-Sep-2019
 *      Author: guna007
 */

#include "hikv_camera.hpp"
unsigned char *mfgname = NULL;

MV_CC_DEVICE_INFO_LIST find_devices() {
	MV_CC_DEVICE_INFO_LIST stDeviceList;
	memset(&stDeviceList, 0, sizeof(MV_CC_DEVICE_INFO_LIST));

	MV_CC_EnumDevices(MV_GIGE_DEVICE | MV_USB_DEVICE, &stDeviceList);

	return stDeviceList;
}

int HIKVCamera::list_devices(std::vector<std::pair<std::string, std::string>> &devices) {
	int ret = 0;
	MV_CC_DEVICE_INFO_LIST stDeviceList = find_devices();

	if (stDeviceList.nDeviceNum > 0) {
		for (unsigned int i = 0; i < stDeviceList.nDeviceNum; i++)
			devices.emplace_back(std::string((const char*) stDeviceList.pDeviceInfo[0]->SpecialInfo.stUsb3VInfo.chSerialNumber), std::string((const char*) stDeviceList.pDeviceInfo[0]->SpecialInfo.stUsb3VInfo.chModelName));
	} else {
		ret = -1;
	}

	return ret;
}

HIKVCamera::HIKVCamera() {
	bufPtr = NULL;
	dev_handle = NULL;
	isInitialized = false;
	isTrigged = false;
	format = 0;
	imgSize = 0;
	width = 0;
	height = 0;
	isCapStarted = false;
}

int HIKVCamera::openCamera(int index) {
	int ret = 0;
	std::cout << "OpenCamera:" << ret << std::endl;
	MV_CC_DEVICE_INFO_LIST stDeviceList = find_devices();
	ret = MV_CC_CreateHandle(&dev_handle, stDeviceList.pDeviceInfo[index]);
	if (ret == MV_OK) {
		ret = MV_CC_OpenDevice(dev_handle);
		std::cout << "MFG name  :" << stDeviceList.pDeviceInfo[0]->SpecialInfo.stGigEInfo.chManufacturerName << std::endl;
		modelID = std::string(reinterpret_cast<const char*>(stDeviceList.pDeviceInfo[0]->SpecialInfo.stUsb3VInfo.chModelName));
		modelID = modelID.substr(3, 2);
		std::cout << "ModelID   :" << modelID << std::endl;
		mfgname = stDeviceList.pDeviceInfo[0]->SpecialInfo.stGigEInfo.chManufacturerName;
	}
	return ret;
}

int HIKVCamera::openCamera(std::string serial_no) {
	int ret = -1;
	std::cout << "OpenCamera:" << ret << std::endl;
	MV_CC_DEVICE_INFO_LIST stDeviceList = find_devices();
	// mfgname = ((char*) stDeviceList.pDeviceInfo[0]->SpecialInfo.stUsb3VInfo.chManufacturerName);
	for (unsigned int i = 0; i < stDeviceList.nDeviceNum; i++) {
		if (strcmp((const char*) stDeviceList.pDeviceInfo[i]->SpecialInfo.stUsb3VInfo.chSerialNumber, serial_no.c_str()) == 0) {
			ret = MV_CC_CreateHandle(&dev_handle, stDeviceList.pDeviceInfo[i]);
			if (ret == MV_OK) {
				ret = MV_CC_OpenDevice(dev_handle);
			}
			break;
		}
	}

	return ret;
}

int HIKVCamera::configureCapture(int capture_mode, uint16_t width, uint16_t height, uint16_t x_offset, uint16_t y_offset, bool ae_mode, float ae_time, int white_balance, int high_value, int low_value) {
	int ret = 0;
	assert(dev_handle != NULL);

	pixelFormat = PixelFormat::BayerRG8;
//	pixelFormat = PixelFormat::BayerGB12;
	TriggerLine = LineNumber::Line_0;
	NGLine = LineNumber::Line_2;
	StrobeLine = LineNumber::Line_1;

	if (modelID == "CS") {
		ADC_BitDepth = ADCBitDepth::CS_Bits_8;
		pixelFormat = PixelFormat::BayerGB8;
	} else if (modelID == "CA") {
		ADC_BitDepth = ADCBitDepth::CA_Bits_8;
	} else if (modelID == "CB") {
		pixelFormat = PixelFormat::BayerGB8;
		TriggerLine = LineNumber::Line_2;
		NGLine = LineNumber::Line_5;
	}
//    NG_Line_Global = (int)NGLine;
//    pixel_format = (int)pixelFormat;
//    std::cout<<"Hikcam.pixel_format:"<<pixel_format<<std::endl;
//    std::cout<<"pixelFormat:"<<(int)pixelFormat<<std::endl;
//    std::cout<<"pixelFormat:"<<(uint)pixelFormat<<std::endl;

	isTrigged = capture_mode == 1;

	ret = MV_CC_SetIntValue(dev_handle, "OffsetX", 0);
	std::cout << "returnValue:" << ret << " OffsetX:" << 0 << std::endl;

	ret = MV_CC_SetIntValue(dev_handle, "OffsetY", 0);
	std::cout << "returnValue:" << ret << " OffsetY:" << 0 << std::endl;

	ret = MV_CC_SetIntValue(dev_handle, "Width", width);
	std::cout << "returnValue:" << ret << " Width:" << width << std::endl;

	ret = MV_CC_SetIntValue(dev_handle, "Height", height);
	std::cout << "returnValue:" << ret << " Height:" << height << std::endl;

	ret = MV_CC_SetIntValue(dev_handle, "OffsetX", x_offset);
	std::cout << "returnValue:" << ret << " OffsetX:" << x_offset << std::endl;

	ret = MV_CC_SetIntValue(dev_handle, "OffsetY", y_offset);
	std::cout << "returnValue:" << ret << " OffsetY:" << y_offset << std::endl;

	if (modelID != "CB") {
		ret = MV_CC_SetEnumValue(dev_handle, "ADCBitDepth", (unsigned int) ADC_BitDepth);  // For 2 - 8bit depth, 0 - 12bit
		std::cout << "returnValue:" << ret << " ADCBitDepth:" << (unsigned int) ADC_BitDepth << std::endl;
	} else {
		std::cout << "ADCBitDepth can't be assigned" << std::endl;
	}
	ret = MV_CC_SetEnumValue(dev_handle, "PixelFormat", (unsigned int) pixelFormat);  // RGB8-0x02180014 BayerRG8 - 0x01080009  BayerBG8 - 0x0108000A
	std::cout << "returnValue:" << ret << " PixelFormat:0X" << std::hex << (unsigned int) pixelFormat << std::dec << std::endl;

	ret = MV_CC_SetBoolValue(dev_handle, "AcquisitionFrameRateEnable", 0);
	std::cout << "returnValue:" << ret << " AcquisitionFrameRateEnable:0" << std::endl;

	ret = MV_CC_SetFloatValue(dev_handle, "ExposureTime", ae_time * 1000);
	std::cout << "returnValue:" << ret << " ExposureTime:" << ae_time << std::endl;

	ret = MV_CC_SetFloatValue(dev_handle, "Gain", 12.0);
	std::cout << "returnValue:" << ret << " Gain:12.0" << std::endl;

	ret = MV_CC_SetEnumValue(dev_handle, "BalanceWhiteAuto", white_balance);  // Continuous
	std::cout << "returnValue:" << ret << " BalanceWhiteAuto:" << white_balance << std::endl;

	if (isTrigged) {
		ret += MV_CC_SetEnumValue(dev_handle, "TriggerMode", 1);
		std::cout << "returnValue:" << ret << " TriggerMode:1" << std::endl;

		ret += MV_CC_SetEnumValue(dev_handle, "TriggerSource", (unsigned int) TriggerLine);
		std::cout << "returnValue:" << ret << " TriggerSource:" << (unsigned int) TriggerLine << std::endl;
		if (modelID != "CB") {
			ret += MV_CC_SetEnumValue(dev_handle, "SensorShutterMode", 1);  // Global reset
			std::cout << "returnValue:" << ret << " SensorShutterMode:1" << std::endl;
		} else {
			std::cout << "SensorShutterMode Not Available" << std::endl;
		}
	} else {
		ret = MV_CC_SetEnumValue(dev_handle, "TriggerMode", 0);
		std::cout << "returnValue:" << ret << " TriggerMode:0" << std::endl;
	}

	if (modelID != "CB") {
		// For setting line1 high
		ret = MV_CC_SetEnumValue(dev_handle, "LineSelector", (unsigned int) StrobeLine);  // 1 line 1, 2 line 2 // ITC GooD signal
		std::cout << "returnValue:" << ret << " LineSelector:" << (unsigned int) StrobeLine << std::endl;

		ret = MV_CC_SetEnumValue(dev_handle, "LineMode", 8);  // input, 8-strobe
		std::cout << "returnValue:" << ret << " LineMode:8" << std::endl;

		ret = MV_CC_SetBoolValue(dev_handle, "LineInverter", 0);  // Invert the line
		std::cout << "returnValue:" << ret << " LineInverter:0" << std::endl;

		ret = MV_CC_SetBoolValue(dev_handle, "StrobeEnable", 1);  // Enable strobe
		std::cout << "returnValue:" << ret << " StrobeEnable:1" << std::endl;

		ret = MV_CC_SetEnumValue(dev_handle, "LineSource", 5);  // 5-Software trigger Active
		std::cout << "returnValue:" << ret << " LineSource:5" << std::endl;

		ret = MV_CC_SetIntValue(dev_handle, "StrobeLineDuration", 1000000);  // Enable strobe duration o/p on time
		std::cout << "returnValue:" << ret << " StrobeLineDuration:" << high_value * 500 << std::endl;

		ret = MV_CC_SetIntValue(dev_handle, "StrobeLineDelay", 0);  // Enable delay 50
		std::cout << "returnValue:" << ret << " StrobeLineDelay:" << 0 << std::endl;
	} else {
		std::cout << "Strobe For Blinking Not Applicable" << std::endl;
	}

	// For setting line2 high
	ret = MV_CC_SetEnumValue(dev_handle, "LineSelector", (unsigned int) NGLine);  // 1 line 1, 2 line 2 // ITC NG? Rejection signal
	std::cout << "returnValue:" << ret << " LineSelector:" << (unsigned int) NGLine << std::endl;

	ret = MV_CC_SetEnumValue(dev_handle, "LineMode", 8);  // input, 8-strobe
	std::cout << "returnValue:" << ret << " LineMode:8" << std::endl;
	if (modelID != "CB") {
		ret = MV_CC_SetBoolValue(dev_handle, "LineInverter", 0);  // Invert the line
		std::cout << "returnValue:" << ret << " LineInverter:" << 0 << std::endl;
	} else {
		ret = MV_CC_SetBoolValue(dev_handle, "LineInverter", 1);  // Invert the line
		std::cout << "returnValue:" << ret << " LineInverter:" << 1 << std::endl;
	}
	ret = MV_CC_SetBoolValue(dev_handle, "StrobeEnable", 1);  // Enable strobe
	std::cout << "returnValue:" << ret << " StrobeEnable:1" << std::endl;

	ret = MV_CC_SetEnumValue(dev_handle, "LineSource", 5);  // 5-Software trigger Active
	std::cout << "returnValue:" << ret << " LineSource:5" << std::endl;

	ret = MV_CC_SetIntValue(dev_handle, "StrobeLineDuration", low_value * 500);  // Enable strobe duration o/p on time
	std::cout << "returnValue:" << ret << " StrobeLineDuration:" << low_value * 500 << std::endl;

	ret = MV_CC_SetIntValue(dev_handle, "StrobeLineDelay", 0);  // Enable delay 50
	std::cout << "returnValue:" << ret << " StrobeLineDelay:" << 0 << std::endl;

	MVCC_INTVALUE stParam;
	ret = MV_CC_GetIntValue(dev_handle, "PayloadSize", &stParam);
	imgSize = stParam.nCurValue;

	memset(&stImageInfo, 0, sizeof(MV_FRAME_OUT_INFO_EX));
	bufPtr = (unsigned char*) malloc(sizeof(unsigned char) * imgSize);

	isInitialized = true;
	return ret;
}

int HIKVCamera::toggleline2(int timeout) {
	int ret = 0;
	// set line 2 toggle
//	std::cout << "FailOutLine2:" << (unsigned int) NGLine << std::endl;
	ret += MV_CC_SetEnumValue(dev_handle, "LineSelector", (unsigned int) NGLine);         // 1 line 1, 2 line 2
	ret += MV_CC_SetCommandValue(dev_handle, "LineTriggerSoftware");  // Software trigger o/p
	return ret;
}
int HIKVCamera::toggleline1(int timeout) {
	int ret = 0;
	if (modelID != "CB") {
		// set line 1 toggle
		ret += MV_CC_SetEnumValue(dev_handle, "LineSelector", (unsigned int) StrobeLine);         // 1 line 1, 2 line 2
		ret += MV_CC_SetCommandValue(dev_handle, "LineTriggerSoftware");  // Software trigger o/p
	}
	return ret;
}

int HIKVCamera::startCapture() {
	assert(isInitialized != false);
	int ret = 0;
	ret = MV_CC_StartGrabbing(dev_handle);
	if (ret == MV_OK) {
		isCapStarted = true;
	}
	return ret;
}

int HIKVCamera::stopCapture() {
	if (!isCapStarted) {
		return 0;
	}
	int ret = 0;
	ret = MV_CC_StopGrabbing(dev_handle);
	if (ret == MV_OK) {
		isCapStarted = false;
	}
	return ret;
}

int HIKVCamera::closeCamera() {
	int ret = 0;
	if (bufPtr != NULL) {
		free(bufPtr);
		bufPtr = NULL;
	}
	ret = MV_CC_DestroyHandle(dev_handle);
	isInitialized = ret != MV_OK;
	return ret;
}

int HIKVCamera::getImage(Mat &img, int timeout) {
	int ret = -1;
	assert(isCapStarted != false);

	ret = MV_CC_GetOneFrameTimeout(dev_handle, bufPtr, imgSize, &stImageInfo, 500);
	if (ret == MV_OK) {
		img = Mat(stImageInfo.nHeight, stImageInfo.nWidth, CV_8UC1);
//		img = Mat(stImageInfo.nHeight, stImageInfo.nWidth, CV_16UC3);
		memcpy(img.data, bufPtr, imgSize);
		ret = 0;
	} else {
		bool dev_status = MV_CC_IsDeviceConnected(dev_handle);
		if (dev_status) {
//            printf("Cap timeout..\n");
			ret = 1;
		} else {
			printf("Device Disconnected..\n");
			ret = -1;
		}
	}
	std::cout << "Type: " << img.type() << std::endl;
	std::cout << "Depth: " << img.depth() << std::endl;
	std::cout << "Channels: " << img.channels() << std::endl;

	return ret;
}

HIKVCamera::~HIKVCamera() {
	stopCapture();
	closeCamera();
}
