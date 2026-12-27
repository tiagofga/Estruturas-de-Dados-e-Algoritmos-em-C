# AVL — Self-Balancing Binary Search Tree

[Português](../AVL.md) | **English**

## Learning objectives

- Compute height and balance factor.
- Identify the four rotation cases and verify the BST ordering afterwards.
- Use the public API while preserving the root returned by each operation.

## Representation

An AVL is a binary search tree that stores the height of each node. The null subtree has height zero and a leaf has height one. The balance factor is left height minus right height. Each node must have balance factor -1, 0 or +1, keeping the tree height logarithmic in the number of nodes. The type AVLNo is opaque.

## Main operations

```c
AVLNo *avl_inserir(AVLNo *raiz, int valor);
AVLNo *avl_remover(AVLNo *raiz, int valor);
int avl_buscar(const AVLNo *raiz, int valor);
int avl_altura(const AVLNo *raiz);
int avl_fator_balanceamento(const AVLNo *raiz);
int avl_esta_balanceada(const AVLNo *raiz);
void avl_em_ordem(const AVLNo *raiz, int *vetor, size_t capacidade, size_t *tamanho);
void avl_destruir(AVLNo *raiz);
```

The returned root may change after insertion or removal. Keep it in the caller. Duplicate values are ignored; insertion has no separate allocation-failure status when the tree is nonempty. To confirm insertion, search for the requested value. For in-order output, initialize the supplied size to zero and pass the buffer capacity; the function never writes more than that capacity.

## Rotations

After an insertion or removal, update heights on the path to the root and rotate if the balance factor exceeds the allowed range. L and R denote left and right children. A single rotation also reconnects the middle subtree if it exists; the examples use three nodes to isolate the cases.

| Case | Correction |
|---|---|
| LL | Right rotation |
| RR | Left rotation |
| LR | Left, then right |
| RL | Right, then left |

### LL — Right at 30

Insert: 30, 20, 10.

```mermaid
flowchart LR
    accTitle: AVL LL — before and after rotations
    subgraph old["Before"]
        direction TB
        A["30"] -->|L| B["20"]
        B -->|L| C["10"]
    end
    subgraph balanced["After"]
        direction TB
        D["20"] -->|L| E["10"]
        D -->|R| F["30"]
    end
    old -->|rotate| balanced
```

### RR — Left at 10

Insert: 10, 20, 30.

```mermaid
flowchart LR
    accTitle: AVL RR — before and after rotations
    subgraph old["Before"]
        direction TB
        A["10"] -->|R| B["20"]
        B -->|R| C["30"]
    end
    subgraph balanced["After"]
        direction TB
        D["20"] -->|L| E["10"]
        D -->|R| F["30"]
    end
    old -->|rotate| balanced
```

### LR — Left at 10, right at 30

Insert: 30, 10, 20.

```mermaid
flowchart LR
    accTitle: AVL LR — before and after rotations
    subgraph old["Before"]
        direction TB
        A["30"] -->|L| B["10"]
        B -->|R| C["20"]
    end
    subgraph balanced["After"]
        direction TB
        D["20"] -->|L| E["10"]
        D -->|R| F["30"]
    end
    old -->|rotate| balanced
```

### RL — Right at 30, left at 10

Insert: 10, 30, 20.

```mermaid
flowchart LR
    accTitle: AVL RL — before and after rotations
    subgraph old["Before"]
        direction TB
        A["10"] -->|R| B["30"]
        B -->|L| C["20"]
    end
    subgraph balanced["After"]
        direction TB
        D["20"] -->|L| E["10"]
        D -->|R| F["30"]
    end
    old -->|rotate| balanced
```


## Removal

Remove a leaf, replace a one-child node by its child, or replace a two-child node with its in-order successor. Rebalance all affected ancestors on the return path; removal may require more than one rebalance.

## Invariants

- Every left subtree contains smaller keys and every right subtree larger keys.
- Stored height equals 1 + max(left height, right height).
- Absolute balance factor is at most one at every node, not just the root.
- Rotations preserve the set of keys and in-order traversal.

## Complexity

| Operation | Cost |
|---|---|
| Search / insert / remove | O(log n) |
| One rotation | O(1) |
| Traversal / destruction | O(n) |
| Storage | O(n) |
| Recursive stack (balanced tree) | O(log n) |

## C example


```c
#include "avl.h"
#include <stdio.h>

int main(void) {
    AVLNo *raiz = NULL;
    const int valores[] = {30, 10, 20};
    for (size_t i = 0; i < 3U; ++i) {
        raiz = avl_inserir(raiz, valores[i]);
        if (!avl_buscar(raiz, valores[i])) {
            avl_destruir(raiz);
            return 1;
        }
    }
    int ordem[3];
    size_t n = 0U;
    avl_em_ordem(raiz, ordem, 3U, &n);
    for (size_t i = 0; i < n; ++i) {
        printf("%d ", ordem[i]);
    }
    printf("\n");
    int ok = avl_esta_balanceada(raiz);
    avl_destruir(raiz);
    return ok ? 0 : 1;
}
```


Output: `10 20 30`. The LR insertion sequence preserves the sorted traversal and produces a balanced tree.

## Exercises and tests

Draw all four insertion sequences, compare heights before and after, and then remove one key. Verify with avl_esta_balanceada and avl_em_ordem. Run the AVL tests and solve the [tree list](../exercicios/04-arvores.md) (Portuguese).
