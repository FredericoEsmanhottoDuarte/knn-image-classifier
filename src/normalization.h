#ifndef NORMALIZATION_H
#define NORMALIZATION_H

#include "read_file.h"
#include <math.h>    
#include <stdint.h>  
#include <stdio.h> 

// Functions for normalization: include min-max and zscore.
// "_pos" functions calculate for one array slot and the 
// subsequent function calculates for the entire array.

int min_max_pos (int pos, image_histogram_vector *test,
                 image_histogram_vector *training);

int min_max (image_histogram_vector *test,
             image_histogram_vector *training);

int zscore_pos (int pos, image_histogram_vector *test,
                image_histogram_vector *training);

int zscore (image_histogram_vector *test,
            image_histogram_vector *training);

#endif
