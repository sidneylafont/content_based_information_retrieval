/*
Sidney La Fontaine
feature extraction funtions
*/

#include <opencv2/opencv.hpp>
#include "feature_extraction.h"

using namespace cv;
using namespace std;

// extracts 9X9 square in the middle of image as feature vector
int center_fv( cv::Mat &src, cv::Mat &dst ) {

    //allocate dst image
    dst = cv::Mat::zeros( 9, 9, src.type());

    int start_row = (src.rows / 2) - 4;
    int start_col = (src.cols / 2) - 4;    

    for(int i=0;i<9;i++){
        //src row pointer
        cv::Vec3b *rptr = src.ptr<cv::Vec3b>(i + start_row);

        //destination pointer
        cv::Vec3b *dptr = dst.ptr<cv::Vec3b>(i);
        for(int j=0;j<9;j++){
            dptr[j][0] = rptr[j + start_col][0];
            dptr[j][1] = rptr[j + start_col][1];
            dptr[j][2] = rptr[j + start_col][2];
        
        }
    }

    //returns 0 if completed without error
    return (0);
}


// extracts whole image RGB histogram using 8 bins as feature vector
int RGB_hist( cv::Mat &src, cv::Mat &dst ) {

    //allocate dst image
    dst = cv::Mat::zeros( 3, 8, src.type());

    for(int i=0;i<src.rows;i++){
        for (int j=0;j<src.cols;j++) {
            for (int c=0;c<3;c++) {
                int bin = floor(src.at<cv::Vec3b>(i,j)[c] / 32);
                dst.at<int>(c,bin) += 1;
            }
        }
    }

    //returns 0 if completed without error
    return (0);
}

// extracts whole image RGB histogram using 16 bins as feature vector
int RG_chromacity_hist( cv::Mat &src, cv::Mat &dst ) {
    //allocate dst image
    dst = cv::Mat::zeros( 2, 16, CV_16UC3);

    for(int i=0;i<src.rows;i++){
        for (int j=0;j<src.cols;j++) {
            float R = src.at<cv::Vec3b>(i,j)[1];
            float G = src.at<cv::Vec3b>(i,j)[2];

            //sum of all RBG values
            float sum = src.at<cv::Vec3b>(i,j)[0] + R + G;
            if (sum < 1) {
                sum = 1;
            }

            //calculating the R and G bin of pixel's RG chromacity
            int R_bin = floor((R / sum) * 16);
            int G_bin = floor((G / sum) * 16);
            
            if (R_bin > 15) {
                R_bin = 15;
            }
            if (G_bin > 15) {
                G_bin = 15;
            }

            dst.at<int>(0,R_bin) += 1;
            dst.at<int>(1,G_bin) += 1;
        }
    }

    //returns 0 if completed without error
    return (0);
}


// extracts image RGB histogram using 8 bins as feature vector over the range (i0,j0) to (i1,j1)
int RGB_hist_over_range( cv::Mat &src, cv::Mat &dst, int i0, int j0, int i1, int j1) {
    //allocate dst image
    dst = cv::Mat::zeros( 3, 8, src.type());

    for(int i=i0;i<i1;i++){
        for (int j=j0;j<j1;j++) {
            for (int c=0;c<3;c++) {
                int bin = floor(src.at<cv::Vec3b>(i,j)[c] / 32);
                dst.at<int>(c,bin) += 1;
            }
        }
    }

    //returns 0 if completed without error
    return (0);
}

// extracts image RG Chromacity histogram using 16 bins as feature vector over the range (i0,j0) to (i1,j1)
int RG_hist_over_range( cv::Mat &src, cv::Mat &dst, int i0, int j0, int i1, int j1) {
    //allocate dst image
    dst = cv::Mat::zeros( 2, 16, CV_16UC3);

    for(int i=i0;i<i1;i++){
        for (int j=j0;j<j1;j++) {
            float R = src.at<cv::Vec3b>(i,j)[1];
            float G = src.at<cv::Vec3b>(i,j)[2];

            //sum of all RBG values
            float sum = src.at<cv::Vec3b>(i,j)[0] + R + G;
            if (sum < 1) {
                sum = 1;
            }

            //calculating the R and G bin of pixel's RG chromacity
            int R_bin = floor((R / sum) * 16);
            int G_bin = floor((G / sum) * 16);
            
            if (R_bin > 15) {
                R_bin = 15;
            }
            if (G_bin > 15) {
                G_bin = 15;
            }

            dst.at<int>(0,R_bin) += 1;
            dst.at<int>(1,G_bin) += 1;
        }
    }

    //returns 0 if completed without error
    return (0);
}

