#include "pattern_match.hpp"

#include <iostream>
#include <vector>
#include <opencv2/opencv.hpp>
//#include <opencv2/xfeatures2d.hpp>
#include <opencv2/features2d.hpp>

#include "constants.hpp"
#include "system_configurations/globals.hpp"
#include "application_configurations/app_variables.hpp"

//#define DEBUG_DISPLAY

#ifdef DEBUG_DISPLAY
#define WAITKEY_TIME  15
#define DISPLAY(m,n)cv::namedWindow(m,WINDOW_NORMAL); cv::imshow(m,n);cv::waitKey(WAITKEY_TIME);
#else
#define DISPLAY(m,n) while(false);
#endif


#define ALPHA  1.2
using namespace std;
using namespace cv;
//using namespace xfeatures2d;
using namespace nuera;
Mat temp1, temp2;

int tohsi (Mat &src, Mat &hsiop);

PatternMatching::PatternMatching()
{
	templ_rows = 0;
	templ_cols = 0;

#ifdef SIFT_FTR
//	create( int nfeatures = 0, int nOctaveLayers = 3,
//	double contrastThreshold = 0.04, double edgeThreshold = 10,
//	double sigma = 1.6);//0,3,0.8,10,1.6
	detector = SIFT::create();
//	detector = SURF::create();
	extractor = SIFT::create();



#else
//  int nfeatures = 250, nlevels = 1, edgeThreshold = 31, firstLevel = 0,
//      WTA_K = 2, scoreType = ORB::HARRIS_SCORE, patchSize = 31,
//      fastThreshold = 20;
//  float  scaleFactor = 1.2f;

	//	int nfeatures = 2000, nlevels = 1, edgeThreshold = 0, firstLevel = 0,
//	      WTA_K = 2, scoreType = ORB::HARRIS_SCORE, patchSize =32,
//	      fastThreshold = 20;
//    float  scaleFactor = 2.4f;

	int nfeatures = 500, nlevels = 1, edgeThreshold = 0, firstLevel = 0,
	      WTA_K = 2, patchSize =32,
	      fastThreshold = 20;
    float  scaleFactor = 2.4f;

    ORB::ScoreType scoreType = ORB::HARRIS_SCORE;
   	detector = ORB::create(nfeatures, scaleFactor, nlevels, edgeThreshold,
                            firstLevel, WTA_K, scoreType, patchSize,
                            fastThreshold);
  extractor = detector;
#endif
#ifdef WRITE_RESULTS
  Mat final_result_image;
#endif
}


PatternMatching::~PatternMatching()
{}

void PatternMatching::initialize_engine(Mat &templ_img, struct app_configs *get)
{
	//waitKey(0);
  //clear_variables();

  tmplt_img = templ_img.clone();
  templ_rows = templ_img.rows;
  templ_cols = templ_img.cols;

  kp_scene.clear();
  desp_scene.release();

  ///---------------------KYB-----------------///

//  template_threshold_value = get->angle_variation;
//  template_threshold_type = get->method;
//
//  image_color = get->image_type;
//  app_threshold_type = get->threshold_type;
//  app_threshold_value = get->threshold_value;
//  no_of_open_iterations = get->wander_noise_reduction;
//  post_iteration = get->wander_post_reduction;
//  match_ratio = get->match_percentage / 100.0;
//  verification_criteria = get->algo;
//  max_particle_size = get->min_length;
//  no_of_particles_allowed = get->bottom_line_cap;
//  overlay_status = get->fail_out;

  ///---------------------KYB-----------------///
  float scale = 1;

  cout<<" template Width :"<<tmplt_img.cols<<"  Height  :"<<tmplt_img.rows<<endl;

  Mat input = templ_img.clone();
  thr_img = templ_img.clone();

//  cvtColor(input,input,cv::COLOR_RGB2GRAY);
//  threshold(input, input, template_threshold_value, 255, template_threshold_type);//THRESH_OTSU
//  int morph_size1 = 2;
//  int operation1 =  1;
//  Mat element1 = getStructuringElement( 0, Size( 2*morph_size1 + 1, 2*morph_size1+1 ), Point( morph_size1, morph_size1 ) );
//  erode(input, input, element1, Point(-1,-1), operation1);

  cv::Mat temp(cv::Size(input.cols, input.rows), CV_8UC3, Scalar(0));
  // Setup a rectangle to define your region of interest
  cv::Rect myROI(get->roi[0].x * scale, get->roi[0].y * scale, get->roi[0].width * scale, get->roi[0].height * scale);
 if ( myROI.x + myROI.width > input.cols )
	 {myROI.x =0;
     myROI.width = input.cols;}

 if ( myROI.y + myROI.height > input.rows )
	 {myROI.y =0;
     myROI.height = input.rows;}

// cout<<"my x :"<< myROI.x<<endl;
// cout<<"my y :"<< myROI.y<<endl;
// cout<<"my width :"<< myROI.width<<endl;
// cout<<"my height :"<< myROI.height<<endl;

  cv::Mat croppedImage = input(myROI);
  croppedImage.copyTo(temp(myROI));
  input=temp.clone();
//imshow("template", input);
//waitKey(10);

//  detector-> detect(templ_img, kp_scene, desp_scene);
//  extractor->compute(templ_img, kp_scene, desp_scene);
  Mat outtmplt;
  detector->detectAndCompute( input, noArray(), kp_scene, desp_scene );
//  drawKeypoints( input, kp_scene, outtmplt, Scalar::all(-1), DrawMatchesFlags::DEFAULT );
//  imshow ("Template Keypoints", outtmplt);
//  waitKey(10);

  std::cout<<"updated match_ratio:"<< match_ratio << std::endl;
  std::cout<<"updated open_iterations:"<<no_of_open_iterations << std::endl;

}

