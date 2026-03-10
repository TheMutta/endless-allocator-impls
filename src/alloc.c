#include "alloc.h"

#include <sys/mman.h>
#include <assert.h>


#ifdef DEBUG
#ifdef STDLIB && !DEBUG_PRINTF_OVERRIDE
#include <stdio.h>
#define PRINT_DEBUG(alloc) \
	printf("%s:%d -> alloc info\n", __FILE__, __LINE__)
#else
#define PRINT_DEBUG(alloc) \
	DEBUG_PRINTF_OVERRIDE("%s:%d -> alloc info\n", __FILE__, __LINE__)
#endif
#else
#define PRINT_DEBUG(alloc) (void)alloc
#endif

alloc_t alloc_init() {
	// Filling in the allocfer structure
	alloc_t alloc = (alloc_t){
	};

	// Printing debug info if needed
	{
		alloc_t *alloc_ptr = &alloc;
		PRINT_DEBUG(alloc_ptr);
	}

	return alloc;
}


