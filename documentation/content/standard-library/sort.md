---
title: Sort
description: Sorting arrays using various algorithms.
---

# Sorting

The `sort` function allows you to sort arrays efficiently using different algorithms.

## Syntax

```nova
sort(input_array, output_array, ALGORITHM);
```

- **input_array**: The source array to be sorted.
- **output_array**: The destination array where the sorted result will be stored.
- **ALGORITHM**: A constant specifying the sorting algorithm to use.

## Algorithms

| Constant        | Algorithm      | Complexity | Usage                                   |
| :-------------- | :------------- | :--------- | :-------------------------------------- |
| `SORT_QUICK`    | **Quick Sort** | O(n log n) | General-purpose, fastest for large data.|
| `SORT_MERGE`    | **Merge Sort** | O(n log n) | Stable sort.                            |
| `SORT_BUBBLE`   | **Bubble Sort**| O(n^2)     | Educational.                            |
| `SORT_INSERTION`| **Insertion**  | O(n^2)     | Small/nearly sorted data.               |
| `SORT_SELECTION`| **Selection**  | O(n^2)     | Simple.                                 |
| `SORT_RADIX`    | **Radix Sort** | O(nk)      | Extremely fast for integers.            |

## Example

```nova
var int[6] unsorted = [5, 2, 9, 1, 5, 6];
var int[6] sorted = [0, 0, 0, 0, 0, 0];

sort(unsorted, sorted, SORT_QUICK);
println(sorted);
// Output: [1, 2, 5, 5, 6, 9]
```