#ifdef WRITE_RESULTS
void PatternMatching::write_results(string result_path)
{
	string result_image_path = result_path.append("_result.jpg");
	string input_image_path = result_path.append("_input.jpg");
  imwrite(result_image_path, final_result_image);
  imwrite(input_image_path, query_image);
}
#endif

void PatternMatching::match_keypoint_descriptors()
{

#ifdef lowe

	Ptr<DescriptorMatcher> matcher1 = DescriptorMatcher::create(DescriptorMatcher::BRUTEFORCE_HAMMING);//FLANNBASED

    matcher1->knnMatch( desp_scene, desp_ftr, matches, 2 );
//	matcher.knnMatch(desp_scene, desp_ftr, matches, 2);  // Find 2 nearest matches

	cout<<"match size :"<<matches.size()<<endl;

float ratio_in;
for (size_t i = 0; i < matches.size(); ++i)
  {
	ratio_in = matches[i][0].distance /matches[i][1].distance;
//	if (ratio_in > 0.7 &&  ratio_in < 0.988)
	//ratio < 0.65 && ratio >0.05) || ratio > 0.98
	if ((ratio < 0.7))
      good_matches.push_back(matches[i][0]);
  }
float threshold_dist = pow(pow(template_roi.width,2) + pow(template_roi.height, 2), 0.5)
                         * (ALPHA - 1.0);

  cout<<"Good match size :"<<good_matches.size()<<endl;
  for (size_t i = 0; i < good_matches.size(); ++i)
  {
    #ifdef DIST_FILTER
      auto source_pt = kp_scene[good_matches[i].queryIdx].pt;
      auto dest_pt = kp_ftr[good_matches[i].trainIdx].pt;
      float distance = norm(source_pt - dest_pt); 
      //float distance = pow(pow((source_pt.x - dest_pt.x),2) +
      //                     pow((source_pt.y - dest_pt.y),2), 0.5);
      ////cout<<"source_pt"<<source_pt<<"dest_pt"<<dest_pt<<"distance:"
	//  <<distance<<"\n";
      if(distance < threshold_dist)
      {
        pt_scene.push_back(kp_scene[good_matches[i].queryIdx].pt);
        pt_ftr.push_back(kp_ftr[good_matches[i].trainIdx].pt);
      }

    #else
      pt_scene.push_back(kp_scene[good_matches[i].queryIdx].pt);
      pt_ftr.push_back(kp_ftr[good_matches[i].trainIdx].pt);
    #endif
  }

#else
  matcher.match(desp_scene, desp_ftr, matchs1);
  matcher.match(desp_ftr, desp_scene, matchs2);
  if(matchs1.size() <= 0 || matchs2.size() <= 0)
  {
    cout << "Not enough matches between query & templ images\n";
    clear_variables();
    return;
  }

  filter_matches(matchs1, matchs2, kp_scene, kp_ftr, sel_matchs);
  if(sel_matchs.size() <= 0 )
  {
    cout << "No proper matches on both sides\n";
    clear_variables();
    res_img = query_image.clone();
    return;
  }

  for(int j=0; j < sel_matchs.size(); j++)
  {
    pt_scene.push_back(kp_scene[sel_matchs[j].queryIdx].pt);
    pt_ftr.push_back(kp_ftr[sel_matchs[j].trainIdx].pt);
  }

  filter_by_interdistance(pt_ftr, pt_scene);
  drawKeypoints(ip_img, pt_ftr, ip_img, Scalar(255,0,0));
  drawKeypoints(tmplt_img, pt_scene, tmplt_img, Scalar(255,0,0));
#endif
}

