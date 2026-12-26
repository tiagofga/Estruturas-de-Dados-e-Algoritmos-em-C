# Sorting Methods for Arrays

[Português](../MetodosOrdenacao.md) | **English**

## Overview

This module implements classic sorting algorithms for arrays in C. The goal is educational: compare implementation strategies, time complexity, and algorithmic behavior.

---

## Implemented methods

| Method | Best | Average | Worst | Stable |
|--------|------|---------|-------|--------|
| Bubble Sort | O(n) | O(n²) | O(n²) | Yes |
| Insertion Sort | O(n) | O(n²) | O(n²) | Yes |
| Selection Sort | O(n²) | O(n²) | O(n²) | No |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) | Yes |
| Quick Sort | O(n) | O(n log n) | O(n²) | No |
| Heap Sort | O(n log n) | O(n log n) | O(n log n) | No |

---

## Quick Sort implementation

The pivot is the median of the first, middle and last values. Three-way partitioning separates values less than, equal to and greater than the pivot; equal values are excluded from further sorting. Recursion processes only the smaller side, with the larger side handled iteratively. Stack space is O(log n) even in the worst case. All-equal input takes Θ(n) time; the worst-case time remains O(n²).

## Notes

Simple quadratic algorithms are useful for understanding basic sorting mechanics. Divide-and-conquer and heap-based methods are more suitable for larger inputs.

---

Back to the [documentation index](./README.md).
