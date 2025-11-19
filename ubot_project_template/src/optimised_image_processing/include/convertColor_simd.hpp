/*
 * convertColor_simd.hpp
 *
 *  Created on: 08-Nov-2017
 *      Author: chrysolin
 */

#ifndef INCLUDE_CONVERTCOLOR_SIMD_HPP_
#define INCLUDE_CONVERTCOLOR_SIMD_HPP_

#include <opencv2/core/core.hpp>
#define SIMD_OPENCV_ENABLE
#include "Simd/SimdLib.hpp"

/**
 * @function convertColor_simd
 * @brief Converts BGR image to Grayscale.
 */
int convertColor_simd(cv::Mat& src, cv::Mat& dst);

#endif /* INCLUDE_CONVERTCOLOR_SIMD_HPP_ */
