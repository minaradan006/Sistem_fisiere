#ifndef DLL_H
#define DLL_H

typedef struct dll_node_t dll_node_t;
struct dll_node_t {
	void *data;
	struct dll_node_t *prev, *next;
};

typedef struct dll_t dll_t;
struct dll_t {
	dll_node_t *head;
	unsigned int size;
};

dll_t *dll_create(void);
dll_node_t *dll_get_nth_node(dll_t *list, unsigned int n);
void dll_add_nth_node(dll_t *list, unsigned int n, void *data);
dll_node_t *dll_remove_nth_node(dll_t *list, unsigned int n);
unsigned int dll_get_size(dll_t *list);
void dll_free(dll_t **pp_list);
void dll_sort(dll_t *list, int (*compare)(void *, void *));

#endif
