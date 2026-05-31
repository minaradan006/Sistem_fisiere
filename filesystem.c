#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "dll.h"
#include "trie.h"
#include "heap.h"
#include "filesystem.h"

//Functia init_file initializeaza si returneaza un fisier
file_data *init_file(char *id, int score, dll_t *keywords, int n_keywords)
{
	file_data *new_file = malloc(sizeof(file_data));

	if (!new_file)
		return NULL;

	new_file->id = malloc(strlen(id) + 1);

	if (!new_file->id) {
		free(new_file);
		return NULL;
	}

	strcpy(new_file->id, id);
	new_file->score = score;
	new_file->keywords = keywords;
	new_file->n_keywords = n_keywords;

	return new_file;
}

//Functia add adauga un fisier cu id, score, keywords la lista de fisiere si
//la fiecare cuvant cheie din trie-ul de cuvinte cheie pe care il contine in
//lista keywords
void add(dll_t *files, char *id, int score, dll_t *keywords, trie_t *keyword_trie,
		 FILE *fout)
{
	file_data *f = init_file(id, score, keywords, keywords->size);

	if (!f)
		return;

	int exists = 0;

	if (files->size) {
		dll_node_t *curr_file = files->head;

		while (curr_file) {
			file_data *curr_data = (file_data *)curr_file->data;
			if (!strcmp(curr_data->id, f->id)) {
				exists = 1;
				break;
			}
			curr_file = curr_file->next;
		}
	}

	if (exists) {
		free_file_data(f);
		fprintf(fout, "EXISTS\n");
		return;
	}

	dll_add_nth_node(files, files->size, f);

	dll_node_t *keyword_node = f->keywords->head;
	for (int i = 0; i < f->n_keywords; i++) {
		char *keyword = (char *)keyword_node->data;
		trie_insert(keyword_trie, keyword, f);
		keyword_node = keyword_node->next;
	}

	fprintf(fout, "OK\n");
}

//Functia free_file_data elibereaza memoria alocata unui fisier
void free_file_data(file_data *f)
{
	dll_node_t *node = f->keywords->head;
	while (node) {
		char *kw = (char *)node->data;
		free(kw);
		node = node->next;
	}

	dll_free(&f->keywords);
	free(f->id);
	free(f);
}

//Functia del sterge fisierul cu id-ul id din lista de fisiere si din trie-ul
//de cuvinte cheie la fiecare cuvant cheie al sau
void del(dll_t *files, char *id, trie_t *keyword_trie, FILE *fout)
{
	dll_node_t *curr_file = files->head;
	int idx = 0;

	while (curr_file) {
		file_data *curr_data = (file_data *)curr_file->data;

		if (!strcmp(curr_data->id, id))
			break;

		curr_file = curr_file->next;
		idx++;
	}

	if (!curr_file) {
		fprintf(fout, "NOT FOUND\n");
		return;
	}

	file_data *f = (file_data *)curr_file->data;
	dll_node_t *keyword_node = f->keywords->head;

	for (int i = 0; i < f->n_keywords; i++) {
		char *keyword = (char *)keyword_node->data;
		dll_t *keyword_list = trie_search(keyword_trie, keyword);

		dll_node_t *key_file = keyword_list->head;
		for (unsigned int j = 0; j < keyword_list->size; j++) {
			file_data *data = (file_data *)key_file->data;

			if (!strcmp(data->id, id)) {
				dll_node_t *removed = dll_remove_nth_node(keyword_list, j);
				free(removed);
				break;
			}

			key_file = key_file->next;
		}

		if (!keyword_list->size)
			trie_remove(keyword_trie, keyword);

		keyword_node = keyword_node->next;
	}

	dll_node_t *removed_file_node = dll_remove_nth_node(files, idx);
	file_data *dead = (file_data *)removed_file_node->data;
	free_file_data(dead);
	free(removed_file_node);

	fprintf(fout, "OK\n");
}

//Functi addkw adauga un cuvant cheie la fisierul cu id-ul id si in trie-ul de
//cuvinte cheie
void addkw(dll_t *files, char *id, char *new_kw, trie_t *keyword_trie, FILE *fout)
{
	dll_node_t *curr_file = files->head;

	while (curr_file) {
		file_data *curr_data = (file_data *)curr_file->data;

		if (!strcmp(curr_data->id, id))
			break;

		curr_file = curr_file->next;
	}

	if (!curr_file) {
		fprintf(fout, "NOT FOUND\n");
		return;
	}

	file_data *f = (file_data *)curr_file->data;
	dll_node_t *keyword_node = f->keywords->head;

	for (int i = 0; i < f->n_keywords; i++) {
		if (!strcmp((char *)keyword_node->data, new_kw)) {
			fprintf(fout, "OK\n");
			return;
		}
		keyword_node = keyword_node->next;
	}

	char *copy = malloc(strlen(new_kw) + 1);
	strcpy(copy, new_kw);
	dll_add_nth_node(f->keywords, f->n_keywords, copy);
	f->n_keywords++;

	trie_insert(keyword_trie, copy, f);
	fprintf(fout, "OK\n");
}