void PatternMatching::show_key_point_matches(Mat& ip_img)
{
  Mat query_image = ip_img.clone();
  drawKeypoints(query_image, kp_ftr, query_image, Scalar(255,0,0));
  DISPLAY("kp_ftr",query_image);
  drawKeypoints(tmplt_img, kp_scene, query_image, Scalar(255,0,0));
  DISPLAY("kp_scene",query_image);
}

bool PatternMatching::compute_transformation()
{
  cout<<"Compute transformation  :pt_ftr size  :"<<pt_ftr.size()<<endl;
  cout<<"Compute transformation  :ptr_scene size  :"<<pt_scene.size()<<endl;
  //affine_matrix =  estimateRigidTransform(pt_ftr, pt_scene, false);

  std::vector<uchar> inliers(pt_ftr.size(), 0);
//  affine_matrix = cv::estimateAffine2D(pt_ftr, pt_scene, inliers, 8 , 3, 1000, 0.99 ,10);//RANSACC - 8 used in ubot
  
affine_matrix = cv::estimateAffine2D(pt_ftr, pt_scene, inliers, 8 , 10, 2000, 0.96 ,10);//RANSACC - 8
 //working affine_matrix = cv::estimateAffine2D(pt_ftr, pt_scene, inliers, 8 , 10, 10000, 0.99 ,100000);//RANSACC - 8
  std::cout << "estimateAffine2D" << affine_matrix << "\n";
//  cout << "first :"<<setprecision(3) << affine_matrix.at<double>(0,0) << endl;
//  cout << "second :"<<setprecision(3) << affine_matrix.at<double>(0,1) << endl;
//  cout << "third :"<<setprecision(3) << affine_matrix.at<double>(0,2) << endl;
//  cout << "f1 :"<<setprecision(3) << affine_matrix.at<double>(1,0) << endl;
//  cout << "f2 :"<<setprecision(3) << affine_matrix.at<double>(1,1) << endl;
//  cout << "f3 :"<<setprecision(3) << affine_matrix.at<double>(1,2) << endl;
  if(affine_matrix.empty() || affine_matrix.at<double>(0,0) < 0.9 || affine_matrix.at<double>(0,0) > 1.1 )
  {
    std::cout << "Homography/Transformation Matrix empty\n";
    clear_variables();
    return false;
  }

  warpAffine(query_image, dst_img, affine_matrix, Size(templ_cols, templ_rows),
                  INTER_LINEAR, BORDER_REPLICATE);
//  imshow ("Warpaffine ", dst_img);
//  waitKey(10);
//

  DISPLAY("Warped", dst_img);
  return true;
 
}

int PatternMatching::check_verification_based_on_matching_percentage()
{
  if(countNonZero(img_sub_roi) > ((1-match_ratio) * template_roi.width * template_roi.height)) {
		return IMAGE_FAILED;
	} else {
		return IMAGE_PASSED;
	}
}

int PatternMatching::check_verification_based_on_particles()
{

  std::vector<std::vector<Point> > contours;
  findContours(img_sub_roi, contours, RETR_TREE, CHAIN_APPROX_NONE, Point());

//  if(contours.size() >  no_of_particles_allowed)
//  	return false;
//
//  else
//  {
	int i=0;
  for(auto single_contour: contours)
  {
    if(contourArea(single_contour) > max_particle_size)
    i++;
  }
  if (i > no_of_particles_allowed)
      return IMAGE_FAILED;

  return IMAGE_PASSED;
}

