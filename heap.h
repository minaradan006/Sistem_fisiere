#ifndef HEAP_H
#define HEAP_H

#include <stdlib.h>

typedef struct {
	void *arr;
	int size;
	int capacity;
	size_t data_size;
	int (*cmp)(const void *key1, const void *key2);
} heap_t;

heap_t *heap_create(int (*cmp_f)(void *, void *), size_t data_size);
void heap_insert(heap_t *heap, void *data);
void *heap_top(heap_t *heap);
void heap_pop(heap_t *heap);
int heap_empty(heap_t *heap);
void heap_free(heap_t *heap);
int str_cmp(const void *k1, const void *k2);
int int_cmp_desc(const void *k1, const void *k2);

#endif
