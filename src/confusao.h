#ifndef CONFUSAO_H
#define CONFUSAO_H

#include <stdint.h>

int class_index (const char *name, char **classes, int n);

int add_class (char *name, char **classes, int *n);

struct matriz_confusao {
  int n;
  uint32_t **m;
};

struct matriz_confusao *cria_matriz_confusao (int n);

int atualiza_matriz_confusao (struct matriz_confusao *mc,
                             int real, int predita);

void imprime_matriz_confusao (const struct matriz_confusao *mc,
                             char **classes);

void destroi_matriz_confusao (struct matriz_confusao *mc);

#endif
