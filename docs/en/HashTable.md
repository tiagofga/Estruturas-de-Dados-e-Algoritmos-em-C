# Hash Table — Separate Chaining

## Overview

This module implements a **hash table** in C using **separate chaining** to handle collisions. Each bucket stores a linked list of integer `(key, value)` pairs. The `TabelaHash` type is opaque, and negative keys and values are supported.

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
```

## Behavior and resizing

- Creating a table takes a positive initial bucket capacity.
- Inserting an existing key updates its value without allocating memory or resizing.
- Before inserting a new key that would exceed the load factor α = n / m of 0.75, the bucket capacity doubles.
- Rehashing allocates the new bucket array first, then recalculates indices and relinks the existing nodes, without allocating copies of them.
- Insertion returns 1 on success, or 0 on invalid input or allocation/size failure. In the latter case the previous keys, values, size and capacity remain unchanged.
- Search returns 1 on success and writes to the output pointer; removal returns 1 when a key is removed.
- Capacity is not reduced automatically after removal. `tabela_hash_capacidade` returns the current bucket count (0 for NULL).

For example, a table starting with four buckets can hold three keys at load factor 0.75. The fourth distinct insertion grows it to eight buckets, with load factor 0.50.

## Complexity

| Operation | Expected case | Worst case |
|----------|--------------|------------|
| Insert | O(1) amortized | O(n) |
| Search | O(1) | O(n) |
| Remove | O(1) | O(n) |
| Rehash | O(n + m) | O(n + m) |
| Space | O(n + m) | O(n + m) |

Here n is the number of keys and m the bucket count. Expected search and removal cost O(1 + α), assuming keys are distributed adequately across buckets. Collisions can still lead to O(n) time. A single rehash is linear in the number of buckets and nodes; at the growth threshold m = O(n + 1). Geometric growth spreads that work across insertions, yielding expected amortized O(1) insertion, not a worst-case constant-time guarantee.

## Practice

Compare this implementation with a fixed-capacity variant using the same hash function and dataset. Measure load factor, maximum chain length and execution time as the number of distinct keys grows. See the [Portuguese benchmark guide](../Benchmarks.md) for the growing versus pre-sized scenarios.

Tests cover collisions, repeated resizing, extreme integer keys, updates at the threshold, removal and deterministic allocation failures using GNU ld wrapping of malloc and calloc.
