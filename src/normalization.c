#include "normalization.h"

int min_max_pos (int pos, image_histogram_vector *test,
                 image_histogram_vector *training) {
  double max = training->vector[0].histogram[pos];
  double min = training->vector[0].histogram[pos];

  // Find min and max using training data only.
  for (uint32_t i = 0; i < training->count; i++) {
    if (max < training->vector[i].histogram[pos]) {
      max = training->vector[i].histogram[pos];
    }

    if (min > training->vector[i].histogram[pos]) {
      min = training->vector[i].histogram[pos];
    }
  }

  // Use the same min and max to normalize the test data.
  for (uint32_t i = 0; i < test->count; i++) {
    if (max == min) {
      test->vector[i].histogram[pos] = 0.0;
    }
    else {
      test->vector[i].histogram[pos] =
          (test->vector[i].histogram[pos] - min) / (max - min);
    }
  }

  for (uint32_t i = 0; i < training->count; i++) {
    if (max == min) {
      training->vector[i].histogram[pos] = 0.0;
    }
    else {
      training->vector[i].histogram[pos] =
          (training->vector[i].histogram[pos] - min) /
          (max - min);
    }
  }

  return 0;
}

int min_max (image_histogram_vector *test,
             image_histogram_vector *training) {
  if (!test || !training || !test->count || !training->count ||
      test->vector[0].neighbours != training->vector[0].neighbours) {
    fprintf(stderr, "Invalid histograms in min_max\n");
    return 1;
  }

  int count = training->vector[0].neighbours == 8 ? 256 : 65536;

  // Normalize every position of the histogram.
  for (int i = 0; i < count; i++) {
    min_max_pos(i, test, training);
  }

  return 0;
}

int zscore_pos (int pos, image_histogram_vector *test,
                image_histogram_vector *training) {
  double sum = 0.0;

  // Calculate the mean using the training images.
  for (uint32_t i = 0; i < training->count; i++) {
    sum += training->vector[i].histogram[pos];
  }

  double avg = sum / (double)training->count;
  sum = 0.0;

  // Calculate the standard deviation using the same images.
  for (uint32_t i = 0; i < training->count; i++) {
    double temp = training->vector[i].histogram[pos] - avg;
    sum += temp * temp;
  }

  double deviation = sqrt(sum / (double)training->count);

  // Use the training mean and deviation for the test images.
  for (uint32_t i = 0; i < test->count; i++) {
    if (deviation == 0.0) {
      test->vector[i].histogram[pos] = 0.0;
    }
    else {
      test->vector[i].histogram[pos] =
          (test->vector[i].histogram[pos] - avg) / deviation;
    }
  }

  for (uint32_t i = 0; i < training->count; i++) {
    if (deviation == 0.0) {
      training->vector[i].histogram[pos] = 0.0;
    }
    else {
      training->vector[i].histogram[pos] =
          (training->vector[i].histogram[pos] - avg) / deviation;
    }
  }

  return 0;
}

int zscore (image_histogram_vector *test,
            image_histogram_vector *training) {
  if (!test || !training || !test->count || !training->count ||
      test->vector[0].neighbours != training->vector[0].neighbours) {
    fprintf(stderr, "Invalid histograms in zscore\n");
    return 1;
  }

  int count = training->vector[0].neighbours == 8 ? 256 : 65536;

  // Normalize each histogram position independently.
  for (int i = 0; i < count; i++) {
    zscore_pos(i, test, training);
  }

  return 0;
}
