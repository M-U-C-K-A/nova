/**
 * Nova Programming Language - Sorting Library Implementation
 */

#include "nova_sort.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>

// ============================================================================
// Helper functions
// ============================================================================

static void swap_int(int64_t *a, int64_t *b) {
  int64_t temp = *a;
  *a = *b;
  *b = temp;
}

static void swap_float(double *a, double *b) {
  double temp = *a;
  *a = *b;
  *b = temp;
}

// ============================================================================
// Bubble Sort
// ============================================================================

static void bubble_sort_int(int64_t *arr, size_t length) {
  for (size_t i = 0; i < length - 1; i++) {
    bool swapped = false;
    for (size_t j = 0; j < length - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        swap_int(&arr[j], &arr[j + 1]);
        swapped = true;
      }
    }
    if (!swapped)
      break;
  }
}

static void bubble_sort_float(double *arr, size_t length) {
  for (size_t i = 0; i < length - 1; i++) {
    bool swapped = false;
    for (size_t j = 0; j < length - i - 1; j++) {
      if (arr[j] > arr[j + 1]) {
        swap_float(&arr[j], &arr[j + 1]);
        swapped = true;
      }
    }
    if (!swapped)
      break;
  }
}

// ============================================================================
// Insertion Sort
// ============================================================================

static void insertion_sort_int(int64_t *arr, size_t length) {
  for (size_t i = 1; i < length; i++) {
    int64_t key = arr[i];
    size_t j = i;
    while (j > 0 && arr[j - 1] > key) {
      arr[j] = arr[j - 1];
      j--;
    }
    arr[j] = key;
  }
}

static void insertion_sort_float(double *arr, size_t length) {
  for (size_t i = 1; i < length; i++) {
    double key = arr[i];
    size_t j = i;
    while (j > 0 && arr[j - 1] > key) {
      arr[j] = arr[j - 1];
      j--;
    }
    arr[j] = key;
  }
}

// ============================================================================
// Selection Sort
// ============================================================================

static void selection_sort_int(int64_t *arr, size_t length) {
  for (size_t i = 0; i < length - 1; i++) {
    size_t min_idx = i;
    for (size_t j = i + 1; j < length; j++) {
      if (arr[j] < arr[min_idx]) {
        min_idx = j;
      }
    }
    if (min_idx != i) {
      swap_int(&arr[i], &arr[min_idx]);
    }
  }
}

static void selection_sort_float(double *arr, size_t length) {
  for (size_t i = 0; i < length - 1; i++) {
    size_t min_idx = i;
    for (size_t j = i + 1; j < length; j++) {
      if (arr[j] < arr[min_idx]) {
        min_idx = j;
      }
    }
    if (min_idx != i) {
      swap_float(&arr[i], &arr[min_idx]);
    }
  }
}

// ============================================================================
// Quick Sort
// ============================================================================

static size_t partition_int(int64_t *arr, size_t low, size_t high) {
  int64_t pivot = arr[high];
  size_t i = low;
  for (size_t j = low; j < high; j++) {
    if (arr[j] <= pivot) {
      swap_int(&arr[i], &arr[j]);
      i++;
    }
  }
  swap_int(&arr[i], &arr[high]);
  return i;
}

static void quick_sort_int_impl(int64_t *arr, size_t low, size_t high) {
  if (low < high) {
    size_t pi = partition_int(arr, low, high);
    if (pi > 0)
      quick_sort_int_impl(arr, low, pi - 1);
    quick_sort_int_impl(arr, pi + 1, high);
  }
}

static void quick_sort_int(int64_t *arr, size_t length) {
  if (length > 1) {
    quick_sort_int_impl(arr, 0, length - 1);
  }
}

static size_t partition_float(double *arr, size_t low, size_t high) {
  double pivot = arr[high];
  size_t i = low;
  for (size_t j = low; j < high; j++) {
    if (arr[j] <= pivot) {
      swap_float(&arr[i], &arr[j]);
      i++;
    }
  }
  swap_float(&arr[i], &arr[high]);
  return i;
}

static void quick_sort_float_impl(double *arr, size_t low, size_t high) {
  if (low < high) {
    size_t pi = partition_float(arr, low, high);
    if (pi > 0)
      quick_sort_float_impl(arr, low, pi - 1);
    quick_sort_float_impl(arr, pi + 1, high);
  }
}

