#include <string.h>
#include <stdio.h>
#include "heap.h"

//indicele parintelui
#define GO_UP(x) (((x) - 1) >> 1)
//indicele copilului stang
#define GO_LEFT(x) (((x) << 1) + 1)
//indicele copilului drept
#define GO_RIGHT(x) (((x) << 1) + 2)

//Functia heap_create aloca memorie pentru un heap nou si il returneaza
heap_t *heap_create(int (*cmp_f)(void *, void *), size_t data_size)
{
	heap_t *heap = malloc(sizeof(*heap));

	if (!heap)
		return NULL;

	heap_t heap_struct = (heap_t){.arr = malloc(5 * data_size),
								  .capacity = 5,
								  .data_size = data_size,
								  .size = 0,
								  .cmp = cmp_f};

	if (!heap_struct.arr)
		return NULL;

	*heap = heap_struct;
	return heap;
}

//Functia __heap_insert_fix reechilibreaza heap-ul dupa inserarea unui element
//nou
static void __heap_insert_fix(heap_t *heap, int pos)
{
	int p = GO_UP(pos);
	char *arr = heap->arr;

	while(pos > 0 && heap->cmp(&arr[p * heap->data_size],
		  &arr[pos * heap->data_size]) > 0) {
		char tmp[heap->data_size];

		memcpy(tmp, &arr[p * heap->data_size], heap->data_size);
		memcpy(&arr[p * heap->data_size] ,&arr[pos * heap->data_size], heap->data_size);
		memcpy(&arr[pos * heap->data_size], tmp, heap->data_size);

		pos = p;
		p = GO_UP(pos);
	}
}

//Functia heap_insert insereaza un nou element in heap
void heap_insert(heap_t *heap, void *data)
{
	char *arr = heap->arr;

	memcpy(&arr[heap->size * heap->data_size], data, heap->data_size);
	__heap_insert_fix(heap, heap->size);
	heap->size++;

	if (heap->size == heap->capacity) {
		heap->capacity *= 2;

		heap->arr = realloc(heap->arr, heap->capacity * heap->data_size);
		if (!heap->arr) {
			free(heap->arr);
			return;
		}
	}
}

//Functia heap_top returneaza adresa elementului aflat in varful heap-ului
void *heap_top(heap_t *heap)
{
	if (!heap || !heap->size)
		return NULL;

	return (char *)heap->arr;
}

//Functia __heap_pop_fix reechilibreaza heap-ul dupa eliminarea elementului
//aflat in varful heap-ului
static void __heap_pop_fix(heap_t *heap, int pos)
{
	char *arr = heap->arr;
	int size = heap->size;

	while (1) {
		int p = pos;
		int l = GO_LEFT(pos);
		int r = GO_RIGHT(pos);

		if (l < size && heap->cmp(&arr[l * heap->data_size], &arr[p * heap->data_size]) < 0)
			p = l;

		if (r < size && heap->cmp(&arr[r * heap->data_size], &arr[p * heap->data_size]) < 0)
			p = r;

		if (p == pos)
			break;

		char tmp[heap->data_size];

		memcpy(tmp, &arr[pos * heap->data_size], heap->data_size);
		memcpy(&arr[pos * heap->data_size], &arr[p * heap->data_size], heap->data_size);
		memcpy(&arr[p * heap->data_size], tmp, heap->data_size);

		pos = p;
	}
}

//Functia heap_pop elimina elementul aflat in varful heap-ului
void heap_pop(heap_t *heap)
{
	char *arr = heap->arr;

	memcpy(&arr[0], &arr[(heap->size - 1) * heap->data_size], heap->data_size);
	heap->size--;

	__heap_pop_fix(heap, 0);
}

//Functia heap_empty verifica daca heap-ul este gol
int heap_empty(heap_t *heap)
{
	return heap->size <= 0;
}

//Functia heap_free elibereaza memoria alocata unui heap
void heap_free(heap_t *heap)
{
	if (!heap)
		return;

	free(heap->arr);
	free(heap);
}
