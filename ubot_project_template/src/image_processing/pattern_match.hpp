#ifndef NUERA_IMAGE_PROCESSING_PATTERN_MATCH_HPP_
#define NUERA_IMAGE_PROCESSING_PATTERN_MATCH_HPP_

#include <opencv2/opencv.hpp>

//#define SIFT_FTR
#define lowe

#ifdef SIFT_FTR
// SIFT feature Detector will be used
#else
// ORB will be used
#endif


//#define WRITE_RESULTS
//#define DIST_FILTER
//#define HOMOGRAPHY


typedef struct roi_info
{
  int x = 0,
      y = 0,
      width = 0,
      height = 0;
}roi_info;

#define MATCH_USING_PERCENTAGE 0
#define PARTICLE_NUMBER_AND_SIZE 1
#define KEY_POINT_MATCHING_FAILED 3
#define IMAGE_PASSED 2
#define IMAGE_FAILED 1

namespace nuera {
class PatternMatching {
	public:
		PatternMatching();
		~PatternMatching();
		void initialize_engine(cv::Mat &templ_img, struct app_configs *get);
		int match_pattern(cv::Mat &qry_img, cv::Mat &mask_img, struct roi_info roi, struct app_configs *get);
    void overlay_difference_image(cv::Mat& res_img, float scale, struct app_configs *get);

    #ifdef WRITE_RESULTS
      void write_results(string result_path);
     #endif

	private:
		void show_debug_image(cv::Mat& image_2_display, std::string image_name);
    void match_keypoint_descriptors();
    void show_key_point_matches(cv::Mat& ip_img);
		void clear_variables();
		bool compute_transformation();
		void check_matching_criteria(cv::Mat &qry_img, cv::Mat &mask_img, struct roi_info roi, struct app_configs *get);
    bool check_for_zero_size_keypoints();
    bool check_for_zero_size_matches();
    int check_verification_based_on_matching_percentage();
    int check_verification_based_on_particles();

    cv::Ptr<cv::Feature2D> detector;
    cv::Ptr<cv::DescriptorExtractor> extractor;
    cv::BFMatcher matcher ;//= new BFMatcher(NORM_HAMMING,true);
    int match_status;
    cv::Mat thr_img, dst_img, tmplt_img, img_sub_roi, query_image;
		int templ_rows, templ_cols;
		int no_of_open_iterations;
		int post_iteration;
		int image_color;
		float match_ratio;
		int template_threshold_value;
		int template_threshold_type;
		int app_threshold_value;
		int app_threshold_type;

  #ifdef WRITE_RESULTS
    Mat final_result_image;
  #endif

  #ifdef lowe
    const float ratio = 0.3f; // As in Lowe's paper; 0.8
    std::vector< std::vector<cv::DMatch> > matches;
    std::vector<cv::DMatch> good_matches;
    std::vector<cv::DMatch> good_matches2;
  #endif

		std::vector<cv::KeyPoint> kp_scene, kp_ftr;
		cv::Mat desp_scene, desp_ftr;
		std::vector<cv::DMatch> matchs1, matchs2, sel_matchs;
		std::vector<cv::Point2f> from, to;
		std::vector<cv::Point2d> pt_scene, pt_ftr;
		struct roi_info template_roi;
		cv::Mat img_sub, affine_matrix;
		int verification_criteria, max_particle_size, no_of_particles_allowed,overlay_status;
	};
}
#endif // NUERA_IMAGE_PROCESSING_PATTERN_MATCH_HPP_
