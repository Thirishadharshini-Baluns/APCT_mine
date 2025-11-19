/*
 * basler_camera.hpp
 *
 *  Created on: 27-Jan-2019
 *      Author: guna007
 */

#ifndef BASLER_CAMERA_HPP_
#define BASLER_CAMERA_HPP_

#include <stdint.h>
#include <opencv2/opencv.hpp>
#include <pylon/PylonIncludes.h>

class BaslerCamera
{

public:
	BaslerCamera(bool _isSingleCamera);
	~BaslerCamera();
	int openCamera(int idx = 0);
	int closeCamera();
	int configureCapture(int capture_mode, uint16_t width, uint16_t height,
      uint16_t x_offset, uint16_t y_offset, bool ae_mode, float ae_time, bool white_balance);
	int startCapture();
	int stopCapture();
	int getImage(cv::Mat&);
	GenApi::INodeMap *getNodeMap();

private:
	bool isSingleCamera;
	bool isCaptureAlive;
	Pylon::CTlFactory *TlFactory;
	Pylon::IPylonDevice *Camera;
	Pylon::IStreamGrabber *StreamGrabber;
	uint16_t width = 640;
	uint16_t height = 480;
	uint8_t *bufPtr;
	bool isInitialized = false;
	size_t imgSize = 0;
	Pylon::StreamBufferHandle hBuffer = NULL;
	bool isTrigged = false;
};

class PylonAutoInitTerm
{
public:
    PYLONBASE_API PylonAutoInitTerm(void)
    {
      Pylon::PylonInitialize();
    }

    PYLONBASE_API ~PylonAutoInitTerm(void)
    {
      Pylon::PylonTerminate();
    }
private:
    // unimplemented new operator to prevent creation on the heap which is a bad idea.
    // This object must be created in the local stack frame (see sample above)
    void* operator new(size_t);

};

#endif /* BASLER_CAMERA_HPP_ */