void PatternMatching::check_matching_criteria(Mat &dis_img, Mat &mask_img, struct roi_info roi, struct app_configs *get )
{

  Mat thr_ftr;
  int morph_size = 1;
  int operation =  no_of_open_iterations;
//  Mat element = getStructuringElement( 0, Size( 2*morph_size + 1, 2*morph_size+1 ), Point( morph_size, morph_size ) );
  Mat element = getStructuringElement( 1, Size( 2*morph_size + 1, 2*morph_size+1 ), Point( -1, -1 ) );
  if ( image_color == 1)
  {
 Mat out[3],res;
 int morph_size = 1;
 Mat element1 = getStructuringElement( 1, Size( 2*morph_size + 1, 2*morph_size+1 ), Point( -1, -1 ) );
  absdiff(thr_img, dst_img, img_sub);
 if(not mask_img.empty())
 {
// cv::resize(mask_img,mask_img,cv::Size (img_sub.cols,img_sub.rows));
 bitwise_and(img_sub,mask_img, img_sub);
 }
// cv::namedWindow("test",WINDOW_NORMAL);
// cv::namedWindow("test1",WINDOW_NORMAL);
// imshow("test", img_sub);
// waitKey(100);
 erode(img_sub, img_sub, element1, Point(-1,-1), no_of_open_iterations);
 if  (get->img_display == 4)
 {
	 dis_img = img_sub.clone();
 }
 split (img_sub, out);
 threshold (out[0],out[0], app_threshold_value,255,app_threshold_type);
 threshold (out[1],out[1], app_threshold_value,255,app_threshold_type);
 threshold (out[2],out[2], app_threshold_value,255,app_threshold_type);
 bitwise_or(out[0],out[1],img_sub);
 bitwise_or(img_sub,out[2],img_sub);
 erode(img_sub, img_sub, element1, Point(-1,-1), post_iteration);
// imshow("test1", img_sub);
// waitKey(50);

 if  (get->img_display == 5)
 {
	 Mat colorout;
	 cvtColor(img_sub, colorout, COLOR_GRAY2BGR);
	 dis_img = colorout.clone();

 cout<<"getting in color image"<<endl;
 }


 // imshow("result", img_sub);
// waitKey(10);
  }
  else
  {
	  std::cout<< "entered to Mono mode"<<std::endl;
	  ///---------------------KYB-----------------///
//	  cv::cvtColor(thr_img, temp1, cv::COLOR_RGB2GRAY);
//	  threshold(temp1, temp2, get->angle_variation, 255, get->method);
//	  erode(temp2, temp2, element, Point(-1,-1), operation);
//	  cv::cvtColor(dst_img, dst_img, cv::COLOR_BGR2GRAY);
//	  threshold(dst_img, dst_img, get->angle_variation, 255, get->method);
	  ///---------------------KYB-----------------///
	  erode(dst_img, dst_img, element, Point(-1,-1), operation);
	  if  (get->img_display == 4)
	  {
			 Mat colorout;
			 cvtColor(dst_img, colorout, COLOR_GRAY2BGR);
			 dis_img = colorout.clone();
			  }

	  absdiff(temp2, dst_img, img_sub);
	  if(not mask_img.empty())
	  {
	  Mat mask_gray, mask_bin;
	  cv::cvtColor(mask_img, mask_gray, cv::COLOR_RGB2GRAY);
	  threshold(mask_gray, mask_bin, 125, 255, 0);
//	  cv::resize(mask_bin,mask_bin,cv::Size (img_sub.cols,img_sub.rows));
	  bitwise_and(img_sub,mask_bin, img_sub);
	  }
	  DISPLAY("Abs Diff", img_sub_roi);
	  erode(img_sub, img_sub, element, Point(-1,-1), post_iteration);
	  if  (get->img_display == 5)
	  	  {
			 Mat colorout;
			 cvtColor(img_sub, colorout, COLOR_GRAY2BGR);
			 dis_img = colorout.clone();

	  	  }

  }
//  imshow("Diff value", img_sub);
//  waitKey(10);


//  int morph_size = 2;
//  int operation =  2;
//  Mat element = getStructuringElement( 0, Size( 2*morph_size + 1, 2*morph_size+1 ), Point( morph_size, morph_size ) );
//  for(int i=0;i<no_of_open_iterations; i++)
//  {
//  morphologyEx( img_sub, img_sub, operation, element );
//  }

//  imshow ("result", img_sub);
//  waitKey(10);


//  cv :: Rect rect =   cv :: Rect ( roi.x , roi.y , roi.width, roi.height);
  cv :: Rect rect;
  rect.x = (int) get->roi[ROI_2].x * 1;
  rect.y = (int) get->roi[ROI_2].y * 1;
  rect.width = (int) get->roi[ROI_2].width * 1;
  rect.height = (int) get->roi[ROI_2].height * 1;



  if ( rect.x + rect.width > img_sub.cols )
 	 {rect.x =0;
      rect.width = img_sub.cols;}

  if ( rect.y + rect.height > img_sub.rows )
 	 {rect.y =0;
      rect.height = img_sub.rows;}
  std::cout<<"roi x"<<rect.x<<"\t"<<"roi y"<<rect.y<<"\t"<<"roi width"<<rect.width<<"\t"<<"roi height"<<rect.height;
  img_sub_roi = cv :: Mat ( img_sub , rect );
  DISPLAY("Final", img_sub_roi);

  if(verification_criteria == MATCH_USING_PERCENTAGE)
  {
    std::cout<<"\n checking match_status\n";
    match_status = check_verification_based_on_matching_percentage();
  }
  else
  {
    match_status = check_verification_based_on_particles();
  }
}