static void quick_sort_float(double *arr, size_t length) {
  if (length > 1) {
    quick_sort_float_impl(arr, 0, length - 1);
  }
}

// ============================================================================
// Merge Sort
// ============================================================================

static void merge_int(int64_t *arr, size_t left, size_t mid, size_t right) {
  size_t n1 = mid - left + 1;
  size_t n2 = right - mid;

  int64_t *L = malloc(n1 * sizeof(int64_t));
  int64_t *R = malloc(n2 * sizeof(int64_t));

  for (size_t i = 0; i < n1; i++)
    L[i] = arr[left + i];
  for (size_t j = 0; j < n2; j++)
    R[j] = arr[mid + 1 + j];

  size_t i = 0, j = 0, k = left;
  while (i < n1 && j < n2) {
    if (L[i] <= R[j]) {
      arr[k++] = L[i++];
    } else {
      arr[k++] = R[j++];
    }
  }
  while (i < n1)
    arr[k++] = L[i++];
  while (j < n2)
    arr[k++] = R[j++];

  free(L);
  free(R);
}

static void merge_sort_int_impl(int64_t *arr, size_t left, size_t right) {
  if (left < right) {
    size_t mid = left + (right - left) / 2;
    merge_sort_int_impl(arr, left, mid);
    merge_sort_int_impl(arr, mid + 1, right);
    merge_int(arr, left, mid, right);
  }
}

static void merge_sort_int(int64_t *arr, size_t length) {
  if (length > 1) {
    merge_sort_int_impl(arr, 0, length - 1);
  }
}

static void merge_float(double *arr, size_t left, size_t mid, size_t right) {
  size_t n1 = mid - left + 1;
  size_t n2 = right - mid;

  double *L = malloc(n1 * sizeof(double));
  double *R = malloc(n2 * sizeof(double));

  for (size_t i = 0; i < n1; i++)
    L[i] = arr[left + i];
  for (size_t j = 0; j < n2; j++)
    R[j] = arr[mid + 1 + j];

  size_t i = 0, j = 0, k = left;
  while (i < n1 && j < n2) {
    if (L[i] <= R[j]) {
      arr[k++] = L[i++];
    } else {
      arr[k++] = R[j++];
    }
  }
  while (i < n1)
    arr[k++] = L[i++];
  while (j < n2)
    arr[k++] = R[j++];

  free(L);
  free(R);
}

static void merge_sort_float_impl(double *arr, size_t left, size_t right) {
  if (left < right) {
    size_t mid = left + (right - left) / 2;
    merge_sort_float_impl(arr, left, mid);
    merge_sort_float_impl(arr, mid + 1, right);
    merge_float(arr, left, mid, right);
  }
}

static void merge_sort_float(double *arr, size_t length) {
  if (length > 1) {
    merge_sort_float_impl(arr, 0, length - 1);
  }
}

// ============================================================================
// Radix Sort (for integers only, uses counting sort)
// ============================================================================

static void counting_sort_int(int64_t *arr, size_t length, int64_t exp) {
  int64_t *output = malloc(length * sizeof(int64_t));
  int count[10] = {0};

  for (size_t i = 0; i < length; i++) {
    int64_t val = arr[i];
    if (val < 0)
      val = -val; // Handle negatives temporarily
    count[(val / exp) % 10]++;
  }

  for (int i = 1; i < 10; i++) {
    count[i] += count[i - 1];
  }

  for (int i = (int)length - 1; i >= 0; i--) {
    int64_t val = arr[i];
    if (val < 0)
      val = -val;
    output[count[(val / exp) % 10] - 1] = arr[i];
    count[(val / exp) % 10]--;
  }

  for (size_t i = 0; i < length; i++) {
    arr[i] = output[i];
  }

  free(output);
}

