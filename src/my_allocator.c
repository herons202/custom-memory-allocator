#include "my_allocator.h"
#include <unistd.h>
#include <string.h>
#include <stdio.h>

static block_header_t *head = NULL;
static block_header_t *tail = NULL;

static size_t align8(size_t size) {
    return (size + 7) & ~((size_t)7);
}

static block_header_t *find_free_block(block_header_t **last, size_t size) {
    block_header_t *current = head;
    while (current && !(current->is_free && current->size >= size)) {
        *last = current;
        current = current->next;
    }
    return current;
}

static block_header_t *request_space(block_header_t *last, size_t size) {
    block_header_t *block = (block_header_t *)sbrk(0);
    void *request = sbrk(size + HEADER_SIZE);
    
    if (request == (void *)-1) return NULL;

    if (last) last->next = block;

    block->size = size;
    block->is_free = 0;
    block->next = NULL;
    return block;
}

void *my_malloc(size_t size) {
    if (size == 0) return NULL;

    size_t aligned_size = align8(size);
    block_header_t *block;

    if (!head) {
        block = request_space(NULL, aligned_size);
        if (!block) return NULL;
        head = block;
    } else {
        block_header_t *last = head;
        block = find_free_block(&last, aligned_size);
        if (!block) {
            block = request_space(last, aligned_size);
            if (!block) return NULL;
        } else {
            block->is_free = 0;
        }
    }

    if (!tail || block > tail) tail = block;

    return (void *)(block + 1);
}

static void coalesce(void) {
    block_header_t *current = head;
    while (current && current->next) {
        if (current->is_free && current->next->is_free) {
            current->size += HEADER_SIZE + current->next->size;
            current->next = current->next->next;
        } else {
            current = current->next;
        }
    }
}

void my_free(void *ptr) {
    if (!ptr) return;
    block_header_t *block = (block_header_t *)ptr - 1;
    block->is_free = 1;
    coalesce();
}

void *my_calloc(size_t num, size_t size) {
    size_t total = num * size;
    void *ptr = my_malloc(total);
    if (ptr) memset(ptr, 0, total);
    return ptr;
}

void *my_realloc(void *ptr, size_t size) {
    if (!ptr) return my_malloc(size);
    block_header_t *block = (block_header_t *)ptr - 1;
    if (block->size >= size) return ptr;

    void *new_ptr = my_malloc(size);
    if (new_ptr) {
        memcpy(new_ptr, ptr, block->size);
        my_free(ptr);
    }
    return new_ptr;
}

void print_heap_status(void) {
    block_header_t *curr = head;
    printf("\n--- HEAP MEMORY STATE ---\n");
    int i = 0;
    while (curr) {
        printf("Block %d [%p] | Size: %zu bytes | Free: %s | Next: %p\n",
               i++, (void*)curr, curr->size, curr->is_free ? "YES" : "NO ", (void*)curr->next);
        curr = curr->next;
    }
    printf("-------------------------\n\n");
}
