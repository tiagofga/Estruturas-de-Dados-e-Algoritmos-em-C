# ADT — Abstract Data Type

[Português](../TAD.md) | **English**

## Overview

An **Abstract Data Type (ADT)** defines a data model by its behavior: the operations available, their expected effects, and their constraints. The internal representation is an implementation detail.

In C, an ADT is commonly represented by:

- a header file (`.h`) that exposes the public interface;
- a source file (`.c`) that implements the operations;
- documentation explaining the expected behavior and complexity.

---

## Main idea

An ADT separates:

| Aspect | Description |
|--------|-------------|
| Interface | What operations are available |
| Implementation | How data is stored and manipulated |
| User code | Uses the operations without depending on internal details |

---

## Example

A list ADT may provide operations such as:

```c
lista_inserir(...);
lista_remover(...);
lista_buscar(...);
lista_tamanho(...);
```

The user of the list does not need to know whether the implementation uses an array, a linked list, or another structure.

---

## Educational note

An ADT is a behavioral contract, not necessarily an opaque C type. A complete public struct allows clients to access its fields; an incomplete type enforces encapsulation at compile time.

## Interface inventory and design policy

| Model | Current types | Decision |
|-------|---------------|----------|
| Opaque, module-allocated | `ListaEncadeada`, `TabelaHash`, `UnionFind` | Preserve: protects nodes, resizing and internal invariants. |
| Opaque, returned root | `AVLNo` | Preserve: rotations may change the root. |
| Complete, caller-owned dynamic container | `Lista`, `Fila`, `Pilha`, `ListaDupla`, `Heap`, `Grafo`, `GrafoLista` | Preserve compatibility and educational representation; use public operations. |
| Complete, module-allocated node | `No` (BST) | Preserve the teaching representation of children and recursion. |
| Complete, embedded storage | `ListaEstatica`, `FilaEstatica`, `PilhaEstatica` | Preserve caller allocation without dynamic element storage. |
| Public data records and enums | `ArestaPeso`, search/sort selections and status | Value types, not memory-owning ADTs. |

`ListaDuplaNo` and `GrafoListaAresta` are implementation details currently visible in public headers; clients should not modify them. Search and sort operate on caller-provided arrays.

## Ownership and contracts

- Opaque objects: check creation for `NULL`; destroy once using the matching function and do not use the pointer afterward.
- Caller-owned dynamic containers: initialize before use, check creation status when returned, and destroy internal resources before reinitializing. Do not shallow-copy owning structs or edit their fields.
- Static containers: initialize through the API, respect capacity, and preserve size/index invariants through operations.
- BST/AVL: start with a null root and store the returned root after insertion (and AVL removal). Destroy through the API; duplicates are ignored. Current insertion APIs cannot distinguish allocation failure in a nonempty tree via a separate status.
- Check each return contract: zero does not always mean failure (for example, sorting status uses zero for success). Union-find queries may perform path compression.

Prefer opaque types for new dynamic ADTs that own memory and maintain invariants. Preserve complete types for value records, embedded storage and deliberate teaching examples. For existing public interfaces, prefer additive read-only queries rather than breaking layout and allocation conventions. Any opaque migration requires a separate justified PR, compatibility analysis, tests and examples; students can still study implementation source.

The [doubly linked list](./LinkedLists.md) now provides first/last queries without accessing nodes directly. The [heap](./Heap.md) and [BST](./Tree.md) retain their existing representation for compatibility.

For a complete Portuguese example and the distinction between a public value record and an opaque type, see the [Portuguese reference](../TAD.md).

---

Back to the [documentation index](./README.md).
