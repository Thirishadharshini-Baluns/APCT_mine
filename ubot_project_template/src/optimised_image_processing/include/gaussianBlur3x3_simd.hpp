/*
 * gaussianBlur3x3_simd.hpp
 *
 *  Created on: 08-Nov-2017
 *      Author: chrysolin
 */

#ifndef INCLUDE_GAUSSIANBLUR3X3_SIMD_HPP_
#define INCLUDE_GAUSSIANBLUR3X3_SIMD_HPP_

#include <opencv2/core/core.hpp>
#define SIMD_OPENCV_ENABLE
#include "Simd/SimdLib.hpp"

/**
 * @function gaussianBlur3x3_simd
 */
int gaussianBlur3x3_simd(cv::Mat& src, cv::Mat& dst);


#endif /* INCLUDE_GAUSSIANBLUR3X3_SIMD_HPP_ */
