#include "mymalloc.h"
#include <stdio.h>
#include <sys/mman.h>

#define HEAP_SIZE (5 * 1024) // 5KB pool

typedef struct block{
  size_t size;
  int free;
  struct block *next_b;
} block;

static void *heap_start = NULL;
static block *head_block = NULL;

void split_block(block *b, size_t new_size) {

    /* split block 'b' into two parts:
    1. A smaller, allocated block of 'new_size' for the user.
    2. A new, smaller free block with the remaining space.
    Calculate the address for the new free block's header.
     */
    block *new_free_block = (block *)((char *)b + sizeof(block) + new_size);

    // Set the properties for the new free block.
    new_free_block->size = b->size - new_size - sizeof(block);
    new_free_block->free = 1;
    // Link it to what 'b' was originally pointing to.
    new_free_block->next_b = b->next_b;

    // Update the original block 'b' to be the allocated size.
    b->size = new_size;
    b->free = 0;
    // Point 'b' to the new free block.
    b->next_b = new_free_block; 
}

void check_heap_size(){
    size_t total_free = 0;
    block *temp = head_block;
    printf("[INFO] --- HEAP STATUS ---\n");
    while (temp != NULL) {
        if (temp->free) {
            printf("  - Free block at %p, size: %zu\n", (void*)(temp+1), temp->size);
            total_free += temp->size;
        }
        temp = temp->next_b;
    }
    printf("  - Total free space: %zu bytes\n", total_free);
}

void* my_malloc(size_t size){
    
    // initialize memory pool
    
    if (head_block == NULL){
        
        heap_start = mmap(NULL, HEAP_SIZE, PROT_READ | PROT_WRITE , MAP_PRIVATE | MAP_ANON, -1, 0);
        if (heap_start == MAP_FAILED) {
            perror("[ERROR] Initialization of mmap failed");
            return NULL;
        }
    
    
        head_block = (block *)heap_start;
        head_block->size = HEAP_SIZE - sizeof(block);
        head_block->free = 1;
        head_block->next_b = NULL;
        
        printf("[INFO] Memory pool initialized and mapped at %p\n",heap_start);
    }
    
    block *current_block = head_block;
    // travserse the block list

    if (size == 0) {
        printf("[WARN] Requested 0 bytes. Returning NULL.\n");
        return NULL;
    }
    printf("[INFO] Attempting to allocate %zu bytes...\n", size);
    
    while (current_block != NULL){
        if (current_block->free && current_block->size >= size){
            
            // split the block if it larger than need
            
            if (current_block->size > size + sizeof(block)) {
                split_block(current_block, size);
            } else {
                current_block->free = 0;
            }
            void* result = (void *)(current_block+1);
            printf("[INFO] Allocated %zu bytes at %p\n", size, result);
            return result;
        }
        current_block = current_block->next_b;
    }
    printf("[ERROR] Allocation failed: Not enough memory available for %zu bytes.\n", size);
    return NULL;

}

void my_free(void* ptr){
    if (ptr == NULL){
        printf("[WARN] Attempted to free a NULL pointer. No action taken.\n");
        return;
        
    }
    
    block *block_to_free = (block *)ptr - 1;
    block_to_free->free = 1;
    
    block *next = block_to_free->next_b;

    printf("[INFO] Freeing memory at: %p, of block size: %zu\n", 
           ptr, block_to_free->size);
    
    // coalescing forward
    if (next != NULL && next->free){
        
        block_to_free->size += sizeof(block)+ next->size;
        block_to_free->next_b = next->next_b;
        printf("[INFO] Coalesced with a subsequent free block. New combined size: %zu bytes.\n",
               block_to_free->size);
    }

    // coalescing backward 
    block *current_block = head_block;
    while (current_block != NULL && current_block->next_b != block_to_free) {
        current_block = current_block->next_b;
    }

    if (current_block != NULL && current_block->free) {
        current_block->size += sizeof(block) + block_to_free->size;
        current_block->next_b = block_to_free->next_b;
        printf("[INFO] Coalesced with a preceding free block. New combined size: %zu bytes.\n",
               current_block->size);
    }
    check_heap_size();
}