void PatternMatching::overlay_difference_image(Mat& res_img, float scale, struct app_configs *get)
 {
  Mat transformation_negated_sub_image, inverse_affine_matrix;
  invertAffineTransform(affine_matrix, inverse_affine_matrix);

  for(int i=0; i<img_sub.rows; i++)
   {
     for(int j=0; j<img_sub.cols; j++)
     {
      if(j<template_roi.x or j>(template_roi.x + template_roi.width))
      {
        img_sub.at<uchar>(i,j) = 0;
      }
      else if(i<template_roi.y or i> (template_roi.y + template_roi.height))
      {
        img_sub.at<uchar>(i,j) = 0;
      }
     }
   }
 // Rect rect();
  rectangle(img_sub, Point(template_roi.x,template_roi.y), Point(template_roi.x + template_roi.width,template_roi.y + template_roi.height) , 255, 4, 8,0);
  warpAffine(img_sub, transformation_negated_sub_image, inverse_affine_matrix, Size(img_sub.cols, img_sub.rows),
  		INTER_LINEAR, BORDER_REPLICATE);
 // resize( transformation_negated_sub_image,  transformation_negated_sub_image, Size(),(1/scale), (1/scale));

   std::vector<std::vector<Point> > contours, overlay;
   findContours(transformation_negated_sub_image, contours, RETR_TREE, CHAIN_APPROX_NONE, Point());

  int size =0;
   for(int j=0;j<contours.size();j++)
 	{
 		 if(contourArea(contours[j]) > max_particle_size)
 		 {
 			 overlay.push_back(contours[j]);
// 			 size++;
// 			 if (size > 5)
// 				 j = contours.size() +1;
 		 }

 	}

   drawContours(res_img, overlay, -1, Scalar(0,0,255), 3, LINE_4);
   //clear_variables();
 }

bool PatternMatching::check_for_zero_size_keypoints()
{
  if(kp_ftr.size() <= 0)
  {
    clear_variables();
    return true;
  }
  return false;
}

bool PatternMatching::check_for_zero_size_matches()
{
  if(pt_ftr.size() <= 0 || pt_scene.size() <= 0)
  {
    std::cout<<"template_points: "<<pt_scene.size();
    std::cout<<"image_points: "<<pt_ftr.size();
    //cout << "No selective matches\n";
    clear_variables();
    return true;
  }
  return false;
}

