#ifndef NUERA_COLOR_HPP_
#define NUERA_COLOR_HPP_

#include <opencv2/opencv.hpp>


struct bayer_coef{
	float r, g, b;
};

void cvtColor_mod(cv::InputArray _src, cv::OutputArray _dst, int dcn, int code, struct bayer_coef bcf);

#endif // NUERA_COLOR_HPP_
