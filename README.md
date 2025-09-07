Sidney La Fontaine

1. I don't have any videos for this project
2. I use MacOS and VSCode as my IDE (along with a makefile) to run and compile my code
3. my program's executable is called 'run' and expects 5 inputs in this order:

./run path_to_target_image path_to_image_database_folder feature_extraction_method distance_metric N_matches_to_return

Here are all the valid feature extraction method and distance metric combinations:

"center" "ssd" 
feature extraction method: 9X9 square in the middle of an image
distance metric: sum-squared distance

"whole_color_histogram" "intersection" 
feature extraction method: whole image RGB histogram (8 bins)
distance metric: histogram instersection

"RG_chromacity" "intersection" 
feature extraction method: whole image RG Chromacity histogram (16 bins)
distance metric: histogram instersection

"split_halves_histogram_RGB" "avg_intersection" 
feature extraction method: 2 RGB histogram (8 bins) one for the top and bottom half of the image
distance metric: weighted average of 2 histogram instersections (50%/50%)

"texture_color_RGB" "avg_intersection" 
feature extraction method: a whole image RGB histogram (8 bins) and a whole image histogram (8 bins) of the Sobel magnitude image
distance metric: weighted average of 2 histogram instersections (50%/50%)

"split_halves_histogram_RG" "avg_intersection" 
feature extraction method: 2 RG Chromacity histogram (16 bins) one for the top and bottom half of the image
distance metric: weighted average of 2 histogram instersections (50%/50%)

"texture_color_RG" "avg_intersection" 
feature extraction method: a whole image RG Chromacity histogram (16 bins) and a whole image histogram (8 bins) of the Sobel magnitude image
distance metric: weighted average of 2 histogram instersections (50%/50%)

"law" "intersection"
feature extraction method: a whole image texture histogram (8 bins) of the magnitude of L5E5 and E5L5 law filters
distance metric: histogram instersection

"law_and_RGB" "avg_intersection"
feature extraction method: a whole image RGB histogram (8 bins) and a whole image texture histogram (8 bins) of the magnitude of L5E5 and E5L5 law filters
distance metric: weighted average of 2 histogram instersections (50%/50%)

"blueberry_fv" "blueberry_dist" 
feature extraction method: a whole image RGB histogram (8 bins) and a RGB histogram (8 bins) of the middle third column of the image
distance metric: weighted average of 2 histogram instersections (30%/70%)

4. I completed 3 extensions: 
The first is implementing whole and partial image RGB and RG chromacity histogram feature extaction, and I implemented it so the user can use either type of historgram from tasks 2-4 in this homework (the executable instruction are listed under 3). 

The second extension is a basic IDE, when you run any executable 2 windows will pop up, the first, labeled "target image", is the target image, the second window will be labeled "closest Nth image to target image" (but will have a number instead of N, which is its similarity ranking compared to the target image, starting at 1). A user can scroll through all the similar images using the keys 'n' for the next most similar image and 'p' for the previous most similar image, the window label will change to indicate the current image's similarity ranking. The images will loop, so if the user asks for the 5 most similar images when the user is at image 5 and types 'n' it will display image 1, and if they are at image 1 and type 'p' it will display image 5. If the user wants to quit they can type 'q'.

The third is implementing a whole image texture histogram (8 bins) of the magnitude of L5E5 and E5L5 law filters. The user can use just the law filter texture histogram or the law filter texture histogram and a whole image RGB histogram as the feature vectors (the executable instruction are listed under 3).

5. I am not using any time travel days