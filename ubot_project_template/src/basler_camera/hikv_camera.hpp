/*
 * hikv_camera.hpp
 *
 *  Created on: 15-Sep-2019
 *      Author: guna007
 */

#ifndef HIKV_CAMERA_HPP_
#define HIKV_CAMERA_HPP_

#include <bits/stdc++.h>
#include <stdint.h>

#include <iostream>
#include <opencv2/opencv.hpp>

#include "MvCameraControl.h"
// using namespace std;
using namespace cv;

enum PixelFormat {
    Mono8 = 0x01080001,
    Mono10 = 0x01100003,
    Mono12 = 0x01100005,
    RGB8Packed = 0x02180014,
    BGR8Packed = 0x02180015,
    BayerRG8 = 0x01080009,
    BayerGB8 = 0x0108000A,
    BayerGB10 = 0x0110000e,
    BayerGB10Packed = 0x010C0028,
    BayerGB12 = 0x01100012,
    BayerGB12Packed = 0x010C002C,
};

enum ADCBitDepth {
    CS_Bits_12 = 3,
    CS_Bits_8 = 0,
    CA_Bits_12 = 0,
    CA_Bits_8 = 2,
};

enum LineNumber {
    Line_0 = 0,
    Line_1 = 1,
    Line_2 = 2,
    Line_5 = 12,
};

struct LineMode {
    static const unsigned int Input = 0;
    static const unsigned int Strobe = 8;
};

struct LineSource {
    static const unsigned int ExposureStartActive = 0;
    static const unsigned int AcquisitionStartActive = 1;
    static const unsigned int AcquisitionStopActive = 2;
    static const unsigned int FrameBurstStartActive = 3;
    static const unsigned int FrameBurstEndActive = 4;
    static const unsigned int SoftTriggerActive = 5;
    static const unsigned int HardTriggerActive = 6;
    static const unsigned int CounterActive = 7;
    static const unsigned int TimerActive = 8;
};

class HIKVCamera {
   public:
    HIKVCamera();
    ~HIKVCamera();
    int openCamera(int idx = 0);
    int openCamera(std::string serial_no);
    int closeCamera();
    int configureCapture(int capture_mode, uint16_t width, uint16_t height, uint16_t x_offset, uint16_t y_offset, bool ae_mode, float ae_time, int white_balance, int high_value, int low_value);
    int startCapture();
    int stopCapture();
    int getImage(Mat &img, int timeout = 200);
    int toggleline1(int timeout = 200);
    int toggleline2(int timeout = 200);
    static int list_devices(std::vector<std::pair<std::string, std::string>> &devices);
    PixelFormat pixelFormat;

   private:
    uint16_t width;
    uint16_t height;
    uint8_t *bufPtr;
    uint32_t format;
    void *dev_handle;
    bool isInitialized;
    size_t imgSize;
    bool isTrigged;
    bool isCapStarted;
    MV_FRAME_OUT_INFO_EX stImageInfo;
    std::string modelID;

    ADCBitDepth ADC_BitDepth;
//    PixelFormat pixelFormat;
    LineNumber TriggerLine;
    LineNumber NGLine;
    LineNumber StrobeLine;

    // ADCBitDepth ADC_BitDepth;
    // PixelFormat pixelFormat = PixelFormat::BayerRG8;
    // LineNumber TriggerLine = LineNumber::Line_0;
    // LineNumber NGLine = LineNumber::Line_2;
    // LineNumber StrobeLine = LineNumber::Line_1;

//    int NG_Line_Global;
};

#endif /* HIKV_CAMERA_HPP_ */
