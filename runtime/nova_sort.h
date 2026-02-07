/**
 * Nova Programming Language - Sorting Library
 */

#ifndef NOVA_SORT_H
#define NOVA_SORT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// Sort algorithm types
typedef enum {
  SORT_BUBBLE,
  SORT_INSERTION,
  SORT_SELECTION,
  SORT_QUICK,
  SORT_MERGE,
  SORT_RADIX
} NovaSortAlgorithm;

// Sort an array of integers
void nova_sort_int(int64_t *input, int64_t *output, size_t length,
                   NovaSortAlgorithm algo);

// Sort an array of floats
void nova_sort_float(double *input, double *output, size_t length,
                     NovaSortAlgorithm algo);

// In-place variants
void nova_sort_int_inplace(int64_t *arr, size_t length, NovaSortAlgorithm algo);
void nova_sort_float_inplace(double *arr, size_t length,
                             NovaSortAlgorithm algo);

// Check if array is sorted
bool nova_is_sorted_int(int64_t *arr, size_t length);
bool nova_is_sorted_float(double *arr, size_t length);

// Reverse an array
void nova_reverse_int(int64_t *arr, size_t length);
void nova_reverse_float(double *arr, size_t length);

// Shuffle an array (Fisher-Yates)
void nova_shuffle_int(int64_t *arr, size_t length);
void nova_shuffle_float(double *arr, size_t length);

#endif // NOVA_SORT_H
