#include "confusao.h"
#include <inttypes.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int class_index (const char *name, char **classes, int n) {
  for (int i = 0; i < n; i++) {
    if (strcmp(name, classes[i]) == 0)
      return i;
  }

  return -1;
}

int add_class (char *name, char **classes, int *n) {
  if (!name)
    return 1;

  if (class_index(name, classes, *n) == -1) {
    if (*n == INT_MAX)
      return 1;

    classes[(*n)++] = name;
  }

  return 0;
}

struct matriz_confusao *cria_matriz_confusao (int n) {
  if (n < 1)
    return NULL;

  struct matriz_confusao *mc = malloc(sizeof(*mc));
  if (!mc)
    return NULL;

  mc->n = n;
  mc->m = calloc(n, sizeof(*mc->m));
  if (!mc->m) {
    free(mc);
    return NULL;
  }

  for (int i = 0; i < n; i++) {
    mc->m[i] = calloc(n, sizeof(*mc->m[i]));
    if (!mc->m[i]) {
      mc->n = i;
      destroi_matriz_confusao(mc);
      return NULL;
    }
  }

  return mc;
}

int atualiza_matriz_confusao (struct matriz_confusao *mc,
                             int real, int predita) {
  if (!mc || real < 0 || real >= mc->n ||
      predita < 0 || predita >= mc->n)
    return 1;

  mc->m[real][predita]++;
  return 0;
}

void imprime_matriz_confusao (const struct matriz_confusao *mc,
                             char **classes) {
  printf("Matriz de confusao (linhas = classe real, colunas = classe predita)\n");

  printf("%12s", "");
  for (int i = 0; i < mc->n; i++)
    printf("%12d", i);
  printf("\n");

  for (int i = 0; i < mc->n; i++) {
    printf("%12d", i);
    for (int j = 0; j < mc->n; j++)
      printf("%12" PRIu32, mc->m[i][j]);
    printf("  %s\n", classes[i]);
  }
}

void destroi_matriz_confusao (struct matriz_confusao *mc) {
  if (!mc)
    return;

  for (int i = 0; i < mc->n; i++)
    free(mc->m[i]);

  free(mc->m);
  free(mc);
}