//Functia delkw sterge un cuvant cheie din lista de cuvinte cheie al fisierului
//cu id-ul id si fisierul din lista de fisiere al cuvantului cheie din trie-ul
//de cuvinte cheie
void delkw(dll_t *files, char *id, char *kw, trie_t *keyword_trie, FILE *fout)
{
	dll_node_t *curr_file = files->head;

	while (curr_file) {
		file_data *curr_data = (file_data *)curr_file->data;

		if (!strcmp(curr_data->id, id))
			break;

		curr_file = curr_file->next;
	}

	if (!curr_file) {
		fprintf(fout, "NOT FOUND\n");
		return;
	}

	file_data *f = (file_data *)curr_file->data;
	dll_node_t *keyword_node = f->keywords->head;
	dll_t *kw_files = trie_search(keyword_trie, kw);

	if (!kw_files) {
		fprintf(fout, "OK\n");
		return;
	}

	for (int i = 0; i < f->n_keywords; i++) {
		if (!strcmp((char *)keyword_node->data, kw)) {
			dll_node_t *removed = dll_remove_nth_node(f->keywords, i);
			char *kw_str = (char *)removed->data;
			free(kw_str);
			free(removed);
			f->n_keywords--;

			dll_node_t *kw_file = kw_files->head;
			for (unsigned int j = 0; j < kw_files->size; j++) {
				file_data *file = (file_data *)kw_file->data;
				if (!strcmp(file->id, id)) {
					dll_node_t *del_file = dll_remove_nth_node(kw_files, j);
					free(del_file);
					break;
				}
				kw_file = kw_file->next;
			}

			if (!kw_files->size)
				trie_remove(keyword_trie, kw);

			fprintf(fout, "OK\n");
			return;
		}
		keyword_node = keyword_node->next;
	}

	fprintf(fout, "OK\n");
}

//Functia file_cmp compara id-urile a doua fisiere
int file_cmp(void *a, void *b)
{
	file_data *fa = (file_data *)a;
	file_data *fb = (file_data *)b;
	return strcmp(fa->id, fb->id);
}

//Functia find gaseste un cuvant cheie in trie-ul de cuvinte cheie si afiseaza
//toate fisierele asociate acelui cuvant cheie
void find(char *keyword, trie_t *keyword_trie, FILE *fout)
{
	if (!keyword || !keyword_trie)
		return;

	dll_t *keyword_files = (dll_t *)trie_search(keyword_trie, keyword);
	if (!keyword_files) {
		fprintf(fout, "EMPTY\n");
		return;
	}

	dll_sort(keyword_files, file_cmp);
	fprintf(fout, "%d ", keyword_files->size);

	dll_node_t *curr_node = keyword_files->head;
	for (unsigned int i = 0; i < keyword_files->size; i++) {
		file_data *curr_data = (file_data *)curr_node->data;
		fprintf(fout, "%s ", curr_data->id);
		curr_node = curr_node->next;
	}

	fprintf(fout, "\n");
}

int file_score_cmp(void *a, void *b)
{
	file_data *f1 = *(file_data **)a;
	file_data *f2 = *(file_data **)b;

	if (f1->score != f2->score)
		return f2->score - f1->score;

	return strcmp(f1->id, f2->id);
}


//Functia topk gaseste un cuvant cheie in trie-ul de cuvinte cheie, pune
//fisierele asociate cuvantului intr-un max_heap si afiseaza primele k elemente
//din max_heap
void topk(char *keyword, unsigned int k, trie_t *keyword_trie, FILE *fout)
{
	if (!keyword || !keyword_trie)
		return;

	dll_t *keyword_files = trie_search(keyword_trie, keyword);

	if (!keyword_files) {
		fprintf(fout, "EMPTY\n");
		return;
	}

	heap_t *max_heap = heap_create(file_score_cmp, sizeof(file_data *));

	dll_node_t *curr = keyword_files->head;
	for (unsigned int i = 0; i < keyword_files->size; i++) {
		file_data *f = curr->data;
		heap_insert(max_heap, &f);
		curr = curr->next;
	}

	if (k > keyword_files->size)
		k = keyword_files->size;

	fprintf(fout, "%u", k);

	while (k && !heap_empty(max_heap)) {
		file_data *f = *(file_data **)heap_top(max_heap);
		heap_pop(max_heap);
		fprintf(fout, " %s", f->id);
		k--;
	}

	fprintf(fout, "\n");
	heap_free(max_heap);
}

