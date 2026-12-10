#include "classification.h"

int euclidian_dis (double *distance, uint32_t test_pos,
                   uint32_t training_pos,
                   image_histogram_vector *test,
                   image_histogram_vector *training) {
  if (!distance || !test || !training ||
      test_pos >= test->count || training_pos >= training->count) {
    fprintf(stderr, "Invalid argument in euclidian_dis\n");
    return 1;
  }
  
  // Checks if the image_histograms are neighbour compatible.
  image_histogram *test_node = &test->vector[test_pos];
  image_histogram *training_node = &training->vector[training_pos];

  if (!test_node->histogram || !training_node->histogram ||
      test_node->neighbours != training_node->neighbours) {
    fprintf(stderr, "Incompatible histograms in euclidian_dis\n");
    return 1;
  }

  int count = test_node->neighbours == 8 ? 256 : 65536;
  double sum = 0.0;

  // Add the squares of the differences between histogram bins.
  for (int i = 0; i < count; i++) {
    double temp = test_node->histogram[i] -
                  training_node->histogram[i];
    sum += temp * temp;
  }

  *distance = sqrt(sum);

  return 0;
}

int nearest_vectors (int k, uint32_t test_pos,
                     distance_node *vector,
                     image_histogram_vector *test,
                     image_histogram_vector *training) {
  if (!vector || !test || !training ||
      k <= 0 || (uint32_t)k > training->count) {
    fprintf(stderr, "Invalid argument in nearest_vectors\n");
    return 1;
  }

  // Start with k empty neighbours and maximum distances.
  for (int n = 0; n < k; n++) {
    vector[n].node = NULL;
    vector[n].distance = DBL_MAX;
  }

  // Compare the test image with every training image.
  for (uint32_t train_pos = 0; train_pos < training->count; train_pos++) {
    double distance;

    if (euclidian_dis(&distance, test_pos, train_pos, test, training)) {
      fprintf(stderr, "Error calculating neighbour distance\n");
      return 1;
    }

    // The last position holds the largest retained distance.
    if (distance >= vector[k - 1].distance) {
      continue;
    }

    int n = k - 1;

    // Move larger distances to the right to make room.
    while (n > 0 && vector[n - 1].distance > distance) {
      vector[n] = vector[n - 1];
      n--;
    }

    vector[n].node = &training->vector[train_pos];
    vector[n].distance = distance;
  }

  return 0;
}

int classify (int k, distance_node *vector, char **dis_class) {
  if (!vector || !dis_class || k <= 0) {
    fprintf(stderr, "Invalid argument in classify\n");
    return 1;
  }

  int best_count = 0;
  char *best = NULL;

  // Count how many times each neighbour's class appears.
  for (int i = 0; i < k; i++) {
    if (!vector[i].node || !vector[i].node->class_name) {
      fprintf(stderr, "Missing class name in classify\n");
      return 1;
    }

    int count = 0;

    for (int j = 0; j < k; j++) {
      if (strcmp(vector[i].node->class_name,
                 vector[j].node->class_name) == 0) {
        count++;
      }
    }

    // On a tie, keep the class of the closest neighbour.
    if (count > best_count) {
      best_count = count;
      best = vector[i].node->class_name;
    }
  }

  *dis_class = best;
  return 0;
}

int classifier (int k, image_histogram_vector *test,
                image_histogram_vector *training, int detailed, int c) {
  if (!test || !training || !test->count || !training->count ||
      k <= 0 || (uint32_t)k > training->count) {
    fprintf(stderr, "Invalid argument in classifier\n");
    return 1;
  }

  if ((size_t)k > SIZE_MAX / sizeof(distance_node)) {
    fprintf(stderr, "Too many neighbours to allocate\n");
    return 1;
  }

	int class_quantity = (int)test->count + (int)training->count;

	char **classes = calloc(class_quantity, sizeof(*classes));

	int n = 0;
	for (uint32_t i = 0; i < test->count; i++) {
		if (add_class(test->vector[i].class_name, classes, &n))
			free(classes);
	}

	for (uint32_t i = 0; i < training->count; i++) {
		if (add_class(training->vector[i].class_name, classes, &n))
			free(classes);
	}

	struct matriz_confusao *self = cria_matriz_confusao(n);

  // Reuse the same neighbour array for every test image.
  distance_node *vector = malloc((size_t)k * sizeof(distance_node));

  if (!vector) {
    fprintf(stderr, "Error allocating neighbours in classifier\n");
    return 1;
  }

  uint32_t correct = 0;

  for (uint32_t i = 0; i < test->count; i++) {
    char *dis_class = NULL;

    if (nearest_vectors(k, i, vector, test, training) ||
        classify(k, vector, &dis_class)) {
      fprintf(stderr, "Error classifying test image %u\n", i);
      free(vector);
      return 1;
    }
	
	int real = class_index(test->vector[i].class_name, classes, n);
	int predita = class_index(dis_class, classes, n);

	if(atualiza_matriz_confusao(self, real, predita)) {
		free(classes);
		destroi_matriz_confusao(self);
	}

    // Compare the predicted class with the real class.
    int result = strcmp(test->vector[i].class_name,
                        dis_class) == 0;

    if (result) {
      correct++;
    }

    if (detailed) {
      printf("%s: %s\n", test->vector[i].full_name,
             result ? "correta" : "incorreta");
    }
  }

	if (c) 
		imprime_matriz_confusao(self, classes);



  // Accuracy is the percentage of correctly classified images.
  printf("Acuracia = %.1f%%\n",
         100.0 * (double)correct / (double)test->count);

  free(vector);
  return 0;
}
