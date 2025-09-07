/*
Sidney La Fontaine
main file
*/

#include <opencv2/opencv.hpp>
#include <iostream>
#include <map>
#include "feature_extraction.h"
#include "distance_metrics.h"

using namespace cv;
using namespace std;

// utility comparator function to pass to the sort() module, sorts list by increasing value
bool sortIncVal(const pair<string, float> &a, const pair<string, float> &b) { 
    return (a.second < b.second); 
} 

/*
Main function
1. reads in target image
2. reads in all database images
3. calcultates feature vector of target image
4. calcultates feature vector of database image
5. calcultates distances between target image and database images feature vectors
6. sorts distances by increasing values
7. prints and displays off the top N matches
*/
int main( int argc, char** argv ) {

    //reading inputs from command line in order: 
    //target image, image database, feature extraction method, distance metric, number of output images
    char *target_image_name = argv[1];
    char *database = argv[2];
    char *feature_type = argv[3];
    char *distance_type = argv[4];
    char *n = argv[5];

    //converting number of outputs into an int
    size_t pos;
    int n_outputs = std::stoi(n, &pos);

    //printing out inputs
    cout << "You have entered:\nTarget Image: " << target_image_name << "\nImage Database: " << database << 
    "\nFeature Extraction Method: " << feature_type << "\nDistance Metric: " << distance_type << 
    "\nNumber of Output Images: " << n << endl;

    //reading in target image
    Mat target_image;
    target_image = cv::imread(std::string(target_image_name), IMREAD_COLOR);

    if(! target_image.data) {
        std::cout<<"Could not open file" << std::endl;
        return -1;
    }

    //reading in all images in image database
    vector<cv::String> fn;
    glob(std::string(database) + std::string("/*.jpg"), fn, false);

    vector<Mat> images;
    size_t count = fn.size(); 
    for (size_t i=0; i<count; i++) {
        images.push_back(imread(fn[i]));
    }

    //extracting feature from target image
    cv::Mat target_fv;
    cv::Mat target_fv_top;
    cv::Mat target_fv_bottom;
    cv::Mat texture_fv;
    cv::Mat target_fv_middle;
    if (strcmp(feature_type, "center") == 0) {
        center_fv(target_image, target_fv);
    } else if (strcmp(feature_type, "whole_color_histogram") == 0) {
        RGB_hist(target_image, target_fv);
    } else if (strcmp(feature_type, "split_halves_histogram_RGB") == 0) {
        int half_row = target_image.rows / 2;
        RGB_hist_over_range( target_image, target_fv_top, 0, 0, half_row, target_image.cols);
        RGB_hist_over_range( target_image, target_fv_bottom, half_row, 0, target_image.rows, target_image.cols);
    } else if (strcmp(feature_type, "split_halves_histogram_RG") == 0) {
        int half_row = target_image.rows / 2;
        RG_hist_over_range( target_image, target_fv_top, 0, 0, half_row, target_image.cols);
        RG_hist_over_range( target_image, target_fv_bottom, half_row, 0, target_image.rows, target_image.cols);
    } else if (strcmp(feature_type, "texture_color_RGB") == 0) {
        RGB_hist(target_image, target_fv);
        texture_hist( target_image, texture_fv );
    } else if (strcmp(feature_type, "texture_color_RG") == 0) {
        RG_chromacity_hist(target_image, target_fv);
        texture_hist( target_image, texture_fv );
    } else if (strcmp(feature_type, "blueberry_fv") == 0) {
        RGB_hist(target_image, target_fv);
        int start_col = target_image.cols / 3;
        int end_col = start_col * 2;
        RGB_hist_over_range( target_image, target_fv_middle, 0, start_col, target_image.rows, end_col);
    } else if (strcmp(feature_type, "RG_chromacity") == 0) {
        RG_chromacity_hist(target_image, target_fv);
    } else if (strcmp(feature_type, "law") == 0) {
        law_hist(target_image, target_fv);
    } else if (strcmp(feature_type, "law_and_RGB") == 0) {
        RGB_hist(target_image, target_fv);
        law_hist(target_image, texture_fv);
    }

    //extracting feature from all images in database and comparing to target image feature
    std::map<std::string, float> all_dists;
    for (size_t i=0; i<count; i++) {
        if ((strcmp(feature_type, "center") == 0) && (strcmp(distance_type, "ssd") == 0)) {
            cv::Mat new_fv;
            center_fv(images[i], new_fv);
            float dist;
            dist = ssd( target_fv, new_fv );
            all_dists[fn[i]] = dist;
        } else if ((strcmp(feature_type, "whole_color_histogram") == 0) && (strcmp(distance_type, "intersection") == 0)) {
            cv::Mat new_fv;
            RGB_hist(images[i], new_fv);
            float dist;
            dist = hist_intersection(target_fv, new_fv);
            all_dists[fn[i]] = dist;
        } else if ((strcmp(feature_type, "split_halves_histogram_RGB") == 0) && (strcmp(distance_type, "avg_intersection") == 0)) {
            cv::Mat new_fv_top;
            cv::Mat new_fv_bottom;
            int half_row_new = images[i].rows / 2;
            RGB_hist_over_range( images[i], new_fv_top, 0, 0, half_row_new, images[i].cols);
            RGB_hist_over_range( images[i], new_fv_bottom, half_row_new, 0, images[i].rows, images[i].cols);
            float dist;
            dist = hist_intersection_weighted_avg(target_fv_top, new_fv_top, target_fv_bottom, new_fv_bottom, 0.5, 0.5);
            all_dists[fn[i]] = dist;
        } else if ((strcmp(feature_type, "texture_color_RGB") == 0) && (strcmp(distance_type, "avg_intersection") == 0)) {
            cv::Mat color_fv_comp;
            cv::Mat texture_fv_comp;
            RGB_hist(images[i], color_fv_comp);
            texture_hist( images[i], texture_fv_comp );
            float dist;
            dist = hist_intersection_weighted_avg(target_fv, color_fv_comp, texture_fv, texture_fv_comp, 0.5, 0.5);
            all_dists[fn[i]] = dist;
        } else if ((strcmp(feature_type, "split_halves_histogram_RG") == 0) && (strcmp(distance_type, "avg_intersection") == 0)) {
            cv::Mat new_fv_top;
            cv::Mat new_fv_bottom;
            int half_row_new = images[i].rows / 2;
            RG_hist_over_range( images[i], new_fv_top, 0, 0, half_row_new, images[i].cols);
            RG_hist_over_range( images[i], new_fv_bottom, half_row_new, 0, images[i].rows, images[i].cols);
            float dist;
            dist = hist_intersection_weighted_avg(target_fv_top, new_fv_top, target_fv_bottom, new_fv_bottom, 0.5, 0.5);
            all_dists[fn[i]] = dist;
        } else if ((strcmp(feature_type, "texture_color_RG") == 0) && (strcmp(distance_type, "avg_intersection") == 0)) {
            cv::Mat color_fv_comp;
            cv::Mat texture_fv_comp;
            RG_chromacity_hist(images[i], color_fv_comp);
            texture_hist( images[i], texture_fv_comp );
            float dist;
            dist = hist_intersection_weighted_avg(target_fv, color_fv_comp, texture_fv, texture_fv_comp, 0.5, 0.5);
            all_dists[fn[i]] = dist;
        } else if ((strcmp(feature_type, "blueberry_fv") == 0) && (strcmp(distance_type, "blueberry_dist") == 0)) {
            cv::Mat new_fv_whole;
            cv::Mat new_fv_middle;
            RGB_hist(images[i], new_fv_whole);
            int start_col = images[i].cols / 3;
            int end_col = start_col * 2;
            RGB_hist_over_range( images[i], new_fv_middle, 0, start_col, target_image.rows, end_col);
            float dist;
            dist = hist_intersection_weighted_avg(target_fv, new_fv_whole, target_fv_middle, new_fv_middle, 0.3, 0.7);
            all_dists[fn[i]] = dist;
        } 
        else if ((strcmp(feature_type, "RG_chromacity") == 0) && (strcmp(distance_type, "intersection") == 0)) {
            cv::Mat new_fv;
            RG_chromacity_hist(images[i], new_fv);
            float dist;
            dist = hist_intersection(target_fv, new_fv);
            all_dists[fn[i]] = dist;
        }
        else if ((strcmp(feature_type, "law") == 0) && (strcmp(distance_type, "intersection") == 0)) {
            cv::Mat new_fv;
            law_hist(images[i], new_fv);
            float dist;
            dist = hist_intersection(target_fv, new_fv);
            all_dists[fn[i]] = dist;
        }
        else if ((strcmp(feature_type, "law_and_RGB") == 0) && (strcmp(distance_type, "avg_intersection") == 0)) {
            cv::Mat color_fv_comp;
            cv::Mat texture_fv_comp;
            RGB_hist(images[i], color_fv_comp);
            law_hist( images[i], texture_fv_comp );
            float dist;
            dist = hist_intersection_weighted_avg(target_fv, color_fv_comp, texture_fv, texture_fv_comp, 0.5, 0.5);
            all_dists[fn[i]] = dist;
        }
    }

    //sorting map of image name to distance to target feature by distance
    
    // create a empty vector of pairs
	vector<pair<string, float>> vec_to_sort;

	// copy key-value pairs from the map to the vector
    map<string, float> :: iterator sort_it;
    for (sort_it=all_dists.begin(); sort_it!=all_dists.end(); sort_it++) {
        vec_to_sort.push_back(make_pair(sort_it->first, sort_it->second));
    }

    //sorting distance vector by increasing values
    sort(vec_to_sort.begin(), vec_to_sort.end(), sortIncVal); 


    //printing the top n_outputs images (closest to the target image)
	cout << std::string("The Top ") + std::string(n) + std::string(" Closest Images to ") 
    + std::string(target_image_name) + std::string(" are: ")<< endl;
	for (int i = 0; i < n_outputs; i++) {
		cout << vec_to_sort[i].first << ": " << vec_to_sort[i].second << endl;
	}

    // displaying target images
    cv::namedWindow("target image", cv::WINDOW_AUTOSIZE);
    cv::imshow("target image", target_image);

    //displaying closest N images
    int i = 0;
    while (true) {
        int index = i % n_outputs;
        Mat next_image;
        next_image = cv::imread(vec_to_sort[index].first, IMREAD_COLOR);
        cv::namedWindow("closest " + std::to_string(index + 1) + "th image to target image", cv::WINDOW_AUTOSIZE);
        cv::imshow("closest " + std::to_string(index + 1) + "th image to target image", next_image);
        
        //allows user to scroll to next or previous image, or quit
        int x = cv::waitKey(0);
        if (x == 'n') {
            destroyWindow("closest " + std::to_string(index + 1) + "th image to target image");
            i += 1;
        } else if (x == 'p') {
            destroyWindow("closest " + std::to_string(index + 1) + "th image to target image");
            if (i == 0) {
                i = n_outputs - 1;
            } else {
                i -= 1;
            }
        } else if (x == 'q') {
            destroyWindow("closest " + std::to_string(index + 1) + "th image to target image");
            return 0;
        }

    }

    return 0;
}

