#ifndef ALGORITHM_TYPE_H
#define ALGORITHM_TYPE_H

/**
 * @file algorithm_type.h
 * @brief Định nghĩa các loại thuật toán cấp phát bộ nhớ
 * 
 * File này chứa enum cho 4 thuật toán cấp phát bộ nhớ cơ bản:
 * - First Fit: Tìm khối FREE đầu tiên đủ lớn
 * - Next Fit: Tìm khối FREE tiếp theo từ vị trí cấp phát cuối cùng
 * - Best Fit: Tìm khối FREE nhỏ nhất nhưng vừa đủ
 * - Worst Fit: Tìm khối FREE lớn nhất
 */

/**
 * @enum AlgorithmType
 * @brief Các loại thuật toán cấp phát bộ nhớ
 */
typedef enum {
    FIRST_FIT,   /**< First Fit: Tìm khối đầu tiên đủ lớn */
    NEXT_FIT,    /**< Next Fit: Tìm khối tiếp theo từ vị trí cuối */
    BEST_FIT,    /**< Best Fit: Tìm khối nhỏ nhất vừa đủ */
    WORST_FIT    /**< Worst Fit: Tìm khối lớn nhất */
} AlgorithmType;

/**
 * @brief Chuyển đổi AlgorithmType thành chuỗi mô tả
 * @param algo Loại thuật toán
 * @return Chuỗi mô tả thuật toán
 */
const char* algorithm_type_to_string(AlgorithmType algo);

#endif /* ALGORITHM_TYPE_H */
