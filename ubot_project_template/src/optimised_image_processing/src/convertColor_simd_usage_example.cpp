/*
 * convertColor_simd_usage_example.cpp
 *
 *  Created on: 08-Nov-2017
 *      Author: chrysolin
 */

#include <iostream>
#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#include "optimised_image_processing/include/convertColor_simd.hpp"
#include "optimised_image_processing/include/usage_examples.hpp"

using namespace std;

int convertColor_simd_usage_example(void) {
        cout << "Hello World" << endl; /* prints Hello World */

        cv::Mat cv_img, cv_img_gray;
        cv_img = cv::imread("/home/root/tiger_size1.jpg");

        convertColor_simd(cv_img, cv_img_gray);

        imshow("Input", cv_img);
        cv::waitKey(0);
        cv::destroyWindow("Input");
        imshow("Output", cv_img_gray);
        cv::waitKey(0);

        return 0;
}

/*
 * More than 2x increase in speed can be observed
 */
int convertColor_simd_vs_opencv(void) {
        cout << "Hello World" << endl; /* prints Hello World */

        cv::Mat cv_img, cv_img_gray, cv_img_cv_gray;
        cv_img = cv::imread("/home/root/tiger_size1.jpg");

        double t1, t2;
        t1 = GetTime();
        convertColor_simd(cv_img, cv_img_gray);
        t2 = GetTime();
		cout << "Time taken simd convert color: " << (t2-t1)*1000 << "ms" << endl;

        t1 = GetTime();
        cv::cvtColor(cv_img, cv_img_cv_gray, CV_BGR2GRAY);
        t2 = GetTime();
		cout << "Time taken opencv convert color : " << (t2-t1)*1000 << "ms" << endl;

#if 0
        imshow("Input", cv_img);
        cv::waitKey(0);
        cv::destroyWindow("Input");
        imshow("Output Simd", cv_img_gray);
        cv::waitKey(0);
        imshow("Output Opencv", cv_img_cv_gray);
        cv::waitKey(0);
#endif
        return 0;
}






