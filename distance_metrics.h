/*
Sidney La Fontaine
distance metric interface
*/

// outputs sum of squared distance between 2 inputted 9x9 Mats
int ssd( cv::Mat &target, cv::Mat &comp );

// outputs the intersection of the RGB histograms
float hist_intersection( cv::Mat &target, cv::Mat &comp );

// outputs the weighted avg intersection of the 2 sets of RGB histograms
float hist_intersection_weighted_avg( cv::Mat &target1, cv::Mat &comp1, cv::Mat &target2, cv::Mat &comp2, float w1, float w2);