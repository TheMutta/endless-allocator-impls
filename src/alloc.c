#include "alloc.h"
#include <unistd.h>
#include <sys/mman.h>
#include <string.h>
#include <assert.h>

// TODO: debug
#ifdef DEBUG
#include <stdio.h>
#define PRINT_DEBUG(alloc) \
	printf("%s:%d -> alloc info\n", __FILE__, __LINE__)
#else
#define PRINT_DEBUG(alloc) (void)alloc
#endif

#define ROUND_UP(amount, rounding) \
	(amount + (rounding - (amount % rounding)))

alloc_t alloc_init(size_t initial_size) {
	size_t page_size = sysconf(_SC_PAGE_SIZE);
	size_t mem_area_size = ROUND_UP(initial_size, page_size);
	// Memory allocation of the area with mmap
	// TODO:There is a discussion to be had to first have memory set as PROT_NONE and then using mprotect() on the region to set it visible
	void *mem_area = mmap(NULL, mem_area_size, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_SHARED, 0, 0);

	// TODO: this is a failing case
	assert(mem_area != NULL);

	void *mem_area_end = (void*)((uintptr_t)mem_area + mem_area_size);

	// Filling in the allocfer structure
	alloc_t alloc = (alloc_t){
		.page_size = page_size,
		.mem_area = mem_area,
		.mem_area_end = mem_area_end,
		.mem_area_size = mem_area_size,
		.bump_pointer = mem_area,
	};

	// Printing debug info if needed
	{
		alloc_t *alloc_ptr = &alloc;
		PRINT_DEBUG(alloc_ptr);
	}

	return alloc;
}

void alloc_destroy(alloc_t *alloc) {
	// Destruction and NULLing of the memory area
	// All new accesses will be segfaults
	
	munmap(alloc->mem_area, alloc->mem_area_size);
	alloc->mem_area = NULL;
	alloc->mem_area_size = 0;
}


static void alloc_expand_mem_area(alloc_t *alloc, size_t mem_area_size) {
	// TODO: This will fail if there is not enough virtual memory
	// TODO: We could move with MREMAP_MAYMOVE and MREMAP_DONTUNMAP
	// TODO: This makes sure that the kernel may move the area around if it grows to be too big for the virtual memory, but also that it doesnt unmap the previous area so that 

	// Increasing the mem_area size
	void *mem_area = mremap(alloc->mem_area, alloc->mem_area_size, mem_area_size, 0);
	// TODO: this is a failing case
	assert(mem_area != NULL);

	void *mem_area_end = (void*)((uintptr_t)mem_area + mem_area_size);

	alloc->mem_area = mem_area;
	alloc->mem_area_size = mem_area_size;
	alloc->mem_area_end = mem_area_end;
}

void *alloc_malloc(alloc_t *alloc, size_t size) {
	void *new_bump_pointer = (void*)((uintptr_t)alloc->bump_pointer + size);
	if (new_bump_pointer >= alloc->mem_area_end) {
		size_t mem_area_size = alloc->mem_area_size + ROUND_UP(size, alloc->page_size);
		alloc_expand_mem_area(alloc, mem_area_size);
	}

	void *alloc_ptr = alloc->bump_pointer;
	alloc->bump_pointer = new_bump_pointer;
	return alloc_ptr;
}

void *alloc_calloc(alloc_t *alloc, size_t n, size_t size) {
	void *alloc_ptr = alloc_malloc(alloc, n * size);
	memset(alloc_ptr, 0, n * size);
	return alloc_ptr;
}

void *alloc_realloc(alloc_t *alloc, void *ptr, size_t size) {
	// TODO: Realloc-ing is disabled for now
	return NULL;
}

void alloc_free(alloc_t *alloc, void *ptr) {
	// Area allocators do not free
}


