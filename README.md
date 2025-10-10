
# Content Based Information and Retrival

A project implementing content-based information retrieval techniques, focusing on indexing, similarity, and ranking of documents based on their content (rather than metadata).

# Introduction

In this project I implemented a program that allows the user to find similar images to a target image from an image database (CBIR). It finds similar images by extracting features from the target and all database images such as: the center 9X9 square of pixels, a whole image RGB histogram, a partial image RGB histogram, a whole image RG Chromaticity histogram, a partial image RG Chromaticity histogram, a whole image Sobel magnitude image, and a whole image Law filter (L5E5 and E5L5) magnitude image. And finding the distance between the target image’s feature and the database images’ feature by calculating the sum-squared, histogram intersection, or the weighted average of multiple histograms.


For more information and results please refer to the report: content_based_information_retrival_report.pdf

# Implemented Feature Extraction for Content Based Information and Retrival

* Center 9X9 square of pixels
* Whole image RGB histogram
* Partial image RGB histogram
* Whole image RG Chromaticity histogram
* Partial image RG Chromaticity histogram
* Whole image Sobel magnitude image
* Whole image Law filter (L5E5 and E5L5) magnitude image

# Implemented Distance Functions for Content Based Information and Retrival

* Sum-squared
* Histogram intersection
* Weighted average of multiple histograms

# Valid Feature Extraction and Distance Metric Combinations:

* "center" "ssd" 
    * feature extraction method: 9X9 square in the middle of an image
    * distance metric: sum-squared distance
* "whole_color_histogram" "intersection" 
    * feature extraction method: whole image RGB histogram (8 bins)
    * distance metric: histogram instersection
* "RG_chromacity" "intersection" 
    * feature extraction method: whole image RG Chromacity histogram (16 bins)
    * distance metric: histogram instersection
* "split_halves_histogram_RGB" "avg_intersection" 
    * feature extraction method: 2 RGB histogram (8 bins) one for the top and bottom half of the image
    * distance metric: weighted average of 2 histogram instersections (50%/50%)
* "texture_color_RGB" "avg_intersection" 
    * feature extraction method: a whole image RGB histogram (8 bins) and a whole image histogram (8 bins) of the Sobel magnitude image
    * distance metric: weighted average of 2 histogram instersections (50%/50%)
* "split_halves_histogram_RG" "avg_intersection" 
    * feature extraction method: 2 RG Chromacity histogram (16 bins) one for the top and bottom half of the image
    * distance metric: weighted average of 2 histogram instersections (50%/50%)
* "texture_color_RG" "avg_intersection" 
    * feature extraction method: a whole image RG Chromacity histogram (16 bins) and a whole image histogram (8 bins) of the Sobel magnitude image
    * distance metric: weighted average of 2 histogram instersections (50%/50%)
* "law" "intersection"
    * feature extraction method: a whole image texture histogram (8 bins) of the magnitude of L5E5 and E5L5 law filters
    * distance metric: histogram instersection
* "law_and_RGB" "avg_intersection"
    * feature extraction method: a whole image RGB histogram (8 bins) and a whole image texture histogram (8 bins) of the magnitude of L5E5 and E5L5 law filters
    * distance metric: weighted average of 2 histogram instersections (50%/50%)
* "blueberry_fv" "blueberry_dist" 
    * feature extraction method: a whole image RGB histogram (8 bins) and a RGB histogram (8 bins) of the middle third column of the image
    * distance metric: weighted average of 2 histogram instersections (30%/70%)