// src: input image
// dst: output image, input image with 3X3 horizonatal sobel filter applied
int sobelX3x3( cv::Mat &src, cv::Mat &dst ) {
    //allocating dst image
    dst = cv::Mat::zeros( src.size(), CV_16SC3 );
    cv::Mat temp = dst.clone();

    //seperable filters
    int filter_h[] = {-1,0,1};
    int filter_v[] = {1,2,1};


    // applying filter across rows
    for(int i=0;i<src.rows;i++){
        for(int j=0;j<src.cols;j++){
            for(int c=0;c<3;c++)  {
                int sum = 0;
                if ((i > src.rows - 2) || (j > src.cols - 2) || (i < 2) || (j < 2)) {
                    temp.at<cv::Vec3s>(i,j)[c] = 0;
                } else {
                    for(int x=-1;x<=1;x++) {
                        sum = sum + (filter_h[x+1] * src.at<cv::Vec3b>(i-x,j)[c]);
                    }
                    temp.at<cv::Vec3s>(i,j)[c] = sum / 4;
                }
            }
        }
    }

    // applying filter across cols
    for(int i=0;i<src.rows;i++){
        for(int j=0;j<src.cols;j++){
            for(int c=0;c<3;c++)  {
                int sum = 0;
                if ((i > src.rows - 2) || (j > src.cols - 2) || (i < 2) || (j < 2)) {
                    dst.at<cv::Vec3s>(i,j)[c] = 0;
                } else {
                    for(int x=-1;x<=1;x++) {
                        sum = sum + (filter_v[x+1] * temp.at<cv::Vec3s>(i,j-x)[c]);
                    }
                    dst.at<cv::Vec3s>(i,j)[c] = sum;
                }
            }
        }
    }

    //returns 0 if completed without error
    return (0);
}


// src: input image
// dst: output image, input image with 3X3 vertical sobel filter applied
int sobelY3x3( cv::Mat &src, cv::Mat &dst ) {
    //allocating dst image
    dst = cv::Mat::zeros( src.size(), CV_16SC3 );
    cv::Mat temp = dst.clone();

    //seperable filters
    int filter_h[] = {1,2,1};
    int filter_v[] = {1,0,-1};
    


    // applying filter across rows
    for(int i=0;i<src.rows;i++){
        for(int j=0;j<src.cols;j++){
            for(int c=0;c<3;c++)  {
                int sum = 0;
                if ((i > src.rows - 2) || (j > src.cols - 2) || (i < 2) || (j < 2)) {
                    temp.at<cv::Vec3s>(i,j)[c] = 0;
                } else {
                    for(int x=-1;x<=1;x++) {
                        sum = sum + (filter_h[x+1] * src.at<cv::Vec3b>(i-x,j)[c]);
                    }
                    temp.at<cv::Vec3s>(i,j)[c] = sum / 4;
                }
            }
        }
    }

    // applying filter across cols
    for(int i=0;i<src.rows;i++){
        for(int j=0;j<src.cols;j++){
            for(int c=0;c<3;c++)  {
                int sum = 0;
                if ((i > src.rows - 2) || (j > src.cols - 2) || (i < 2) || (j < 2)) {
                    dst.at<cv::Vec3s>(i,j)[c] = 0;
                } else {
                    for(int x=-1;x<=1;x++) {
                        sum = sum + (filter_v[x+1] * temp.at<cv::Vec3s>(i,j-x)[c]);
                    }
                    dst.at<cv::Vec3s>(i,j)[c] = sum;
                }
            }
        }
    }

    //returns 0 if completed without error
    return (0);
}


// function that generates a gradient magnitude image from the X and Y Sobel images
int magnitude( cv::Mat &sx, cv::Mat &sy, cv::Mat &dst ) {

    //allocating dst image
    dst = cv::Mat::zeros( sx.size(), CV_16UC3 );

    for(int i=0;i<sx.rows;i++){
        for(int j=0;j<sx.cols;j++){
            for(int c=0;c<3;c++)  {
                signed short x = sx.at<cv::Vec3s>(i,j)[c];
                signed short y = sy.at<cv::Vec3s>(i,j)[c];
                dst.at<cv::Vec3s>(i,j)[c] = sqrt((x*x) + (y*y));
            }
        }
    }

    //returns 0 if completed without error
    return (0);
}


