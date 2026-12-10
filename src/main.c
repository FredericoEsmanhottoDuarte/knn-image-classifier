#include "arguments.h"
#include "classification.h"
#include "normalization.h"
#include "read_file.h"

// Open and read test and training file, apply normalization if necessary,
// run classification.
int run (arguments *args,
                image_histogram_vector *test,
                image_histogram_vector *training) {
  // Read the training histograms first.
  FILE *file = fopen(args->training_path, "r");

  if (!file) {
    fprintf(stderr, "Could not open training file: %s\n",
            args->training_path);
    return 1;
  }

  int error = read_file(file, training);
  fclose(file);

  if (error) {
    fprintf(stderr, "Error reading training file\n");
    return 1;
  }

  // Read the histograms that will be classified.
  file = fopen(args->test_path, "r");

  if (!file) {
    fprintf(stderr, "Could not open test file: %s\n",
            args->test_path);
    return 1;
  }

  error = read_file(file, test);
  fclose(file);

  if (error) {
    fprintf(stderr, "Error reading test file\n");
    return 1;
  }

  // k cannot exceed training size; LBP sizes must match.
  if ((uint32_t)args->k > training->count ||
      test->vector[0].neighbours != training->vector[0].neighbours) {
    fprintf(stderr, "Invalid k or histogram size\n");
    return 1;
  }

  // Normalize according to the provided n, if it exists.
  if (args->normalization) {
    if (strcmp(args->normalization, "min-max") == 0) {
      error = min_max(test, training);
    }
    else {
      error = zscore(test, training);
    }

    if (error) {
      fprintf(stderr, "Error normalizing vectors\n");
      return 1;
    }
  }

  // Classify the test images and print the accuracy.
  if (classifier(args->k, test, training, args->detailed, args->c)) {
    fprintf(stderr, "Error classifying vectors\n");
    return 1;
  }

  return 0;
}

// Receive arguments, initialize structures for the program,
// operate on those structures and free them in the end.
int main (int argc, char **argv) {
  arguments args;

  if (parse_arguments(argc, argv, &args)) {
    fprintf(stderr, "Usage: %s -t train.txt -v test.txt -k K\n",
            argv[0]);
    fprintf(stderr, "       [-n min-max|z-score] [-d] [-c]\n");
    return 1;
  }

  // Initialize the array with zero, so freeing is always safe.
  image_histogram_vector test = {0};
  image_histogram_vector training = {0};

  int status = run(&args, &test, &training);

  // Free both datasets, including when run() reports an error.
  free_image_his_vector_fields(&test);
  free_image_his_vector_fields(&training);

  return status;
}
