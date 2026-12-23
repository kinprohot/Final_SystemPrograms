#ifndef MEMORY_BLOCK_H
#define MEMORY_BLOCK_H

#include <sys/types.h>
#include <stddef.h>

/**
 * @file memory_block.h
 * @brief Cấu trúc dữ liệu Memory Block
 * 
 * MemoryBlock đại diện cho một khối nhớ trong heap.
 * Sử dụng doubly linked list để quản lý các khối nhớ.
 * 
 * Theo yêu cầu NF3 trong PR.md: Bắt buộc sử dụng Linked List,
 * KHÔNG dùng mảng cố định để mô phỏng động.
 */

/**
 * @struct MemoryBlock
 * @brief Cấu trúc đại diện cho một khối nhớ trong heap
 * 
 * Mỗi block có thể ở trạng thái FREE hoặc ALLOCATED (BUSY).
 * Các block được liên kết với nhau thành doubly linked list.
 */
typedef struct MemoryBlock {
    size_t start_address;        /**< Địa chỉ bắt đầu (offset từ 0) */
    size_t size;                 /**< Kích thước của block (bytes) */
    int is_free;                 /**< 1 = FREE, 0 = ALLOCATED (BUSY) */
    char process_id[32];         /**< ID của process sử dụng block (nếu allocated) */
    struct MemoryBlock* next;    /**< Con trỏ tới block tiếp theo */
    struct MemoryBlock* prev;    /**< Con trỏ tới block trước đó */
} MemoryBlock;

/**
 * @brief Tạo một MemoryBlock mới
 * @param start_address Địa chỉ bắt đầu
 * @param size Kích thước block
 * @param is_free Trạng thái FREE (1) hay ALLOCATED (0)
 * @param process_id ID của process (NULL nếu FREE)
 * @return Con trỏ tới MemoryBlock mới được tạo, NULL nếu thất bại
 */
MemoryBlock* memory_block_create(size_t start_address, size_t size, 
                                  int is_free, const char* process_id);

/**
 * @brief Giải phóng một MemoryBlock
 * @param block Con trỏ tới block cần giải phóng
 */
void memory_block_destroy(MemoryBlock* block);

/**
 * @brief In thông tin của MemoryBlock
 * @param block Con trỏ tới block cần in
 */
void memory_block_print(const MemoryBlock* block);

#endif /* MEMORY_BLOCK_H */
