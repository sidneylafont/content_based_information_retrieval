/*
Sidney La Fontaine
feature extraction interface
*/


// extracts 9X9 square in the middle of image as feature vector
int center_fv( cv::Mat &src, cv::Mat &dst );

// extracts whole image RGB histogram using 8 bins as feature vector
int RGB_hist( cv::Mat &src, cv::Mat &dst );

// extracts image RGB histogram using 8 bins as feature vector over the range (i0,j0) to (i1,j1)
int RGB_hist_over_range( cv::Mat &src, cv::Mat &dst, int i0, int j0, int i1, int j1);

// function that applies 3X3 horizontal sobel filter (positive is right)
int sobelX3x3( cv::Mat &src, cv::Mat &dst );

// function that applies 3X3 vertical sobel filter (positive is top)
int sobelY3x3( cv::Mat &src, cv::Mat &dst );

// function that generates a gradient magnitude image from the X and Y Sobel images
int magnitude( cv::Mat &sx, cv::Mat &sy, cv::Mat &dst );

// extracts whole image texture histogram (using Sobel Gradient Magnitude) using 8 bins as feature vector
int texture_hist( cv::Mat &src, cv::Mat &dst );

// extracts whole image RGB histogram using 16 bins as feature vector
int RG_chromacity_hist( cv::Mat &src, cv::Mat &dst );


// extracts image RG Chromacity histogram using 16 bins as feature vector over the range (i0,j0) to (i1,j1)
int RG_hist_over_range( cv::Mat &src, cv::Mat &dst, int i0, int j0, int i1, int j1);

// extracts histogram of law filter responses (L5E5 and E5L5 combined)
int law_hist( cv::Mat &src, cv::Mat &dst );