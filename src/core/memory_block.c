#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory_block.h"

/**
 * @file memory_block.c
 * @brief Implementation của MemoryBlock operations
 */

MemoryBlock* memory_block_create(size_t start_address, size_t size, 
                                  int is_free, const char* process_id) {
    /* Input validation */
    if (size == 0) {
        fprintf(stderr, "Error: Cannot create block with size 0\n");
        return NULL;
    }
    
    /* Allocate memory for new block */
    MemoryBlock* block = (MemoryBlock*)malloc(sizeof(MemoryBlock));
    if (block == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for MemoryBlock\n");
        return NULL;
    }
    
    /* Initialize block fields */
    block->start_address = start_address;
    block->size = size;
    block->is_free = is_free;
    block->next = NULL;
    block->prev = NULL;
    
    /* Set process_id */
    if (is_free || process_id == NULL) {
        block->process_id[0] = '\0';  /* Empty string for FREE blocks */
    } else {
        /* Copy process_id with bounds checking */
        strncpy(block->process_id, process_id, sizeof(block->process_id) - 1);
        block->process_id[sizeof(block->process_id) - 1] = '\0';  /* Ensure null termination */
    }
    
    return block;
}

void memory_block_destroy(MemoryBlock* block) {
    if (block != NULL) {
        free(block);
    }
}

void memory_block_print(const MemoryBlock* block) {
    if (block == NULL) {
        printf("[NULL BLOCK]\n");
        return;
    }
    
    printf("[Addr: %zu | Size: %zu | ", block->start_address, block->size);
    
    if (block->is_free) {
        printf("FREE");
    } else {
        printf("PID: %s", block->process_id);
    }
    
    printf("]\n");
}