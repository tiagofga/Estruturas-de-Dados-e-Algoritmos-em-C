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

## Merge Sort implementation and error handling

Merge Sort allocates one auxiliary array of n integers before modifying the input, then reuses it for all recursive merges. It remains stable (ties are taken from the left half first), with O(n log n) time for successful sorting and O(n) auxiliary space. Empty and singleton inputs need no allocation.

Use the checked API:

```c
OrdenacaoStatus ordenacao_ordenar_seguro(
    int *vetor, size_t n, OrdenacaoMetodo metodo);
```

| Status | Meaning |
|--------|---------|
| `ORDENACAO_SUCESSO` | Sorted successfully or empty/trivial input |
| `ORDENACAO_ERRO_ARGUMENTO` | Invalid method, NULL for n > 0, or unrepresentable byte size |
| `ORDENACAO_ERRO_MEMORIA` | Failed to allocate Merge Sort's auxiliary buffer |

On error the input remains unchanged. NULL is accepted for n = 0 with a valid method; the caller is responsible for providing at least n accessible integers. The original void `ordenacao_ordenar` function is preserved for compatibility, but discards the status. The checked API works with all six algorithms.

The tests inject malloc failure deterministically using GNU ld wrapping, confirm that the original array is intact and retry the sort successfully.

## Quick Sort implementation

The pivot is the median of the first, middle and last values. Three-way partitioning separates values less than, equal to and greater than the pivot; equal values are excluded from further sorting. Recursion processes only the smaller side, with the larger side handled iteratively. Stack space is O(log n) even in the worst case. All-equal input takes Θ(n) time; the worst-case time remains O(n²).

## Notes

Simple quadratic algorithms are useful for understanding basic sorting mechanics. Divide-and-conquer and heap-based methods are more suitable for larger inputs.

---

Back to the [documentation index](./README.md).
