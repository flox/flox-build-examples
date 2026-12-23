#ifndef QUOTES_H
#define QUOTES_H

#include <stddef.h>

/* Load quotes from a JSON array of strings. Returns 0 on success. */
int quotes_load(const char *path);

/* Number of loaded quotes. */
size_t quotes_count(void);

/* The quote at index as a JSON string, or NULL if index is out of range. */
const char *quotes_get(size_t index);

/* All quotes as a JSON array. */
const char *quotes_all(void);

#endif