// extracts whole image texture histogram (using Sobel Gradient Magnitude) using 8 bins as feature vector
int texture_hist( cv::Mat &src, cv::Mat &dst ) {

    //getting Sobel Gradient Magnitude
    cv::Mat x_sobel;
    sobelX3x3( src, x_sobel );
    cv::Mat y_sobel;
    sobelY3x3( src, y_sobel );

    cv::Mat g_mag;
    magnitude(x_sobel, y_sobel, g_mag);
    cv::Mat g_mag_abs;
    cv::convertScaleAbs(g_mag, g_mag_abs);

    //allocate dst image
    dst = cv::Mat::zeros( 3, 8, src.type());

    for(int i=0;i<g_mag_abs.rows;i++){
        for (int j=0;j<g_mag_abs.cols;j++) {
            for (int c=0;c<3;c++) {
                int bin = floor(g_mag_abs.at<cv::Vec3b>(i,j)[c] / 32);
                dst.at<int>(c,bin) += 1;
            }
        }
    }

    //returns 0 if completed without error
    return (0);
}


// extracts histogram of law filter responses (L5E5 and E5L5 combined)
int law_hist( cv::Mat &src, cv::Mat &dst ) {

    cv::Mat dst_L5E5 = cv::Mat::zeros( src.size(), CV_16SC3 );
    cv::Mat temp_L5E5 = dst_L5E5.clone();

    cv::Mat dst_E5L5 = cv::Mat::zeros( src.size(), CV_16SC3 );
    cv::Mat temp_E5L5 = dst_E5L5.clone();

    //seperable filters
    int filter_L5[] = {1,4,6,4,1};
    int filter_E5[] = {1,2,0,-2,-1};
    


    // applying filter across rows
    for(int i=0;i<src.rows;i++){
        for(int j=0;j<src.cols;j++){
            for(int c=0;c<3;c++)  {
                int sum_L5E5 = 0;
                int sum_E5L5 = 0;
                if ((i > src.rows - 4) || (j > src.cols - 4) || (i < 4) || (j < 4)) {
                    temp_L5E5.at<cv::Vec3s>(i,j)[c] = 0;
                    temp_E5L5.at<cv::Vec3s>(i,j)[c] = 0;
                } else {
                    for(int x=-2;x<=2;x++) {
                        sum_L5E5 += (filter_L5[x+2] * src.at<cv::Vec3b>(i-x,j)[c]);
                        sum_E5L5 += (filter_E5[x+2] * src.at<cv::Vec3b>(i-x,j)[c]);
                    }
                    temp_L5E5.at<cv::Vec3s>(i,j)[c] = sum_L5E5 / 16;
                    temp_E5L5.at<cv::Vec3s>(i,j)[c] = sum_E5L5;
                }
            }
        }
    }

    // applying filter across cols
    for(int i=0;i<src.rows;i++){
        for(int j=0;j<src.cols;j++){
            for(int c=0;c<3;c++)  {
                int sum_L5E5 = 0;
                int sum_E5L5 = 0;
                if ((i > src.rows - 4) || (j > src.cols - 4) || (i < 4) || (j < 4)) {
                    dst_L5E5.at<cv::Vec3s>(i,j)[c] = 0;
                    dst_E5L5.at<cv::Vec3s>(i,j)[c] = 0;
                } else {
                    for(int x=-2;x<=2;x++) {
                        sum_L5E5 += (filter_E5[x+2] * temp_L5E5.at<cv::Vec3s>(i,j-x)[c]);
                        sum_E5L5 += (filter_L5[x+2] * temp_E5L5.at<cv::Vec3s>(i,j-x)[c]);
                    }
                    dst_L5E5.at<cv::Vec3s>(i,j)[c] = sum_L5E5;
                    dst_E5L5.at<cv::Vec3s>(i,j)[c] = sum_E5L5 / 16;
                }
            }
        }
    }

    cv::Mat law_mag;
    magnitude(dst_L5E5, dst_E5L5, law_mag);
    cv::Mat law_mag_abs;
    cv::convertScaleAbs(law_mag, law_mag_abs);

    //allocate dst image
    dst = cv::Mat::zeros( 3, 8, src.type());

    for(int i=0;i<law_mag_abs.rows;i++){
        for (int j=0;j<law_mag_abs.cols;j++) {
            for (int c=0;c<3;c++) {
                int bin = floor(law_mag_abs.at<cv::Vec3b>(i,j)[c] / 32);
                dst.at<int>(c,bin) += 1;
            }
        }
    }

    //returns 0 if completed without error
    return (0);
}