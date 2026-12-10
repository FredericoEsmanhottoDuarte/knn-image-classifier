#include "read_file.h"

// Free inside data of image_histogram.
void free_image_his_fields (image_histogram *self) {
  if (!self) {
    return;
  }

  // Free the fields.
  free(self->full_name);
  free(self->class_name);
  free(self->histogram);

  self->full_name = NULL;
  self->class_name = NULL;
  self->histogram = NULL;
}

// Free actual image_histogram 
void free_image_his (image_histogram *self) {
  if (!self) {
    return;
  }

  free_image_his_fields(self);
  free(self);
}

// Free image_histogram_vector inside data.
void free_image_his_vector_fields (image_histogram_vector *self) {
  if (!self) {
    return;
  }

  // Free each image before freeing the array of images.
  for (uint32_t i = 0; i < self->count; i++) {
    free_image_his_fields(&self->vector[i]);
  }

  free(self->vector);
  self->vector = NULL;
  self->count = 0;
}

// Free the actual image_histogram_vector array.
void free_image_his_vector (image_histogram_vector *self) {
  if (!self) {
    return;
  }

  free_image_his_vector_fields(self);
  free(self);
}

//Read the full_name and class_name of one histogram line.
int read_names (FILE *file, image_histogram *self) {
  if (!file || !self) {
    fprintf(stderr, "NULL argument in read_names\n");
    return 1;
  }

  size_t capacity = 16;
  size_t size = 0;
  char *full_temp = malloc(capacity);

  if (!full_temp) {
    fprintf(stderr, "Error allocating name in read_names\n");
    return 1;
  }

  int c = fgetc(file);

  // Read the image name until the first whitespace character.
  while (c != EOF && !isspace((unsigned char)c)) {
    if (size + 1 >= capacity) {
      if (capacity > SIZE_MAX / 2) {
        fprintf(stderr, "Image name is too long\n");
        free(full_temp);
        return 1;
      }

      capacity *= 2;
      char *temp = realloc(full_temp, capacity);

      if (!temp) {
        fprintf(stderr, "Error expanding name in read_names\n");
        free(full_temp);
        return 1;
      }

      full_temp = temp;
    }

    full_temp[size++] = (char)c;
    c = fgetc(file);
  }

  if (ferror(file) || size == 0) {
    fprintf(stderr, "Error reading image name\n");
    free(full_temp);
    return 1;
  }

  full_temp[size] = '\0';

  // Names must follow Class_number.pgm.
  char *separator = strrchr(full_temp, '_');
  char *extension = strrchr(full_temp, '.');
  
  // No separator or extension found, or if found "Class" is absent, 
  // extension is not a .pgm, or there are no numbers between 
  // '_' and '.'.
  if (!separator || separator == full_temp ||
      !extension || strcmp(extension, ".pgm") != 0 ||
      separator + 1 == extension) {
    fprintf(stderr, "Invalid image name: %s\n", full_temp);
    free(full_temp);
    return 1;
  }

  // The characters after '_' and before '.pgm' must be digits.
  for (char *number = separator + 1;
       number < extension; number++) {
    if (!isdigit((unsigned char)*number)) {
      fprintf(stderr, "Invalid image number: %s\n", full_temp);
      free(full_temp);
      return 1;
    }
  }

  // The class is the part before the final underscore.
  size_t class_size = (size_t)(separator - full_temp);
  char *class_temp = malloc(class_size + 1);

  if (!class_temp) {
    fprintf(stderr, "Error allocating class in read_names\n");
    free(full_temp);
    return 1;
  }

  memcpy(class_temp, full_temp, class_size);
  class_temp[class_size] = '\0';

  self->class_name = class_temp;
  self->full_name = full_temp;

  return 0;
}
//Read the histogram section of a line.
int read_histogram (FILE *file, image_histogram *self) {
  if (!file || !self) {
    fprintf(stderr, "NULL argument in read_histogram\n");
    return 1;
  }

  // Read the width, height and the number of LBP neighbours.
  if (fscanf(file, "%" SCNu32 " %" SCNu32 " %d",
             &self->width, &self->height,
             &self->neighbours) != 3) {
    fprintf(stderr, "Error reading histogram header\n");
    return 1;
  }

  uint32_t count;

  if (self->neighbours == 8) {
    count = 256;
  }
  else if (self->neighbours == 16) {
    count = 65536;
  }
  else {
    fprintf(stderr, "Invalid number of LBP neighbours\n");
    return 1;
  }

  if (self->width == 0 || self->height == 0) {
    fprintf(stderr, "Invalid image width or height\n");
    return 1;
  }

  // Store as doubles to allow later normalization.
  double *temp = malloc((size_t)count * sizeof(double));

  if (!temp) {
    fprintf(stderr, "Error allocating histogram\n");
    return 1;
  }

  for (uint32_t i = 0; i < count; i++) {
    uint32_t value;

    if (fscanf(file, "%" SCNu32, &value) != 1) {
      fprintf(stderr, "Error reading histogram %u\n", i);
      free(temp);
      return 1;
    }

    temp[i] = (double)value;
  }

  self->histogram = temp;

  return 0;
}

int read_file (FILE *file, image_histogram_vector *self) {
  if (!file || !self || self->vector || self->count) {
    fprintf(stderr, "Invalid argument in read_file\n");
    return 1;
  }

  size_t capacity = 8;
  self->vector = malloc(capacity * sizeof(*self->vector));

  if (!self->vector) {
    fprintf(stderr, "Error allocating image vector\n");
    return 1;
  }

  // Read one image and its histogram at a time.
  while (1) {
    int c;

    do {
      c = fgetc(file);
    }
    while (c != EOF && isspace((unsigned char)c));

    if (c == EOF) {
      if (!ferror(file) && self->count > 0) {
        return 0;
      }
      fprintf(stderr, "Empty file or error reading file\n");
      break;
    }

    // Return the first character so read_names can read it.
    if (ungetc(c, file) == EOF) {
      fprintf(stderr, "Error returning character to file\n");
      break;
    }

    if (self->count == UINT32_MAX) {
      fprintf(stderr, "Too many images in input file\n");
      break;
    }

    if (self->count == capacity) {
      if (capacity > SIZE_MAX / 2 / sizeof(*self->vector)) {
        fprintf(stderr, "Image vector is too large\n");
        break;
      }

      // Double the capacity when the array becomes full.
      size_t new_capacity = capacity * 2;
      image_histogram *temp = realloc(self->vector,
          new_capacity * sizeof(*self->vector));

      if (!temp) {
        fprintf(stderr, "Error expanding image vector\n");
        break;
      }

      self->vector = temp;
      capacity = new_capacity;
    }

    image_histogram temp2 = {0};

    if (read_names(file, &temp2) ||
        read_histogram(file, &temp2)) {
      fprintf(stderr, "Error reading image %u\n", self->count);
      free_image_his_fields(&temp2);
      break;
    }

    // All images in one file must have the same LBP size.
    if (self->count &&
        temp2.neighbours != self->vector[0].neighbours) {
      fprintf(stderr, "Mixed LBP sizes in the input file\n");
      free_image_his_fields(&temp2);
      break;
    }

    self->vector[self->count++] = temp2;
  }

  // Clean up all images already read if any error occurs.
  free_image_his_vector_fields(self);
  fprintf(stderr, "Error processing input file\n");
  return 1;
}