int PatternMatching::match_pattern(Mat &qry_img, Mat &mask_img , struct roi_info roi, struct app_configs *get)
{
  // detect and build key point descriptor for the query image
  Mat res_img = qry_img.clone();
  query_image = qry_img;
//  template_roi = roi;


  template_roi.x = (int) get->roi[ROI_2].x *1;
  template_roi.y = (int) get->roi[ROI_2].y * 1;
  template_roi.width = (int) get->roi[ROI_2].width * 1;
  template_roi.height = (int) get->roi[ROI_2].height * 1;



  cout<<" Input Width :"<<qry_img.cols<<"  Height  :"<<qry_img.rows<<endl;
  cout<<" Template Width :"<<tmplt_img.cols<<"  Height  :"<<tmplt_img.rows<<endl;
//  cv::cvtColor(res_img, res_img, cv::COLOR_BGR2GRAY);
//  threshold(res_img, res_img, template_threshold_value, 255, template_threshold_type);//THRESH_OTSU
//
//  int morph_size1 = 2;
//  int operation1 =  1;
//  Mat element1 = getStructuringElement( 0, Size( 2*morph_size1 + 1, 2*morph_size1+1 ), Point( morph_size1, morph_size1 ) );
//  erode(res_img, res_img, element1, Point(-1,-1), operation1);

  Mat outtmplt;
  detector->detectAndCompute( res_img, noArray(), kp_ftr, desp_ftr );
  cout<<"template keypoint :"<<kp_scene.size()<<endl;
  cout<<"template desp :"<<desp_scene.size()<<endl;
  cout<<"input keypoint :"<<kp_ftr.size()<<endl;
  cout<<"input desp :"<<desp_ftr.size()<<endl;

  if (check_for_zero_size_keypoints())
  {
    std::cout<<"zero_key_points";
    return KEY_POINT_MATCHING_FAILED;
  }

  if (get->img_display == 2)
  {
	  drawKeypoints( thr_img, kp_scene, qry_img, Scalar::all(-1), DrawMatchesFlags::DEFAULT );
  }

  else if (get->img_display == 3)
    {
	  drawKeypoints( query_image, kp_ftr, qry_img, Scalar::all(-1), DrawMatchesFlags::DEFAULT );
    }


//  drawKeypoints( res_img, kp_scene, outtmplt, Scalar::all(-1), DrawMatchesFlags::DEFAULT );
//  imshow ("Input Keypoints", outtmplt);
//  waitKey(10);

  // match keypoints
//  show_key_point_matches(query_image);

  match_keypoint_descriptors();

//  //-- Draw matches
//     Mat img_matches;
//     drawMatches( tmplt_img, kp_scene, qry_img, kp_ftr, good_matches, img_matches, Scalar::all(-1),
//                  Scalar::all(-1), std::vector<char>(), DrawMatchesFlags::NOT_DRAW_SINGLE_POINTS );
//     //-- Show detected matches
//    cv::namedWindow("Good matches",WINDOW_NORMAL);
//     imshow("Good matches", img_matches );
//     waitKey(10);

  if ( check_for_zero_size_matches())
  {
    std::cout<<"zero matches";
    return KEY_POINT_MATCHING_FAILED;
  }


  if( not compute_transformation())
  {
    std::cout<<"cannot compute transform";
    return KEY_POINT_MATCHING_FAILED;
  }
  Mat dis_img;
  check_matching_criteria(dis_img,mask_img, roi, get);

  if (get->img_display == 4 || get->img_display == 5)
      {
  	  qry_img = dis_img.clone();
      }

  #ifdef WRITE_RESULTS
    generate_result_image(res_img, roi);
  #else
   clear_variables();
  #endif
  return match_status;
}

void PatternMatching::clear_variables()
{
	desp_ftr.release();
	pt_ftr.clear();
	pt_scene.clear();
	kp_ftr.clear();
	matchs1.clear();
	matchs2.clear();
	sel_matchs.clear();
	matches.clear();
	good_matches.clear();
	good_matches2.clear();
}



int tohsi (Mat &src, Mat &hsiop)
{

Mat hsi(src.rows, src.cols, src.type());
float r, g, b, h, s, in;

for(int i = 0; i < src.rows; i++)
  {
    for(int j = 0; j < src.cols; j++)
      {
        b = src.at<Vec3b>(i, j)[0];
        g = src.at<Vec3b>(i, j)[1];
        r = src.at<Vec3b>(i, j)[2];

        in = (b + g + r) / 3;

        int min_val = 0;
        min_val = std::min(r, std::min(b,g));

        s = 1 - 3*(min_val/(b + g + r));
        if(s < 0.00001)
          {
                s = 0;
          }else if(s > 0.99999){
                s = 1;
          }

        if(s != 0)
          {
            h = 0.5 * ((r - g) + (r - b)) / sqrt(((r - g)*(r - g)) + ((r - b)*(g - b)));
            h = acos(h);

            if(b <= g)
              {
                h = h;
              } else{
                h = ((360 * 3.14159265) / 180.0) - h;
              }
          }

        hsi.at<Vec3b>(i, j)[0] = (h * 180) / 3.14159265;
        hsi.at<Vec3b>(i, j)[1] = s*100;
        hsi.at<Vec3b>(i, j)[2] = in;
      }
  }
hsiop = hsi.clone();
return 0;
}
