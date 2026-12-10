#ifndef ARGUMENTS_H
#define ARGUMENTS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {

  const char *training_path;
  const char *test_path;
  const char *normalization;
  int k;
  int detailed;
  int c;

} arguments;

int parse_arguments (int argc, char **argv, arguments *self);

#endif
