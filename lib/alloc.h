#pragma once

#ifndef ALLOC_H_
#define ALLOC_H_

#define _GNU_SOURCE 

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

//// PUBLIC MACRO DEFINITIONS

/// Debug flag, activate for verbose messaging
#undef DEBUG

//// PUBLIC STRUCT DEFINITIONS

/// Structure containing the mutable alloc
/// Fields are internal
typedef struct {
	size_t page_size;
	void *mem_area;
	void *mem_area_end;
	size_t mem_area_size;
	void *bump_pointer;
} alloc_t;

//// PUBLIC FUNCTION DEFINITIONS

// Initialises the allocator with the given size
alloc_t alloc_init(size_t initial_size);

// Permanently destroys the alloc and dangles all of its references
void alloc_destroy(alloc_t *alloc);

// Normal memory managment functions
void *alloc_malloc(alloc_t *alloc, size_t size);
void *alloc_calloc(alloc_t *alloc, size_t n, size_t size);
void *alloc_realloc(alloc_t *alloc, void *ptr, size_t size);
void alloc_free(alloc_t *alloc, void *ptr);


#endif // ALLOC_H_
