# Heap — Max Heap and Priority Queue

[Português](../Heap.md) | **English**

## Learning objectives

- Map array indices to a complete binary tree.
- Trace sift-up and sift-down and validate the heap property.
- Distinguish heap order from sorted order and search-tree order.

## Overview

Implementation of a **max heap** in C using a dynamic array. The largest element is always stored at the root, allowing O(1) access to the maximum value and O(log n) insertion/removal.

A heap is a complete binary tree represented implicitly in an array:

- parent of `i`: `(i - 1) / 2`
- left child of `i`: `2 * i + 1`
- right child of `i`: `2 * i + 2`

---

Array [90, 70, 40, 10, 30] corresponds to the following tree; the labels show index and value. The parent formula applies only for i > 0.

```mermaid
flowchart TD
    accTitle: Max heap represented by array indices
    A["0: 90"] --> B["1: 70"]
    A --> C["2: 40"]
    B --> D["3: 10"]
    B --> E["4: 30"]
```

## Data structure

```c
/* include/heap.h */
typedef struct {
    int    *dados;
    size_t  tamanho;
    size_t  capacidade;
} Heap;
```

| Field | Type | Description |
|-------|------|-------------|
| `dados` | `int *` | Dynamically allocated array |
| `tamanho` | `size_t` | Number of stored elements |
| `capacidade` | `size_t` | Allocated capacity |

---

## Ownership and encapsulation

`Heap` remains a complete public type for compatibility and to demonstrate its array representation. Initialize a new or previously destroyed object with `heap_criar` or `heap_construir`, check the return status, and release the internal array with `heap_destruir`. Avoid direct field mutation and shallow copies. See the [ADT design policy](./TAD.md).

## Public interface

```c
int heap_criar(Heap *heap, size_t capacidade_inicial);
void heap_destruir(Heap *heap);
int heap_vazio(const Heap *heap);
int heap_inserir(Heap *heap, int valor);
int heap_consultar_raiz(const Heap *heap, int *valor);
int heap_remover_raiz(Heap *heap, int *valor_removido);
int heap_construir(Heap *heap, const int *valores, size_t n);
int heap_valido(const Heap *heap);
void heap_sort(int *vetor, size_t n);
void heap_imprimir(const Heap *heap);
const char *heap_complexidade(void);
```

---

## Operations

### `heap_inserir`

Inserts a value at the end of the array and applies sift-up until the max-heap property is restored.

- **Complexity**: O(log n) for sift-up; a resize may cost O(n), so insertion is O(log n) amortized.
- Automatically resizes when the capacity is reached.

Example: append 80 at index 5, swap with its parent 40 at index 2, then stop because the root 90 is larger.

```mermaid
flowchart LR
    accTitle: Sift-up after insertion of 80
    A["[90, 70, 40, 10, 30, 80]"] -->|swap indices 5 and 2| B["[90, 70, 80, 10, 30, 40]"]
    B --> C["Stop: 90 >= 80"]
```

### `heap_consultar_raiz`

Returns the largest element, stored at position `0`.

- **Complexity**: O(1)

### `heap_remover_raiz`

Removes the largest element, replaces the root with the last element, and applies sift-down.

- **Complexity**: O(log n)

### `heap_construir`

Builds a heap from an existing array using bottom-up heapification.

- **Complexity**: O(n)

### `heap_sort`

Sorts an array in ascending order using a max heap.

- **Complexity**: O(n log n)
- **Extra space**: O(1)
- **Stable**: no

---

## Invariants

- The occupied portion of the array is contiguous, with 0 ≤ size ≤ capacity.
- Each parent is greater than or equal to each existing child; siblings need not be sorted.
- Empty heaps have no maximum; check the operation status.
- Insert restores heap order by sifting up; removal replaces the root with the last element and sifts down.

## Complexity summary

| Operation | Complexity |
|-----------|------------|
| Peek maximum | O(1) |
| Insert | O(log n) amortized; O(n) if resizing |
| Remove maximum | O(log n) |
| Build heap | O(n) |
| Heap sort | O(n log n) |
| Validate heap property | O(n) |

---

## Example

```c
#include "heap.h"
#include <stdio.h>

int main(void) {
    Heap heap;
    int maior = 0;

    if (!heap_criar(&heap, 4U)) {
        return 1;
    }
    if (!heap_inserir(&heap, 40) ||
        !heap_inserir(&heap, 10) ||
        !heap_inserir(&heap, 70)) {
        heap_destruir(&heap);
        return 1;
    }

    heap_consultar_raiz(&heap, &maior);
    printf("Maximum: %d\n", maior);

    while (heap_remover_raiz(&heap, &maior)) {
        printf("%d ", maior);
    }

    heap_destruir(&heap);
    return 0;
}
```

---

## Build and run

```bash
cd Heaps/Heap
make
make run
make test
make clean
```

---

## Exercises and tests

Trace the removal of the root after inserting 80, then compare the resulting heap with a sorted array. Check heap_valido after each operation and solve the [hash and heap exercises](../exercicios/03-hash-heap.md) (Portuguese).

Back to the [documentation index](./README.md).
