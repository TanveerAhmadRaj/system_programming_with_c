#ifndef MY_MALLOC_H
#define MY_MALLOC_H

#include <stddef.h>

void *my_malloc(size_t size);
size_t my_malloc_size(void *ptr);
void my_free(void *ptr);
#endif