#ifndef CLASSIFICATION_H
#define CLASSIFICATION_H

#include "confusao.h"
#include "read_file.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <float.h>
#include <math.h>
#include <stdint.h>

// Structure that stores a training image with its distance to the test image.
typedef struct {

  image_histogram *node;
  double distance;

} distance_node;

// Calculates the euclidian distance between the test histogram and the 
// training histogram.
int euclidian_dis (double *distance, uint32_t test_pos,
                   uint32_t training_pos,
                   image_histogram_vector *test,
                   image_histogram_vector *training);

// Calculates nearest images of a test_node.
int nearest_vectors (int k, uint32_t test_pos,
                     distance_node *vector,
                     image_histogram_vector *test,
                     image_histogram_vector *training);

// Operates the k classification over a vector containing the respective
// nearest images and extracts the most numerous class.
int classify (int k, distance_node *vector, char **dis_class);


// Runs the classification for every image in the image_histogram_vector
// test and reports accuracy, with optional per-image results and a confusion
// matrix.
int classifier (int k, image_histogram_vector *test,
                image_histogram_vector *training, int detailed,
                int show_confusion_matrix);

#endif
