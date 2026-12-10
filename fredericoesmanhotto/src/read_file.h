#ifndef READ_FILE_H
#define READ_FILE_H

#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

// Declaration of two structs, the first one stores each histogram
// line of the file, and the second stores all of them.

typedef struct {

  char *full_name;
  char *class_name;
  uint32_t width;
  uint32_t height;
  int neighbours;
  double *histogram;

} image_histogram;

typedef struct {

  image_histogram *vector;
  uint32_t count;

} image_histogram_vector;

// Functions for freeing structures.

void free_image_his_fields (image_histogram *self);

void free_image_his (image_histogram *self);

void free_image_his_vector_fields (image_histogram_vector *self);

void free_image_his_vector (image_histogram_vector *self);

// Functions for reading an histogram.txt file

int read_names (FILE *file, image_histogram *self);

int read_histogram (FILE *file, image_histogram *self);

int read_file (FILE *file, image_histogram_vector *self);

#endif
