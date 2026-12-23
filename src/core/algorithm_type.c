#include <sys/types.h>
#include "algorithm_type.h"

/**
 * @file algorithm_type.c
 * @brief Implementation của algorithm_type helper functions
 */

const char* algorithm_type_to_string(AlgorithmType algo) {
    switch (algo) {
        case FIRST_FIT:
            return "First Fit";
        case NEXT_FIT:
            return "Next Fit";
        case BEST_FIT:
            return "Best Fit";
        case WORST_FIT:
            return "Worst Fit";
        default:
            return "Unknown";
    }
}