static void radix_sort_int(int64_t *arr, size_t length) {
  if (length <= 1)
    return;

  // Find max to determine number of digits
  int64_t max_val = arr[0];
  for (size_t i = 1; i < length; i++) {
    int64_t val = arr[i] < 0 ? -arr[i] : arr[i];
    if (val > max_val)
      max_val = val;
  }

  // Do counting sort for every digit
  for (int64_t exp = 1; max_val / exp > 0; exp *= 10) {
    counting_sort_int(arr, length, exp);
  }

  // Handle negative numbers - partition and reverse
  size_t neg_count = 0;
  for (size_t i = 0; i < length; i++) {
    if (arr[i] < 0)
      neg_count++;
  }

  if (neg_count > 0 && neg_count < length) {
    // Separate negatives and positives
    int64_t *temp = malloc(length * sizeof(int64_t));
    size_t neg_idx = 0, pos_idx = neg_count;
    for (size_t i = 0; i < length; i++) {
      if (arr[i] < 0) {
        temp[neg_idx++] = arr[i];
      } else {
        temp[pos_idx++] = arr[i];
      }
    }
    // Reverse negatives
    for (size_t i = 0; i < neg_count / 2; i++) {
      swap_int(&temp[i], &temp[neg_count - 1 - i]);
    }
    memcpy(arr, temp, length * sizeof(int64_t));
    free(temp);
  }
}

// ============================================================================
// Public API
// ============================================================================

void nova_sort_int(int64_t *input, int64_t *output, size_t length,
                   NovaSortAlgorithm algo) {
  memcpy(output, input, length * sizeof(int64_t));
  nova_sort_int_inplace(output, length, algo);
}

void nova_sort_float(double *input, double *output, size_t length,
                     NovaSortAlgorithm algo) {
  memcpy(output, input, length * sizeof(double));
  nova_sort_float_inplace(output, length, algo);
}

void nova_sort_int_inplace(int64_t *arr, size_t length,
                           NovaSortAlgorithm algo) {
  if (length <= 1)
    return;

  switch (algo) {
  case SORT_BUBBLE:
    bubble_sort_int(arr, length);
    break;
  case SORT_INSERTION:
    insertion_sort_int(arr, length);
    break;
  case SORT_SELECTION:
    selection_sort_int(arr, length);
    break;
  case SORT_QUICK:
    quick_sort_int(arr, length);
    break;
  case SORT_MERGE:
    merge_sort_int(arr, length);
    break;
  case SORT_RADIX:
    radix_sort_int(arr, length);
    break;
  default:
    quick_sort_int(arr, length);
    break;
  }
}

void nova_sort_float_inplace(double *arr, size_t length,
                             NovaSortAlgorithm algo) {
  if (length <= 1)
    return;

  switch (algo) {
  case SORT_BUBBLE:
    bubble_sort_float(arr, length);
    break;
  case SORT_INSERTION:
    insertion_sort_float(arr, length);
    break;
  case SORT_SELECTION:
    selection_sort_float(arr, length);
    break;
  case SORT_QUICK:
    quick_sort_float(arr, length);
    break;
  case SORT_MERGE:
    merge_sort_float(arr, length);
    break;
  case SORT_RADIX:
    quick_sort_float(arr, length);
    break; // Fallback to quick for floats
  default:
    quick_sort_float(arr, length);
    break;
  }
}

bool nova_is_sorted_int(int64_t *arr, size_t length) {
  for (size_t i = 1; i < length; i++) {
    if (arr[i] < arr[i - 1])
      return false;
  }
  return true;
}

bool nova_is_sorted_float(double *arr, size_t length) {
  for (size_t i = 1; i < length; i++) {
    if (arr[i] < arr[i - 1])
      return false;
  }
  return true;
}

void nova_reverse_int(int64_t *arr, size_t length) {
  for (size_t i = 0; i < length / 2; i++) {
    swap_int(&arr[i], &arr[length - 1 - i]);
  }
}

void nova_reverse_float(double *arr, size_t length) {
  for (size_t i = 0; i < length / 2; i++) {
    swap_float(&arr[i], &arr[length - 1 - i]);
  }
}

void nova_shuffle_int(int64_t *arr, size_t length) {
  static bool seeded = false;
  if (!seeded) {
    srand((unsigned int)time(NULL));
    seeded = true;
  }

  for (size_t i = length - 1; i > 0; i--) {
    size_t j = rand() % (i + 1);
    swap_int(&arr[i], &arr[j]);
  }
}

void nova_shuffle_float(double *arr, size_t length) {
  static bool seeded = false;
  if (!seeded) {
    srand((unsigned int)time(NULL));
    seeded = true;
  }

  for (size_t i = length - 1; i > 0; i--) {
    size_t j = rand() % (i + 1);
    swap_float(&arr[i], &arr[j]);
  }
}
