/*
 * convertColor_simd.cpp
 *
 *  Created on: 08-Nov-2017
 *      Author: chrysolin
 */

#include <iostream>

#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#include "optimised_image_processing/include/convertColor_simd.hpp"

typedef enum
{
GRAY8_TO_BGRA32,
GRAY8_TO_BGR24,
BGRA32_TO_GRAY8,
BGRA32_TO_BGR24,
BGR24_TO_GRAY8,
BGR24_TO_BGRA32
}ColorConversionCode;

/*
 * 1. Input Mat's depth should be 8
 * 2. Can remove comments around argument 3 (color_cvt_code) and test for
 * conversions other than BGR24_TO_GRAY8. In this case, the function cam
 * support all conversions between Gray8, Bgr24 and Bgra32 image formats.
 */
int convertColor_simd(cv::Mat& src, cv::Mat& dst/*, ColorConversionCode color_cvt_code = BGR24_TO_GRAY8*/)
{
  Simd::View<Simd::Allocator> src_view = src;
  Simd::View<Simd::Allocator> dst_view;

  ColorConversionCode color_cvt_code = BGR24_TO_GRAY8;

  int dst_type;
  switch(color_cvt_code)
  {
  case BGRA32_TO_GRAY8:
  case BGR24_TO_GRAY8:
	  dst_type = CV_8UC1;
	  break;
  case GRAY8_TO_BGR24:
  case BGRA32_TO_BGR24:
	  dst_type = CV_8UC3;
	  break;
  case GRAY8_TO_BGRA32:
  case BGR24_TO_BGRA32:
	  dst_type = CV_8UC4;
	  break;
  default:
	  return -1;
  }

  dst.create(src.rows, src.cols, dst_type);
  dst_view = dst;

  Simd::Convert(src_view, dst_view);

  return 0;
}


