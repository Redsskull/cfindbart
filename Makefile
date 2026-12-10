CFLAGS = -std=c17 -Wall -Wextra -Wpedantic

findbart: findbart.c worlds.h
	gcc $(CFLAGS) findbart.c -o findbart -ljansson
