#include "worlds.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// This is a helper function for a future text loader function.It's purpose is
// to copy text(strings) from one place in memory to another.
char *memory_text(const char *text_source) {
  size_t length = strlen(text_source) + 1;
  char *tmp = malloc(length);
  if (tmp == NULL) {
    fprintf(stderr, "Somehow, malloc failed\n");
    return NULL;
  }
  memcpy(tmp, text_source, length);
  return tmp;
}
