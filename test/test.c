#include "alloc.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
	alloc_t alloc = alloc_init(5793);

	srand(time(NULL));

	for (int i = 0; i < 12; ++i) {
		size_t size = rand() % (1024 * 1024);
		void *addr = alloc_malloc(&alloc, size);
		printf("addr[%x]: %p\n", size, addr);
		printf("next addr: %p\n", addr + size);
	}

	alloc_destroy(&alloc);

	return 0;
}
