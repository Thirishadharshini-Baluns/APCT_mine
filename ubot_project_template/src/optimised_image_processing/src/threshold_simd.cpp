/*
 * threshold_simd.cpp
 *
 *  Created on: 06-Nov-2017
 *      Author: chrysolin
 */

#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#include "optimised_image_processing/include/threshold_simd.hpp"

/*
 * recommended use : only CV_U8C1
 */
int threshold_simd(cv::Mat& src_grayscale_image, cv::Mat& dst_binary_image, int threshold,
	SimdCompareType comparison_type,
    int positive_value, int negative_value)
{
  // No need to assert since Simd library does a round of assert in Binarization function

  Simd::View<Simd::Allocator> grayscale_view;
  grayscale_view = src_grayscale_image; //OpenCV Mat to Simd View

  dst_binary_image.create(src_grayscale_image.size(), src_grayscale_image.type());

  // Simd Thresholding
  Simd::View<Simd::Allocator> binary_view;
  binary_view = dst_binary_image;
  Simd::Binarization(grayscale_view, threshold, positive_value, negative_value, binary_view, comparison_type);

  return 0;
}
