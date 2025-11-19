/*
 * gaussianBlur3x3_simd.cpp
 *
 *  Created on: 08-Nov-2017
 *      Author: chrysolin
 */



#include <iostream>

#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#include "optimised_image_processing/include/gaussianBlur3x3_simd.hpp"

int gaussianBlur3x3_simd(cv::Mat& src, cv::Mat& dst)
{
  Simd::View<Simd::Allocator> src_view = src;
  Simd::View<Simd::Allocator> dst_view;

  dst.create(src.size(),src.type());
  dst_view = dst;

  Simd::GaussianBlur3x3(src_view, dst_view);

  return 0;
}
