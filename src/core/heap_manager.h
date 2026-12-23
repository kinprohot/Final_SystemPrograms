#ifndef HEAP_MANAGER_H
#define HEAP_MANAGER_H

#include <sys/types.h>
#include <stddef.h>
#include "algorithm_type.h"
#include "memory_block.h"

/**
 * @file heap_manager.h
 * @brief Cấu trúc quản lý Heap Memory
 * 
 * HeapManager quản lý toàn bộ heap memory thông qua danh sách liên kết
 * các MemoryBlock. Hỗ trợ 4 thuật toán cấp phát: First/Next/Best/Worst Fit.
 * 
 * Theo PR.md F1-F5:
 * - F1: Initialization (heap_init)
 * - F2: Algorithm Selection (heap_set_algorithm)
 * - F3: Memory Allocation (heap_allocate)
 * - F4: Memory Deallocation (heap_free)
 * - F5: Status Display (heap_show_memory_map)
 */

/**
 * @struct HeapManager
 * @brief Cấu trúc quản lý heap memory
 * 
 * Quản lý danh sách linked list các MemoryBlock và thống kê sử dụng.
 */
typedef struct HeapManager {
    MemoryBlock* head;              /**< Đầu danh sách linked list */
    size_t total_size;              /**< Tổng kích thước heap (bytes) */
    size_t used_size;               /**< Kích thước đã sử dụng (bytes) */
    size_t free_size;               /**< Kích thước còn trống (bytes) */
    AlgorithmType current_algorithm; /**< Thuật toán hiện tại */
    MemoryBlock* last_allocated;    /**< Block được cấp phát cuối cùng (cho Next Fit) */
    int allocation_count;           /**< Số lần cấp phát thành công */
    int deallocation_count;         /**< Số lần thu hồi thành công */
    int failed_allocation_count;    /**< Số lần cấp phát thất bại */
} HeapManager;

/**
 * @brief Khởi tạo heap manager với kích thước cho trước
 * @param total_size Tổng kích thước heap (bytes)
 * @return Con trỏ tới HeapManager mới, NULL nếu thất bại
 * 
 * Theo PR.md F1 & AC1:
 * - Tạo 1 block FREE với kích thước = total_size
 * - Khởi tạo tất cả thống kê về 0
 */
HeapManager* heap_init(size_t total_size);

/**
 * @brief Chọn thuật toán cấp phát
 * @param heap Con trỏ tới HeapManager
 * @param algo Loại thuật toán (FIRST_FIT, NEXT_FIT, BEST_FIT, WORST_FIT)
 * 
 * Theo PR.md F2:
 * - Validate algorithm type
 * - Cập nhật current_algorithm
 * - Reset last_allocated nếu chuyển từ Next Fit
 */
void heap_set_algorithm(HeapManager* heap, AlgorithmType algo);

/**
 * @brief Cấp phát bộ nhớ cho process
 * @param heap Con trỏ tới HeapManager
 * @param pid Process ID (chuỗi ký tự)
 * @param size Kích thước cần cấp phát (bytes)
 * @return Con trỏ tới MemoryBlock được cấp phát, NULL nếu thất bại
 * 
 * Theo PR.md F3 & AC2-AC6:
 * - Tìm block phù hợp theo thuật toán hiện tại
 * - Thực hiện Splitting nếu block lớn hơn size yêu cầu
 * - Cập nhật thống kê (allocation_count, used_size, free_size)
 * - Validate input (size > 0, pid không rỗng)
 */
MemoryBlock* heap_allocate(HeapManager* heap, const char* pid, size_t size);

/**
 * @brief Thu hồi bộ nhớ của process
 * @param heap Con trỏ tới HeapManager
 * @param pid Process ID cần giải phóng
 * @return 0 nếu thành công, -1 nếu thất bại
 * 
 * Theo PR.md F4 & AC7:
 * - Tìm block với process_id = pid
 * - Chuyển trạng thái từ ALLOCATED sang FREE
 * - Thực hiện Coalescing với các block FREE liền kề
 * - Cập nhật thống kê (deallocation_count, used_size, free_size)
 */
int heap_free(HeapManager* heap, const char* pid);

/**
 * @brief Hiển thị trạng thái bộ nhớ
 * @param heap Con trỏ tới HeapManager
 * 
 * Theo PR.md F5 & UI Requirements:
 * - In danh sách tất cả blocks theo thứ tự địa chỉ
 * - Format: [Start Address] - [Size] - [Status: Free/PID]
 * - Hiển thị thống kê: Total/Used/Free memory
 */
void heap_show_memory_map(HeapManager* heap);

/**
 * @brief Hiển thị thống kê chi tiết
 * @param heap Con trỏ tới HeapManager
 * 
 * Hiển thị:
 * - Total/Used/Free memory với %
 * - Allocation/Deallocation/Failed counts
 * - Thuật toán hiện tại
 */
void heap_show_statistics(HeapManager* heap);

/**
 * @brief Giải phóng toàn bộ heap manager
 * @param heap Con trỏ tới HeapManager
 * 
 * Giải phóng tất cả MemoryBlock và HeapManager để tránh memory leak
 */
void heap_destroy(HeapManager* heap);

/**
 * @brief Lấy kích thước của free block lớn nhất
 * @param heap Con trỏ tới HeapManager
 * @return Kích thước của free block lớn nhất, 0 nếu không có free block
 * 
 * Sử dụng cho tính toán external fragmentation
 */
size_t heap_get_largest_free_block(HeapManager* heap);

#endif /* HEAP_MANAGER_H */
