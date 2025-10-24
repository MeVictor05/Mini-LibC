// SPDX-License-Identifier: BSD-3-Clause

#include <internal/mm/mem_list.h>
#include <internal/types.h>
#include <internal/essentials.h>
#include <sys/mman.h>
#include <string.h>
#include <stdlib.h>

void *malloc(size_t size)
{
	int static initialized = 0;
	if (!initialized) {
		mem_list_init();
		initialized = 1;
	}

	void *ptr = mmap(NULL, size, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
	if(ptr == MAP_FAILED) {
		return NULL;
	}
	int a = mem_list_add(ptr, size);
	if (a < 0) {
		munmap(ptr, size);
		return NULL;
	}
	return ptr;
}

void *calloc(size_t nmemb, size_t size)
{
	void *ptr = malloc(nmemb * size);
	if (ptr == NULL) {
		return NULL;
	}
	memset(ptr, 0, nmemb * size);
	return ptr;
}

void free(void *ptr)
{
	struct mem_list *item = mem_list_find(ptr);

	item->next->prev = item->prev;
	item->prev->next = item->next;
	item->next = NULL;
	item->prev = NULL;

	int aux = item->len;
	void *aux1 = item->start;
	munmap(item->start, item->len);
	return munmap(item, sizeof(struct mem_list));
}

void *realloc(void *ptr, size_t size)
{
	if (ptr == NULL) return malloc(size);
    if (size == 0) {
        free(ptr);
        return NULL;
    }
	
	void *prt_aux = malloc(size);
	if (prt_aux == NULL) return NULL;

	struct mem_list *item = mem_list_find(ptr);
	memcpy(prt_aux, ptr, item->len);
	free(ptr);
	return prt_aux;
}

void *reallocarray(void *ptr, size_t nmemb, size_t size)
{
	int aux = 2147483647;
	if (aux / size < nmemb) return NULL;
	void *prt_aux = malloc(size);
	if (prt_aux == NULL) return NULL;

	struct mem_list *item = mem_list_find(ptr);
	memcpy(prt_aux, ptr, item->len);
	free(ptr);
	return prt_aux;
}
