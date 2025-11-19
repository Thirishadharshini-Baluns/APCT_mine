/*
 * threshold_simd_usage_example.cpp
 *
 *  Created on: 06-Nov-2017
 *      Author: chrysolin
 */


#include <iostream>
#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#include "optimised_image_processing/include/threshold_simd.hpp"
#include "optimised_image_processing/include/usage_examples.hpp"

using namespace std;

int threshold_simd_usage_example(void)
{
        cv::Mat cv_img;
        cv_img = cv::imread("/home/root/tiger_size1.jpg");
        cv::Mat cv_img_gray;
        cv::cvtColor(cv_img, cv_img_gray, CV_BGR2GRAY);

        cv::Mat cv_img_bw;
        threshold_simd(cv_img_gray, cv_img_bw, 127, SimdCompareGreater, 255, 0);

        imshow("grayscale image", cv_img_gray);
        cv::waitKey(0);
        cv::destroyWindow("grayscale image");
        imshow("black and white image", cv_img_bw);
        cv::waitKey(0);

        return 0;
}

/*
 * Increase in speed can be observed
 */
int threshold_simd_vs_opencv(void)
{
        cv::Mat cv_img;
        cv_img = cv::imread("/home/root/tiger_size1.jpg");
        cv::Mat cv_img_gray;
        cv::cvtColor(cv_img, cv_img_gray, CV_BGR2GRAY);

        double t1, t2;
        t1 = GetTime();
        cv::Mat cv_img_bw;
        threshold_simd(cv_img_gray, cv_img_bw, 127, SimdCompareGreater, 255, 0);
        t2 = GetTime();
		cout << "Time taken simd thresholding: " << (t2-t1)*1000 << "ms" << endl;

		t1 = GetTime();
		cv::Mat cv_img_cv_bw;
		cv::threshold(cv_img_gray, cv_img_cv_bw, 127, 255, CV_THRESH_BINARY);
		t2 = GetTime();
		cout << "Time taken opencv thresholding: " << (t2-t1)*1000 << "ms" << endl;

#if 0
        imshow("grayscale image", cv_img_gray);
        cv::waitKey(0);
        cv::destroyWindow("grayscale image");
        imshow("black and white image simd", cv_img_bw);
        cv::waitKey(0);
        imshow("black and white image opencv", cv_img_cv_bw);
        cv::waitKey(0);
#endif

        return 0;
}
