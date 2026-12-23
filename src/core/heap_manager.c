#include <sys/types.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "heap_manager.h"
#include "memory_block.h"
#include "algorithm_type.h"

/* 4 thuật toán */
#include "../algorithms/first_fit.h"
#include "../algorithms/best_fit.h"
#include "../algorithms/worst_fit.h"
#include "../algorithms/next_fit.h"

/**
 * @file heap_manager.c
 * @brief Heap Manager – F1 đến F5 + F3, F4 (làm chung)
 */

/* =========================================================
 * F1: INITIALIZATION
 * ========================================================= */
HeapManager* heap_init(size_t total_size) {
    if (total_size == 0) {
        fprintf(stderr, "Error: Total size must be greater than 0\n");
        return NULL;
    }

    HeapManager* heap = (HeapManager*)malloc(sizeof(HeapManager));
    if (!heap) {
        fprintf(stderr, "Error: Cannot allocate HeapManager\n");
        return NULL;
    }

    MemoryBlock* initial_block =
        memory_block_create(0, total_size, 1, NULL);
    if (!initial_block) {
        free(heap);
        return NULL;
    }

    heap->head = initial_block;
    heap->total_size = total_size;
    heap->used_size = 0;
    heap->free_size = total_size;
    heap->current_algorithm = FIRST_FIT;
    heap->last_allocated = NULL;

    heap->allocation_count = 0;
    heap->deallocation_count = 0;
    heap->failed_allocation_count = 0;

    return heap;
}

/* =========================================================
 * F2: ALGORITHM SELECTION
 * ========================================================= */
void heap_set_algorithm(HeapManager* heap, AlgorithmType algo) {
    if (!heap) {
        fprintf(stderr, "Error: Heap is NULL\n");
        return;
    }

    if (algo < FIRST_FIT || algo > WORST_FIT) {
        fprintf(stderr, "Error: Invalid algorithm\n");
        return;
    }

    if (heap->current_algorithm == NEXT_FIT &&
        algo != NEXT_FIT) {
        heap->last_allocated = NULL;
    }

    heap->current_algorithm = algo;
    printf("Algorithm set to: %s\n",
           algorithm_type_to_string(algo));
}

/* =========================================================
 * F3: ALLOCATION (malloc simulation)
 * ========================================================= */
MemoryBlock* heap_allocate(
    HeapManager* heap,
    const char* process_id,
    size_t size
) {
    if (!heap || !process_id || size == 0) {
        return NULL;
    }

    MemoryBlock* target = NULL;

    /* Chọn thuật toán */
    switch (heap->current_algorithm) {
        case FIRST_FIT:
            target = first_fit_find(heap, size);
            break;
        case BEST_FIT:
            target = best_fit_find(heap, size);
            break;
        case WORST_FIT:
            target = worst_fit_find(heap, size);
            break;
        case NEXT_FIT:
            target = next_fit_find(heap, size);
            break;
        default:
            return NULL;
    }

    if (!target) {
        heap->failed_allocation_count++;
        printf("Error: Not enough memory\n");
        return NULL;
    }

    /* SPLITTING – AC6 */
    if (target->size > size) {
        MemoryBlock* new_free =
            memory_block_create(
                target->start_address + size,
                target->size - size,
                1,
                NULL
            );

        new_free->next = target->next;
        new_free->prev = target;

        if (target->next)
            target->next->prev = new_free;

        target->next = new_free;
    }

    /* Cấp phát */
    target->size = size;
    target->is_free = 0;
    strcpy(target->process_id, process_id);

    heap->used_size += size;
    heap->free_size -= size;
    heap->allocation_count++;

    if (heap->current_algorithm == NEXT_FIT) {
        heap->last_allocated = target;
    }

    return target;
}

/* =========================================================
 * F4: DEALLOCATION (free + coalescing)
 * ========================================================= */
int heap_free(HeapManager* heap, const char* process_id) {
    if (!heap || !process_id) {
        return 0;
    }

    int freed_count = 0;
    MemoryBlock* current = heap->head;

    // Loop through ALL blocks and free matching ones
    while (current) {
        MemoryBlock* next = current->next; // Save next before potential merge
        
        if (!current->is_free && strcmp(current->process_id, process_id) == 0) {
            // Found a block to free
            current->is_free = 1;
            current->process_id[0] = '\0';
            
            heap->used_size -= current->size;
            heap->free_size += current->size;
            freed_count++;
            
            // Coalesce with previous
            if (current->prev && current->prev->is_free) {
                MemoryBlock* prev = current->prev;
                prev->size += current->size;
                prev->next = current->next;
                if (current->next) current->next->prev = prev;
                if (heap->last_allocated == current) heap->last_allocated = prev;
                memory_block_destroy(current);
                current = prev;
            }
            
            // Coalesce with next
            if (current->next && current->next->is_free) {
                MemoryBlock* next_block = current->next;
                current->size += next_block->size;
                current->next = next_block->next;
                if (next_block->next) next_block->next->prev = current;
                if (heap->last_allocated == next_block) heap->last_allocated = current;
                memory_block_destroy(next_block);
            }
        }
        
        current = next;
    }

    if (freed_count > 0) {
        heap->deallocation_count++;
        if (freed_count > 1) {
            printf("✓ Freed %d blocks for process '%s'\n", freed_count, process_id);
        }
        return 1;
    } else {
        printf("Error: Process not found\n");
        return 0;
    }
}

/* =========================================================
 * F5: STATUS DISPLAY
 * ========================================================= */
void heap_show_memory_map(HeapManager* heap) {
    if (!heap) return;

    printf("\n=== HEAP MEMORY MAP ===\n");
    printf("Total: %zu | Used: %zu | Free: %zu\n",
           heap->total_size,
           heap->used_size,
           heap->free_size);
    printf("Algorithm: %s\n",
           algorithm_type_to_string(heap->current_algorithm));
    printf("--------------------------------\n");

    MemoryBlock* cur = heap->head;
    int i = 1;

    while (cur) {
        printf("Block %d: ", i++);
        memory_block_print(cur);
        cur = cur->next;
    }

    printf("--------------------------------\n");
}

void heap_show_statistics(HeapManager* heap) {
    if (!heap) return;

    printf("\n=== HEAP STATISTICS ===\n");
    printf("Total: %zu\n", heap->total_size);
    printf("Used: %zu\n", heap->used_size);
    printf("Free: %zu\n", heap->free_size);
    printf("Allocations: %d\n", heap->allocation_count);
    printf("Deallocations: %d\n", heap->deallocation_count);
    printf("Failed Allocations: %d\n",
           heap->failed_allocation_count);
}

/* =========================================================
 * CLEANUP
 * ========================================================= */
void heap_destroy(HeapManager* heap) {
    if (!heap) return;

    MemoryBlock* cur = heap->head;
    while (cur) {
        MemoryBlock* next = cur->next;
        memory_block_destroy(cur);
        cur = next;
    }
    free(heap);
}

/**
 * @brief Lấy kích thước của free block lớn nhất
 */
size_t heap_get_largest_free_block(HeapManager* heap) {
    if (!heap || !heap->head) return 0;
    
    size_t largest = 0;
    MemoryBlock* current = heap->head;
    
    while (current) {
        if (current->is_free && current->size > largest) {
            largest = current->size;
        }
        current = current->next;
    }
    
    return largest;
}
