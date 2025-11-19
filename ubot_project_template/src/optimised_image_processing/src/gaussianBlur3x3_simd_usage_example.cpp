/*
 * gaussianBlur3x3_simd_usage_example.cpp
 *
 *  Created on: 08-Nov-2017
 *      Author: chrysolin
 */

#include <iostream>
#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#include "optimised_image_processing/include/gaussianBlur3x3_simd.hpp"
#include "optimised_image_processing/include/usage_examples.hpp"

using namespace std;

int gaussianBlur3x3_simd_usage_example(void) {
        cout << "Hello World" << endl; /* prints Hello World */

        cv::Mat cv_img, cv_img_gauss;
        cv_img = cv::imread("/home/root/tiger_size1.jpg");

        gaussianBlur3x3_simd(cv_img, cv_img_gauss);

        imshow("Input", cv_img);
        cv::waitKey(0);
        cv::destroyWindow("Input");
        imshow("Output", cv_img_gauss);
        cv::waitKey(0);

        return 0;
}

/*
 * More than 4x increase in speed can be observed
 */
int gaussianBlur3x3_simd_vs_opencv(void) {
        cout << "Hello World" << endl; /* prints Hello World */

        cv::Mat cv_img, cv_img_gauss, cv_img_cv_gauss;
        cv_img = cv::imread("/home/root/tiger_size1.jpg");

        double t1, t2;
        t1 = GetTime();
        gaussianBlur3x3_simd(cv_img, cv_img_gauss);
        t2 = GetTime();
		cout << "Time taken simd gaussian blur: " << (t2-t1)*1000 << "ms" << endl;

        t1 = GetTime();
        cv::GaussianBlur(cv_img, cv_img_cv_gauss, cv::Size(3,3), 0);
        t2 = GetTime();
		cout << "Time taken opencv gaussian blur : " << (t2-t1)*1000 << "ms" << endl;

#if 0
        imshow("Input", cv_img);
        cv::waitKey(0);
        cv::destroyWindow("Input");
        imshow("Output Simd", cv_img_gauss);
        cv::waitKey(0);
        imshow("Output Opencv", cv_img_cv_gauss);
        cv::waitKey(0);
#endif
        return 0;
}




