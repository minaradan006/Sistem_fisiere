CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g

.PHONY: build clean run

build: search_index

search_index: main.o dll.o trie.o heap.o filesystem.o
	$(CC) $(CFLAGS) main.o dll.o trie.o heap.o filesystem.o -o search_index

main.o: main.c dll.h trie.h heap.h filesystem.h
	$(CC) $(CFLAGS) -c main.c -o main.o

dll.o: dll.c dll.h
	$(CC) $(CFLAGS) -c dll.c -o dll.o

trie.o: trie.c trie.h dll.h
	$(CC) $(CFLAGS) -c trie.c -o trie.o

heap.o: heap.c heap.h
	$(CC) $(CFLAGS) -c heap.c -o heap.o

filesystem.o: filesystem.c filesystem.h dll.h trie.h heap.h
	$(CC) $(CFLAGS) -c filesystem.c -o filesystem.o

run: search_index
	./search_index

clean:
	rm -f *.o search_index
