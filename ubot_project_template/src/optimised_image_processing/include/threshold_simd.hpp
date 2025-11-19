/*
 * threshold_simd.hpp
 *
 *  Created on: 06-Nov-2017
 *      Author: chrysolin
 */

#ifndef INCLUDE_THRESHOLD_SIMD_HPP_
#define INCLUDE_THRESHOLD_SIMD_HPP_

#include <opencv2/core/core.hpp>
#define SIMD_OPENCV_ENABLE
#include "Simd/SimdLib.hpp"

/**
 * @function threshold_simd
 * @brief Performs thresholding/binarization of grayscale image and gives binary image
 */
int threshold_simd(cv::Mat& src_grayscale_image, cv::Mat& dst_binary_image, int threshold,
	SimdCompareType comparison_type = SimdCompareGreater,
    int positive_value = 255, int negative_value = 0);

#endif /* INCLUDE_THRESHOLD_SIMD_HPP_ */
