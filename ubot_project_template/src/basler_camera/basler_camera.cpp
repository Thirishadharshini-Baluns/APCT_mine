/*
 * basler_camera.cpp
 *
 *  Created on: 27-Jan-2019
 *      Author: guna007
 */

#include "basler_camera.hpp"

#include <stdlib.h>
#include <iostream>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <sys/mman.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>
#include <linux/videodev2.h>
#include <fcntl.h>
#include <errno.h>
#include <stack>
#include <pthread.h>
#include <thread>
#include <mutex>
#include <poll.h>
#include <opencv2/opencv.hpp>
#include <pylon/PylonIncludes.h>

using namespace std;
using namespace cv;
using namespace Pylon;
using namespace GenApi;
using namespace GenICam;


BaslerCamera::BaslerCamera(bool _isSingleCamera = true)
                                :isSingleCamera(_isSingleCamera) {

  if(isSingleCamera) {
		PylonInitialize();
	} else {
		cout << "Please create a member of PylonAutoInitTerm() in the main function\n";
		cout << "Pylon won't work unless this is done\n";
	}
	Camera = NULL;
	bufPtr = NULL;
	StreamGrabber = NULL;
	TlFactory = NULL;
	isCaptureAlive = false;
}

BaslerCamera::~BaslerCamera() {
	if(isSingleCamera) {
		PylonTerminate();
	}
}

int BaslerCamera::openCamera(int idx) {
	TlFactory = &CTlFactory::GetInstance();

	// Get all attached cameras and exit the application if no camera is found.
	DeviceInfoList_t devices;
	if(0 == TlFactory->EnumerateDevices(devices)) {
		cerr << "No camera present!" << endl;
		return -1;
	}
	Camera = TlFactory->CreateDevice(devices[ idx ]);

	Camera->Open();
	return 0;
}

INodeMap* BaslerCamera::getNodeMap() {
	return Camera->GetNodeMap();
}

int BaslerCamera::closeCamera() {
  Camera->Close();

  // Delete camera object.
  TlFactory->DestroyDevice(Camera);

	return 0;
}

int BaslerCamera::configureCapture(int capture_mode, uint16_t width, uint16_t height,
		                  uint16_t x_offset, uint16_t y_offset, bool ae_mode, float ae_time, bool white_balance) {

	INodeMap *Control = Camera->GetNodeMap();
	// Get the AOI and payload size objects.
	CIntegerPtr Width = Control->GetNode("Width");
	CIntegerPtr Height = Control->GetNode("Height");
	CIntegerPtr PayloadSize = Control->GetNode("PayloadSize");

  CEnumerationPtr pixelFormat(Control->GetNode("PixelFormat"));
  pixelFormat->FromString("BayerGR8");//BayerBG8

  if(((x_offset + width) <= 1280) && ((y_offset + height) <= 960)) {
    //Setting sensor size
    Width->SetValue(width);
    Height->SetValue(height);

    CIntegerPtr(Control->GetNode("OffsetX"))->SetValue(x_offset);
    CIntegerPtr(Control->GetNode("OffsetY"))->SetValue(y_offset);

    cout << "Width  :" << width << endl;
    cout << "Height  :" << height << endl;
  }

	if(capture_mode) {
		CEnumerationPtr triggerSelector(Control->GetNode("TriggerSelector"));
		//Disable frame start trigger if available.
		GenApi::IEnumEntry* frameStart = triggerSelector->GetEntryByName("FrameStart");
		if(frameStart && GenApi::IsAvailable( frameStart)) {
			triggerSelector->FromString("FrameStart");
			CEnumerationPtr(Control->GetNode("TriggerMode"))->FromString("On");
			CEnumerationPtr(Control->GetNode("TriggerSource"))->FromString("Line1");
			CEnumerationPtr(Control->GetNode("TriggerActivation"))->FromString("RisingEdge");
		}
		isTrigged = true;
	} else {
		CEnumerationPtr(Control->GetNode("AcquisitionMode"))->FromString("Continuous");
		CEnumerationPtr triggerSelector(Control->GetNode("TriggerSelector"));
		//Disable frame start trigger if available.
		GenApi::IEnumEntry* frameStart = triggerSelector->GetEntryByName("FrameStart");
		if(frameStart && GenApi::IsAvailable( frameStart)) {
			CEnumerationPtr(Control->GetNode("TriggerMode"))->FromString("Off");
		}
	}
	CIntegerPtr limit(Control->GetNode("DeviceLinkThroughputLimit"));
	if(IsWritable(limit)) {
		limit->SetValue(40000000);
	}
	CIntegerPtr maxTransferSize(Control->GetNode("MaxTransferSize"));
	if(IsWritable (maxTransferSize)) {
		maxTransferSize->SetValue(65536);
	}

	//Set Frame rate
  CBooleanPtr frameRateEnable(Control->GetNode("AcquisitionFrameRateEnable"));
  if(IsWritable (frameRateEnable)) {
    frameRateEnable->SetValue(1);
  }
  CFloatPtr frameRate(Control->GetNode("AcquisitionFrameRate"));
  if(IsWritable (frameRate)) {
    frameRate->SetValue(30);
  }

    //Enabling flash output
	CEnumerationPtr LineSelector(Control->GetNode("Line2"));
	// Select the Flash Window signal as the source signal for Line 2
	CEnumerationPtr(Control->GetNode("LineSelector"))->FromString("Line2");
	CBooleanPtr(Control->GetNode("LineInverter"))->SetValue(true);
	CEnumerationPtr(Control->GetNode("LineMode"))->FromString("Output");
	CEnumerationPtr(Control->GetNode("LineSource"))->FromString("ExposureActive");
//
//	// Select auto function ROI 2
//	CEnumerationPtr(Control->GetNode("AutoFunctionROISelector"))->FromString("ROI2");
//	// Enable the Balance White Auto auto function
//	// for the auto function ROI selected
//	CBooleanPtr(Control->GetNode("AutoFunctionROIUseWhiteBalance"))->SetValue(true);
if (white_balance)
{

	CFloatPtr(Control->GetNode("AutoGainLowerLimit"))->SetValue(1);
	CFloatPtr(Control->GetNode("AutoGainUpperLimit"))->SetValue(18);
	// Specify the target value
	CFloatPtr(Control->GetNode("AutoTargetBrightness"))->SetValue(0.8);
	CEnumerationPtr(Control->GetNode("GainAuto"))->FromString("Continuous");
	// Enable Balance White Auto by setting the operating mode to Continuous
	CEnumerationPtr(Control->GetNode("BalanceWhiteAuto"))->FromString("Continuous");
}
else
{
CEnumerationPtr(Control->GetNode("BalanceWhiteAuto"))->FromString("Off");
CEnumerationPtr(Control->GetNode("GainAuto"))->FromString("Off");
// Set the gain to 4.2 dB
CFloatPtr(Control->GetNode("Gain"))->SetValue(14);
}

//else
//{	// Enable Balance White Auto by setting the operating mode to Continuous
//	CEnumerationPtr(Control->GetNode("BalanceWhiteAuto"))->FromString("Off");
//	}

	//Enable Auto exposure
	if(ae_mode) {
		CEnumerationPtr(Control->GetNode("ExposureAuto"))->FromString("Once");
	} else {
    CEnumerationPtr(Control->GetNode("ExposureAuto"))->FromString("Off");
    //Set exposure time
    CEnumerationPtr(Control->GetNode("ExposureMode"))->FromString("Timed");
    float exp_timeus = ae_time * 1000;
    if(exp_timeus > 50000) {//Greater than 3ms
      exp_timeus = 50000;//To protect the LED flashing , heat generation
    }
    cout <<"exposure time: "<< exp_timeus << endl;
    CIntegerPtr(Control->GetNode("ExposureTimeRaw"))->SetValue(exp_timeus);
  }

	imgSize = (size_t)(PayloadSize->GetValue());
	bufPtr = new uint8_t[imgSize];
	isInitialized = true;

	return 0;
}

