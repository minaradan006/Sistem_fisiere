#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "dll.h"
#include "trie.h"
#include "filesystem.h"

#define ALPHABET_SIZE 26
#define ALPHABET "abcdefghijklmnopqrstuvwxyz"
#define max_keyword_size 100

int main(void)
{
	FILE *fin = fopen("indexare.in", "r");
	FILE *fout = fopen("indexare.out", "w");

	if (!fin || !fout) {
		return 1;
	}

	trie_t *keyword_trie = trie_create(sizeof(file_data *), ALPHABET_SIZE,
									   ALPHABET, dll_free_wrapper);
	dll_t *files = dll_create();

	int num_commands;
	fscanf(fin, "%d", &num_commands);

	while (num_commands) {
		char command[7];
		fscanf(fin, " %s", command);

		if (!strcmp(command, "ADD")) {
			char id[100];
			int score, n_keywords_input;
			fscanf(fin, "%s %d %d", id, &score, &n_keywords_input);

			dll_t *keywords = dll_create();
			for (int i = 0; i < n_keywords_input; i++) {
				char kw[100];
				fscanf(fin, "%s", kw);

				int repeat = 0;
				dll_node_t *node = keywords->head;
				while (node) {
					char *existing = (char *)node->data;
					if (!strcmp(existing, kw)) {
						repeat = 1;
						break;
					}
					node = node->next;
				}

				if (!repeat) {
					char *copy = malloc(strlen(kw) + 1);
					strcpy(copy, kw);
					dll_add_nth_node(keywords, keywords->size, copy);
				}
			}
			add(files, id, score, keywords, keyword_trie, fout);
		}

		if (!strcmp(command, "DEL")) {
			char id[100];
			fscanf(fin, " %s", id);
			del(files, id, keyword_trie, fout);
		}

		if (!strcmp(command, "ADDKW")) {
			char id[100];
			char new_kw[100];
			fscanf(fin, "%s %s", id, new_kw);
			addkw(files, id, new_kw, keyword_trie, fout);
		}

		if (!strcmp(command, "DELKW")) {
			char id[100];
			char kw[100];
			fscanf(fin, "%s %s", id, kw);
			delkw(files, id, kw, keyword_trie, fout);
		}

		if (!strcmp(command, "FIND")) {
			char kw_find[100];
			fscanf(fin, " %s", kw_find);
			find(kw_find, keyword_trie, fout);
		}

		if (!strcmp(command, "TOPK")) {
			char kw_topk[100];
			unsigned int k;
			fscanf(fin, " %s %u", kw_topk, &k);
			topk(kw_topk, k, keyword_trie, fout);
		}

		if (!strcmp(command, "PRINT"))
			print(keyword_trie, fout);

		if (!strcmp(command, "PREFIX")) {
			char prfx[100];
			fscanf(fin, " %s", prfx);
			prefix(keyword_trie, prfx, fout);
		}

		num_commands--;
	}
	files_dll_free(&files);
	trie_free(&keyword_trie);
	fclose(fin);
	fclose(fout);
	return 0;
}
