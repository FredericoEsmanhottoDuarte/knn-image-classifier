#include "arguments.h"

int parse_arguments (int argc, char **argv, arguments *self) {
  if (!self || !argv) {
    fprintf(stderr, "NULL argument in parse_arguments\n");
    return 1;
  }

  // Start with empty options.
  *self = (arguments){0};

  // Read each option. Options with values use the next argument.
  for (int i = 1; i < argc; i++) {
    if (strcmp(argv[i], "-d") == 0) {
      self->detailed = 1;
    }
    else if (strcmp(argv[i], "-c") == 0) {
      self->c = 1;
    }
    else if (i + 1 >= argc) {
      fprintf(stderr, "Missing value for option %s\n", argv[i]);
      return 1;
    }
    else if (strcmp(argv[i], "-t") == 0) {
      self->training_path = argv[++i];
    }
    else if (strcmp(argv[i], "-v") == 0) {
      self->test_path = argv[++i];
    }
    else if (strcmp(argv[i], "-n") == 0) {
      self->normalization = argv[++i];

      if (strcmp(self->normalization, "min-max") != 0 &&
          strcmp(self->normalization, "z-score") != 0) {
        fprintf(stderr, "Invalid normalization method\n");
        return 1;
      }
    }
    else if (strcmp(argv[i], "-k") == 0) {
      if (i + 1 >= argc) {
        fprintf(stderr, "Missing value for -k\n");
        return 1;
      }

      self->k = atoi(argv[++i]);

      if (self->k <= 0) {
        fprintf(stderr, "Invalid value for -k\n");
        return 1;
      }
    }
    else {
      fprintf(stderr, "Unknown option: %s\n", argv[i]);
      return 1;
    }
  }

  // Training file, test file and k are required.
  if (!self->training_path || !self->test_path || !self->k) {
    fprintf(stderr, "Missing required arguments: -t, -v or -k\n");
    return 1;
  }

  return 0;
}
