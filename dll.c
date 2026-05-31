#include <stdlib.h>
#include "dll.h"

//Functia dll_create initializeaza si returneaza o lista dublu inlantuita
dll_t *dll_create(void)
{
	dll_t *list = malloc(sizeof(dll_t));
	if (!list)
		return NULL;

	list->head = NULL;
	list->size = 0;

	return list;
}

//Functia dll_get_nth_node intoarce un pointer la nodul de pe pozitia n din
//lista
dll_node_t *dll_get_nth_node(dll_t *list, unsigned int n)
{
	if (!list || !list->head)
		return NULL;

	if (n >= list->size)
		n = list->size - 1;

	dll_node_t *curr = list->head;
	for (unsigned int i = 0; i < n; i++)
		curr = curr->next;

	return curr;
}

//Functia dll_add_nth_node, pe baza datelor trimise prin pointerul new_data,
//creeaza un nou nod care e adaugat pe pozitia n a listei reprezentata de
//pointerul list
void dll_add_nth_node(dll_t *list, unsigned int n, void *data)
{
	if (!list)
		return;

	dll_node_t *new_node = malloc(sizeof(dll_node_t));
	if (!new_node)
		return;

	new_node->data = data;
	new_node->prev = NULL;
	new_node->next = NULL;

	if (list->size == 0) {
		list->head = new_node;
		list->size = 1;
		return;
	}

	if (n == 0) {
		new_node->next = list->head;
		list->head->prev = new_node;
		list->head = new_node;
		list->size++;
		return;
	}

	if (n >= list->size) {
		dll_node_t *last = dll_get_nth_node(list, list->size - 1);
		last->next = new_node;
		new_node->prev = last;
		list->size++;
		return;
	}

	dll_node_t *curr = dll_get_nth_node(list, n);
	new_node->prev = curr->prev;
	new_node->next = curr;
	curr->prev->next = new_node;
	curr->prev = new_node;
	list->size++;
}

//Functia dll_remove_nth_node elimina din lista list nodul de pe pozitia n
//si il returneaza
dll_node_t *dll_remove_nth_node(dll_t *list, unsigned int n)
{
	if (!list || list->size == 0)
		return NULL;

	dll_node_t *removed;

	if (list->size == 1) {
		removed = list->head;
		list->head = NULL;
		list->size = 0;
		removed->next = NULL;
		removed->prev = NULL;
		return removed;
	}

	if (n == 0) {
		removed = list->head;
		list->head = list->head->next;
		list->head->prev = NULL;
		removed->next = NULL;
		removed->prev = NULL;
		list->size--;
		return removed;
	}

	removed = dll_get_nth_node(list, n);
	removed->prev->next = removed->next;

	if (removed->next)
		removed->next->prev = removed->prev;

	removed->next = NULL;
	removed->prev = NULL;
	list->size--;

	return removed;
}

//Functia dll_get_size intoarce numarul de noduri din lista al carei pointer
//este trimis ca parametru
unsigned int dll_get_size(dll_t *list)
{
	return list ? list->size : 0;
}

//Functia dll_free elibereaza memoria folosita de toate nodurile din lista,
//iar la sfarsit, elibereaza memoria folosita de structura lista
void dll_free(dll_t **pp_list)
{
	if (!pp_list || !*pp_list)
		return;

	dll_node_t *curr = (*pp_list)->head;
	while (curr) {
		dll_node_t *tmp = curr->next;
		free(curr);
		curr = tmp;
	}

	free(*pp_list);
	*pp_list = NULL;
}

//Functia dll_sort ordoneaza lista list cu ajutorul functiei de comparare
//primite ca parametru
void dll_sort(dll_t *list, int (*compare)(void *, void *))
{
	if (!list || list->size < 2)
		return;

	dll_node_t *curr = list->head;
	while (curr && curr->next) {
		dll_node_t *next = curr->next;
		while (next) {
			if (compare(curr->data, next->data) > 0) {
				void *tmp = curr->data;
				curr->data = next->data;
				next->data = tmp;
			}
			next = next->next;
		}
		curr = curr->next;
	}
}
