#ifndef MYMALLOC_H
#define MYMALLOC_H

#include <stddef.h>

// Allocates a block of memory of at least 'size' bytes
void* my_malloc(size_t size); 

// my_free: Frees a previously allocated block of memory
// param: ptr is the memory pointer and it can be of any data type hence given type void*
void my_free(void* ptr);

#endif