/*
Sidney La Fontaine
distance metric functions
*/

#include <opencv2/opencv.hpp>
#include "feature_extraction.h"

using namespace cv;
using namespace std;

// outputs sum of squared distance between 2 inputted 9x9 Mats
int ssd( cv::Mat &target, cv::Mat &comp ) {
    
    int dist = 0;
    for(int i=0;i<9;i++){
        //row pointers
        cv::Vec3b *rptr_t = target.ptr<cv::Vec3b>(i);
        cv::Vec3b *rptr_comp = comp.ptr<cv::Vec3b>(i);

        for(int j=0;j<9;j++){
            // getting sum-squared distance for all colors
            dist += pow(rptr_t[j][0] - rptr_comp[j][0], 2);
            dist += pow(rptr_t[j][1] - rptr_comp[j][1], 2);
            dist += pow(rptr_t[j][2] - rptr_comp[j][2], 2);
        }
    }

    return dist;
}

// outputs the intersection of the RGB histograms
float hist_intersection( cv::Mat &target, cv::Mat &comp ) {

    float intersection = 0;
    float sum_t = 0;
    float sum_c = 0;

    //sum of all pixels
    for (int i=0;i<target.rows;i++) {
        for (int j=0;j<target.cols;j++) {
            sum_t += target.at<int>(i,j);
            sum_c += comp.at<int>(i,j);
        }
    } 

    //getting histogram intersection
    for (int i=0;i<target.rows;i++) {
        for (int j=0;j<target.cols;j++) {
            intersection += std::min(target.at<int>(i,j) / sum_t, comp.at<int>(i,j) / sum_c);
        }
    }

    return (1 - intersection);
}

// outputs the weighted avg intersection of the 2 sets of RGB histograms
float hist_intersection_weighted_avg( cv::Mat &target1, cv::Mat &comp1, cv::Mat &target2, cv::Mat &comp2, float w1, float w2) {

    return (hist_intersection(target1,comp1) * w1) + (hist_intersection(target2,comp2) * w2);
}