void print_helper(trie_t *trie, trie_node_t *node, char *buffer, int depth, FILE *fout)
{
	if (node->end_of_word) {
		buffer[depth] = '\0';
		fprintf(fout, "%s ", buffer);

		dll_t *keyword_list = (dll_t *)node->value;
		dll_sort(keyword_list, file_cmp);
		fprintf(fout, "%d", keyword_list->size);

		dll_node_t *curr_file = keyword_list->head;
		for (unsigned int i = 0; i < keyword_list->size; i++) {
			file_data *curr_data = (file_data *)curr_file->data;
			fprintf(fout, " %s", curr_data->id);
			curr_file = curr_file->next;
		}
		fprintf(fout, "\n");
	}

	for (int i = 0; i < trie->alphabet_size; i++) {
		if (node->children[i] != NULL) {
			buffer[depth] = 'a' + i;
			print_helper(trie, node->children[i], buffer, depth + 1, fout);
		}
	}
}

//Functia print afiseaza toate cuvintele cheie din trie-ul de cuvinte cheie
//si fisierele asociate fiecarui cuvant cheie
void print(trie_t *keyword_trie, FILE *fout)
{
	if (!keyword_trie || !keyword_trie->size) {
		fprintf(fout, "EMPTY\n");
		return;
	}

	char buffer[100];
	print_helper(keyword_trie, keyword_trie->root, buffer, 0, fout);
}

//Functia files_dll_free elibereaza memoria alocata unei liste dublu inlantuite
//care contine fisiere
void files_dll_free(dll_t **pp_list)
{
	if (!pp_list || !*pp_list)
		return;

	dll_node_t *curr_node = (*pp_list)->head;
	while (curr_node) {
		dll_node_t *temp = curr_node->next;

		file_data *f = (file_data *)curr_node->data;
		free_file_data(f);
		free(curr_node);

		curr_node = temp;
	}

	free(*pp_list);
	*pp_list = NULL;
}

void dll_free_wrapper(void *p)
{
	dll_t *list = p;
	dll_free(&list);
}

void prefix_helper(trie_t *trie, trie_node_t *curr, char *prfx, dll_t *prfx_files)
{
	if (!trie || !curr)
		return;

	if (*prfx == '\0') {
		if (curr->end_of_word) {
			dll_t *kw_files = (dll_t *)curr->value;
			dll_node_t *kw_file = kw_files->head;

			for (unsigned int i = 0; i < kw_files->size; i++) {
				file_data *kw_data = (file_data *)kw_file->data;
				dll_node_t *prfx_file = prfx_files->head;

				int repeat = 0;
					for (unsigned j = 0; j < prfx_files->size; j++) {
					file_data *prfx_data = (file_data *)prfx_file->data;
					if (!strcmp(kw_data->id, prfx_data->id)) {
						repeat = 1;
						break;
					}
					prfx_file = prfx_file->next;
				}

				if (!repeat)
					dll_add_nth_node(prfx_files, prfx_files->size, kw_data);

				kw_file = kw_file->next;
			}
		}

		for (int i = 0; i < trie->alphabet_size; i++)
			if (curr->children[i])
				prefix_helper(trie, curr->children[i], prfx, prfx_files);

		return;
	}

	int idx = *prfx - 'a';

	if (idx < 0 || idx >= trie->alphabet_size)
		return;

	if (!curr->children[idx])
		return;

	prefix_helper(trie, curr->children[idx], prfx + 1, prfx_files);
}

//Functia prefix cauta in trie toate cuvintelec cheie care incep cu prefixul
//prfx si afiseaza toate fisierele gasite
void prefix(trie_t *trie, char *prfx, FILE *fout)
{
	if (!trie)
		return;

	dll_t *prfx_files = dll_create();
	prefix_helper(trie, trie->root, prfx, prfx_files);

	if (!prfx_files->size) {
		fprintf(fout, "EMPTY\n");
		dll_free(&prfx_files);
		return;
	}

	fprintf(fout, "%u", prfx_files->size);
	dll_sort(prfx_files, file_cmp);

	dll_node_t *curr_file = prfx_files->head;
	for (unsigned int i = 0; i < prfx_files->size; i++) {
		file_data *curr_data = (file_data *)curr_file->data;
		fprintf(fout, " %s", curr_data->id);
		curr_file = curr_file->next;
	}

	fprintf(fout, "\n");
	dll_free(&prfx_files);
}