int BaslerCamera::startCapture() {
	if(!isInitialized) {
		return -1;
	}
	StreamGrabber = Camera->GetStreamGrabber(0);

	StreamGrabber->Open();

	INodeMap *StreamParameters = StreamGrabber->GetNodeMap();
	// We won't use image buffers greater than ImageSize.

	CIntegerPtr(StreamParameters->GetNode("MaxBufferSize"))->SetValue(imgSize);

	// We won't queue more than one image buffer at a time.
	CIntegerPtr(StreamParameters->GetNode("MaxNumBuffer"))->SetValue(10);

	// Allocate all resources for grabbing. Critical parameters like image
	// size now must not be changed until FinishGrab() is called.
	StreamGrabber->PrepareGrab();

	// Buffers used for grabbing must be registered at the stream grabber.
	// The registration returns a handle to be used for queuing the buffer.
	hBuffer = StreamGrabber->RegisterBuffer((void*)bufPtr, imgSize);

	// Put the buffer into the grab queue for grabbing.
	StreamGrabber->QueueBuffer(hBuffer, NULL);

	INodeMap *Control = Camera->GetNodeMap();
	CCommandPtr(Control->GetNode("AcquisitionStart"))->Execute();

	isCaptureAlive = true;

	return 0;
}

int BaslerCamera::stopCapture() {
	isTrigged = false;
	isCaptureAlive = false;

	//Cancel the queued buffer
	StreamGrabber->CancelGrab();

	// Get all buffers back.
	for (GrabResult r; StreamGrabber->RetrieveResult(r););

	// You must deregister the buffers before freeing the memory.
  StreamGrabber->DeregisterBuffer(hBuffer);

  // Free all resources used for grabbing.
  StreamGrabber->FinishGrab();

  // Close stream grabber.
  StreamGrabber->Close();

	delete []bufPtr;
	return 0;
}

int BaslerCamera::getImage(Mat &img) {
  if(isCaptureAlive) {
    if(StreamGrabber->GetWaitObject().Wait(1000)) {
      GrabResult Result;
      StreamGrabber->RetrieveResult(Result);
      if(Result.Succeeded()) {
        // Get the pointer to the image buffer.
        img = Mat(Result.GetSizeY(), Result.GetSizeX(), CV_8UC1, Result.Buffer());
        Result.GetPayloadType();
        cvtColor(img, img, COLOR_BayerGR2RGB);//BayerGR8
        StreamGrabber->QueueBuffer(Result.Handle(), NULL);
        return 0;
      } else {
        StreamGrabber->QueueBuffer(hBuffer, NULL);
        cout << "err: " << Result.GetErrorDescription() << "\n";
        return -1;
      }
    } else {
      cout << "Timeout happened\n";
      return -2;
    }
  }
  return -3;
}
