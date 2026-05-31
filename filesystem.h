#ifndef FILESYSTEM_H
#define FILESYSTEM_H

#include <stdlib.h>
#include <stdio.h>
#include "dll.h"
#include "trie.h"

typedef struct file_data file_data;
struct file_data {
	char *id;
	int score;
	dll_t *keywords;
	int n_keywords;
};

void add(dll_t *files, char *id, int score, dll_t *keywords, trie_t *keyword_trie, FILE *fout);
void del(dll_t *files, char *id, trie_t *keyword_trie, FILE *fout);
void addkw(dll_t *files, char *id, char *new_kw, trie_t *keyword_trie, FILE *fout);
void delkw(dll_t *files, char *id, char *kw, trie_t *keyword_trie,FILE *fout);
void find(char *keyword, trie_t *keyword_trie,FILE *fout);
void topk(char *keyword, unsigned int k, trie_t *keyword_trie, FILE *fout);
void print(trie_t *keyword_trie, FILE *fout);
void files_dll_free(dll_t** pp_list);
void dll_free_wrapper(void *p);
void prefix(trie_t *trie, char *prefix, FILE *fout);

#endif
