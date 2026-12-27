# Hash Table — Separate Chaining

[Português](../TabelaHash.md) | **English**

## Learning objectives

- Explain hashing, collisions and separate chaining.
- Calculate the load factor and predict when resizing occurs.
- Distinguish expected, amortized and worst-case cost.

## Representation

A hash table maps integer keys to integer values. It stores an array of bucket pointers; a hash function computes an index from the key and current capacity. In this implementation, the integer is converted to unsigned, mixed with shifts and multiplication, and reduced modulo the bucket count. Negative keys and values are supported. The public type is opaque.

Different keys may map to the same bucket. The diagram uses hypothetical keys k1 and k2 to show a collision; it is not a claim about particular outputs of the real hash function. A search computes the bucket and compares the actual keys in its chain.

```mermaid
flowchart LR
    accTitle: Separate chaining with two keys in the same bucket
    B0["Bucket 0"] --> N0["NULL"]
    B1["Bucket 1"] --> K1["(k1, 10)"] --> K2["(k2, 20)"] --> N1["NULL"]
    B2["Bucket 2"] --> K3["(k3, 30)"] --> N2["NULL"]
    B3["Bucket 3"] --> N3["NULL"]
```

## Main operations

```c
TabelaHash *tabela_hash_criar(size_t capacidade);
void tabela_hash_destruir(TabelaHash *tabela);
int tabela_hash_inserir(TabelaHash *tabela, int chave, int valor);
int tabela_hash_buscar(const TabelaHash *tabela, int chave, int *valor);
int tabela_hash_remover(TabelaHash *tabela, int chave);
int tabela_hash_contem(const TabelaHash *tabela, int chave);
size_t tabela_hash_tamanho(const TabelaHash *tabela);
size_t tabela_hash_capacidade(const TabelaHash *tabela);
double tabela_hash_fator_carga(const TabelaHash *tabela);
void tabela_hash_imprimir(const TabelaHash *tabela);
const char *tabela_hash_complexidade(void);
```

- Creation takes a positive initial capacity; failure returns NULL.
- Insertion returns 1 for a new key or an update and 0 for an invalid argument or allocation/size failure. Updates do not increase size.
- Search returns 1 and writes the value only if found; a null output pointer fails. Removal returns 1 if a key is removed.
- Capacity does not shrink automatically. Destruction frees all owned nodes and buckets.

## Load factor and resizing

The load factor is α = n / m, where n is the number of distinct keys and m is the number of buckets. Collisions are possible even when α is below 1. Before inserting a new key that would exceed 0.75, capacity doubles. The threshold is calculated as floor(3m/4) with integer arithmetic that avoids overflow.

| Keys | Buckets | Load factor |
|---:|---:|---:|
| 2 | 4 | 0.50 |
| 3 | 4 | 0.75 |
| 4 | 8 | 0.50 |
| 6 | 8 | 0.75 |
| 7 | 16 | 0.4375 |

### How rehashing works


```mermaid
flowchart TD
    accTitle: New key insertion and conditional rehash
    A["Compute bucket and search chain"] --> B{"Existing key?"}
    B -->|Yes| C["Update value; return 1"]
    B -->|No| D["Allocate new node"]
    D --> E{"Allocation succeeded?"}
    E -->|No| X["Return 0; unchanged"]
    E -->|Yes| F{"Would exceed load 0.75?"}
    F -->|No| I["Link node; increment size"]
    F -->|Yes| G["Allocate double bucket array"]
    G --> H{"Success?"}
    H -->|No| Y["Free new node; return 0"]
    H -->|Yes| J["Recompute indices and relink existing nodes"] --> I
    I --> R["Return 1"]
```


The new node is allocated first; the new array of buckets is allocated before changing existing links. The implementation then recomputes each index, relinks existing nodes without copying them, frees the previous array and inserts the new node. Allocation or size overflow failure leaves all previous keys, values, capacity and size unchanged.

## Invariants

- Each distinct key occurs in exactly one bucket, at the index determined by the current capacity.
- Every chain ends at NULL and has no cycles; size counts distinct reachable keys.
- A new key increases size by one, updating a key does not change size, and successful removal decreases size by one.
- A successful insertion maintains the load below or equal to 0.75; capacity remains positive.

## Complexity

| Operation | Expected | Worst case |
|---|---|---|
| Insert | O(1) amortized | O(n) |
| Search / remove | O(1) | O(n) |
| Rehash | O(n + m) | O(n + m) |
| Space | O(n + m) | O(n + m) |

Expected search/removal costs O(1 + α) under adequate key distribution. A pathological collision pattern may put all keys in one chain. One rehash traverses the buckets and nodes; at the growth threshold m = O(n + 1), and the geometric series of doubling costs gives expected amortized O(1) insertion. A single insertion may still be expensive.

## C example


```c
#include "tabela_hash.h"
#include <stdio.h>

int main(void) {
    TabelaHash *tabela = tabela_hash_criar(4U);
    if (tabela == NULL) {
        return 1;
    }
    for (int i = 0; i < 4; ++i) {
        if (!tabela_hash_inserir(tabela, i, i * 10)) {
            tabela_hash_destruir(tabela);
            return 1;
        }
    }
    int valor = 0;
    if (!tabela_hash_inserir(tabela, 2, 99) ||
        !tabela_hash_buscar(tabela, 2, &valor)) {
        tabela_hash_destruir(tabela);
        return 1;
    }
    printf("n=%zu m=%zu alpha=%.2f valor=%d\n",
           tabela_hash_tamanho(tabela), tabela_hash_capacidade(tabela),
           tabela_hash_fator_carga(tabela), valor);
    tabela_hash_destruir(tabela);
    return 0;
}
```


Expected output: `n=4 m=8 alpha=0.50 valor=99`.

## Exercises and tests

Predict the capacity before and after the fourth distinct insertion, and verify that updating an existing key does not change it. Compare auto-growth with a fixed-capacity variant using the same keys, hash function and input order. Record load, maximum chain length and execution time. Tests cover collisions, repeated growth, extreme integer keys and deterministic allocation failures using GNU ld wrapping. See the [practice list](../exercicios/03-hash-heap.md) (Portuguese) and [benchmark guide](../Benchmarks.md).
