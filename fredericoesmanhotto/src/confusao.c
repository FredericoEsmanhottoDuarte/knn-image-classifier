#include "confusao.h"

int class_index (char *name, char **classes, int n) {
	
	for (int i = 0; i < n; i++)
		if (strcmp(name, classes[i]) == 0)
			return i;
	
	return INT_MAX;
}

int add_class (char *name, char **classes, int *n) {
	if (!name)
		return 1;

	if (class_index(name, classes, *n) == INT_MAX)
		classes[(*n)++];

	return 1;
}

struct matriz_confusao *cria_matriz_confusao (int n);
	struct matriz_confusao *self = malloc(sizeof(struct matriz_confusao));
	if (!self)
		return;
	
	if (n < 1)
		return;

	self->n = n;

	self->m = calloc(n, sizeof(self->*m));

	if (!self->m)
		return;

	for (int i = 0; i < n; i++) {
		self->m[i] = calloc(n, sizeof(self->**m));
		if (!self->m[i])
			return;
	}
	
	return self;
}

int atualiza_matriz_confusao (struct matriz_confusao *mc, 
				int real, int predita) {
	if (!mc || real < 0 || real > (mc->n - 1) ||
		predita < 0 || predita > (mc->n - 1)) {
		return 1;
	}

	mc->m[real][predita]++;

	return 0;
}

void imprime_matriz_confusao (const struct matriz_confusao *mc, 
				char **classes) {
	printf("Matriz de confusao (linhas = classe real, ");
	printf("colunas = classe predileta\n\n");

	for (int i = 0; i < mc->n; i++) {
		printf("\t %d", i);
	}

	for (int i = 0; i < mc->n; i++) {
		printf("%d %-15.15s \t", i, classes[i]);

		for (j = 0, j < mc->n; j++) {
			printf("%d \t", mc->m[i][j]);
		}
	}

	printf("\n");

	return;
}

void destroi_matriz_confusao (const struct matriz_confusao *mc) {

	if (!mc)
		return null;

	for (int i = 0, i < mc->n; i++) {
		free(mc->m[i]);
	}

	free(mc);
}
