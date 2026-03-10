#pragma once

#ifndef ALLOC_H_
#define ALLOC_H_

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

//// PUBLIC MACRO DEFINITIONS

/// Debug flag, activate for verbose messaging
#undef DEBUG

/// printf-like function used for debug override
#undef DEBUG_PRINTF_OVERRIDE

/// Stdlib flag, activate for using the standard library
#define STDLIB


//// PUBLIC STRUCT DEFINITIONS



/// Structure containing the mutable alloc
/// Fields are internal
typedef struct {


} alloc_t;

//// PUBLIC FUNCTION DEFINITIONS

alloc_t alloc_init();
void alloc_destroy(alloc_t *alloc);

void *alloc_malloc(size_t size);
void *alloc_calloc(size_t n, size_t size);
void *alloc_realloc(void *ptr, size_t size);
void alloc_free();


#endif // ALLOC_H_
