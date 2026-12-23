/*
 * libquotes: loads a JSON array of strings and returns its elements.
 *
 * The parser only handles a flat array of strings, which is all that
 * quotes.json contains. Each element is kept in its JSON form, including the
 * surrounding quotes and escapes, so it can be returned as a response body.
 */

#include "quotes.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_QUOTES 64

static char *contents;
static char *quotes[MAX_QUOTES];
static size_t count;

int quotes_load(const char *path) {
  FILE *file = fopen(path, "rb");
  if (file == NULL) {
    return -1;
  }

  if (fseek(file, 0, SEEK_END) != 0) {
    fclose(file);
    return -1;
  }
  long size = ftell(file);
  rewind(file);

  contents = malloc((size_t)size + 1);
  if (contents == NULL || fread(contents, 1, (size_t)size, file) != (size_t)size) {
    fclose(file);
    return -1;
  }
  contents[size] = '\0';
  fclose(file);

  count = 0;
  for (char *p = contents; *p != '\0' && count < MAX_QUOTES; p++) {
    if (*p != '"') {
      continue;
    }
    char *start = p;
    for (p++; *p != '\0' && *p != '"'; p++) {
      if (*p == '\\' && p[1] != '\0') {
        p++;
      }
    }
    if (*p != '"') {
      return -1;
    }
    size_t len = (size_t)(p - start) + 1;
    quotes[count] = malloc(len + 1);
    if (quotes[count] == NULL) {
      return -1;
    }
    memcpy(quotes[count], start, len);
    quotes[count][len] = '\0';
    count++;
  }

  return 0;
}

size_t quotes_count(void) { return count; }

const char *quotes_get(size_t index) {
  if (index >= count) {
    return NULL;
  }
  return quotes[index];
}

const char *quotes_all(void) { return contents; }
