CFLAGS = -std=c23 -Wall -Wextra -Wpedantic -g

findbart: findbart.c worlds.c worlds.h
	gcc $(CFLAGS) findbart.c worlds.c -o findbart -ljansson
