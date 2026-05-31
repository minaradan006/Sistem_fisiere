#include <string.h>
#include <stdio.h>
#include "trie.h"
#include "dll.h"
#include "filesystem.h"

//Functia trie_create_node initializeaza si returneaza un nod nou de tip
//trie_node_t
trie_node_t *trie_create_node(trie_t *trie)
{
	trie_node_t *new_node = malloc(sizeof(trie_node_t));

	if (!new_node)
		return NULL;

	new_node->value = NULL;
	new_node->end_of_word = 0;

	new_node->children = malloc(trie->alphabet_size * sizeof(trie_node_t*));

	if (!new_node->children) {
		free(new_node);
		return NULL;
	}

	for (int i = 0; i < trie->alphabet_size; i++)
		new_node->children[i] = NULL;

	new_node->n_children = 0;
	return new_node;
}

//Functia trie_create initializeaza si returneaza un trie nou
trie_t *trie_create(int data_size, int alphabet_size, char *alphabet,
					void (*free_value_cb)(void*))
{
	trie_t *trie = malloc(sizeof(trie_t));

	if (!trie)
		return NULL;

	trie->data_size = data_size;
	trie->free_value_cb = free_value_cb;

	trie->alphabet_size = alphabet_size;
	trie->alphabet = malloc(alphabet_size + 1);
	strcpy(trie->alphabet, alphabet);

	trie->root = trie_create_node(trie);

	if (!trie->root) {
		free(trie);
		return NULL;
	}

	trie->size = 0;
	trie->nNodes = 1;

	return trie;
}

void trie_insert_helper(trie_t *trie, trie_node_t *curr, char *key, void *value)
{
	if (!trie)
		return;

	if (*key == '\0') {
		curr->end_of_word = 1;

		if (!curr->value) {
			trie->size++;
			curr->value = dll_create();
		}

		dll_add_nth_node((dll_t *)curr->value, ((dll_t*)curr->value)->size, value);

		return;
	}

	int idx = *key - 'a';

	if (idx < 0 || idx >= trie->alphabet_size)
		return;

	if (!curr->children[idx]) {
		curr->children[idx] = trie_create_node(trie);
		curr->n_children++;
		trie->nNodes++;
	}

	trie_insert_helper(trie, curr->children[idx], key + 1, value);

	return;
}

//Functia trie_insert insereaza o cheie si asociaza o valoare in trie
void trie_insert(trie_t *trie, char *key, void *value)
{
	if (!trie)
		return;

	trie_insert_helper(trie, trie->root, key, value);
}

void* trie_search_helper(trie_t *trie, trie_node_t *curr, char *key)
{
	if (!trie)
		return NULL;

	if (!curr)
		return NULL;

	if (*key == '\0')
		return curr->end_of_word ? curr->value :  NULL;

	int idx = *key - 'a';

	if (idx < 0 || idx >= trie->alphabet_size)
		return NULL;

	return trie_search_helper(trie, curr->children[idx], key + 1);
}

//Fuctia trie_search cauta o cheie si returneaza valoarea asociata sau NULL
//daca nu exista
void* trie_search(trie_t *trie, char *key)
{
	if (!trie)
		return NULL;

	return trie_search_helper(trie, trie->root, key);
}

int trie_remove_helper(trie_t* trie, trie_node_t* curr, char* key)
{
	if (!curr)
		return 0;

	if (*key == '\0') {
		if (!curr->end_of_word)
			return 0;

		if (curr->value)
			trie->free_value_cb(curr->value);

		curr->value = NULL;
		curr->end_of_word = 0;
		trie->size--;

		return curr->n_children == 0;
	}

	int idx = *key - 'a';
	if (idx < 0 || idx >= trie->alphabet_size)
		return 0;

	if (!curr->children[idx])
		return 0;

	int delete = trie_remove_helper(trie, curr->children[idx], key + 1);

	if (delete) {
		free(curr->children[idx]->children);
		free(curr->children[idx]);
		curr->children[idx] = NULL;
		curr->n_children--;
		trie->nNodes--;

		return curr->n_children == 0 && !curr->end_of_word;
	}

	return 0;
}

//Functia trie_remove sterge o cheie din trie
void trie_remove(trie_t* trie, char* key) 
{
	if (!trie)
		return;

	if (!trie_search(trie, key))
		return;

	trie_remove_helper(trie, trie->root, key);
}

void trie_free_helper(trie_t *trie, trie_node_t *curr)
{
	if (!curr)
		return;

	for (int i = 0; i < trie->alphabet_size; i++)
		if (curr->children[i])
			trie_free_helper(trie, curr->children[i]);

	if (curr->value)
		trie->free_value_cb(curr->value);

	free(curr->children);
	free(curr);
}

//Functia trie_free elibereaza memoria alocata unui trie
void trie_free(trie_t **pTrie)
{
	if (!pTrie || !*pTrie)
		return;

	trie_free_helper(*pTrie, (*pTrie)->root);
	free((*pTrie)->alphabet);
	free(*pTrie);

	*pTrie = NULL;
}
