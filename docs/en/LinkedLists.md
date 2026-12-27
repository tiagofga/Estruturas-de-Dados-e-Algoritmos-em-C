# Linked Lists

[Português](../ListasEncadeadas.md) | **English**

## Learning objectives

- Explain how nodes and pointers form a list.
- Trace insertion and removal without losing links.
- Compare the space, access and traversal costs of singly and doubly linked lists.

## Singly linked list

Unlike a sequential array, nodes are not required to occupy contiguous memory. Each node has an integer value and a pointer to its successor. The list stores its head and size; the last node points to NULL. The public type is opaque: create and destroy it using its API.

```mermaid
flowchart LR
    accTitle: Singly linked list from head to null
    H["head"] --> A["10"]
    A -->|proximo| B["20"]
    B -->|proximo| C["30"]
    C --> N["NULL"]
```

### Main operations

```c
ListaEncadeada *lista_encadeada_criar(void);
void lista_encadeada_destruir(ListaEncadeada *lista);
int lista_encadeada_inserir_inicio(ListaEncadeada *lista, int valor);
int lista_encadeada_inserir_fim(ListaEncadeada *lista, int valor);
int lista_encadeada_remover(ListaEncadeada *lista, int valor);
int lista_encadeada_buscar(const ListaEncadeada *lista, int valor);
size_t lista_encadeada_tamanho(const ListaEncadeada *lista);
void lista_encadeada_imprimir(const ListaEncadeada *lista);
const char *lista_encadeada_complexidade(void);
```

Insertion at the front only changes the head; insertion at the back traverses the list because this implementation has no tail pointer. Search returns whether a value is present; removal removes only the first occurrence. Insertion returns 0 on invalid input or allocation failure.

### Middle removal

To remove 20, retain the predecessor (10), make its next pointer refer to 30, then free the removed node and decrement the size. Removing the head instead updates the head pointer. A missing value leaves the list unchanged.

```mermaid
flowchart TB
    accTitle: Removal of the middle node, before and after
    subgraph old["Before"]
        direction LR
        A["10"] --> B["20"] --> C["30"] --> N["NULL"]
    end
    subgraph next["After removing 20"]
        direction LR
        D["10"] --> E["30"] --> F["NULL"]
    end
    old -->|remove 20| next
```

## Doubly linked list

Each node also has a predecessor pointer, and the list stores the first and last nodes. This allows traversal in both directions and insertion at either endpoint in constant time. The caller-owned type remains complete for teaching; never modify nodes directly or shallow-copy the owning object. See the [ADT policy](./TAD.md).

```mermaid
flowchart LR
    accTitle: Doubly linked list with head, tail and links in both directions
    H["head"] --> A["10"]
    A -->|proximo| B["20"]
    B -->|proximo| C["30"]
    C -->|anterior| B
    B -->|anterior| A
    A -->|anterior| N["NULL"]
    C -->|proximo| M["NULL"]
    T["tail"] --> C
```

### Main operations

```c
void lista_dupla_criar(ListaDupla *lista);
void lista_dupla_destruir(ListaDupla *lista);
int lista_dupla_inserir_inicio(ListaDupla *lista, int valor);
int lista_dupla_inserir_fim(ListaDupla *lista, int valor);
int lista_dupla_remover(ListaDupla *lista, int valor);
int lista_dupla_buscar(const ListaDupla *lista, int valor);
size_t lista_dupla_tamanho(const ListaDupla *lista);
int lista_dupla_primeiro(const ListaDupla *lista, int *valor);
int lista_dupla_ultimo(const ListaDupla *lista, int *valor);
void lista_dupla_imprimir_inicio_fim(const ListaDupla *lista);
void lista_dupla_imprimir_fim_inicio(const ListaDupla *lista);
const char *lista_dupla_complexidade(void);
```

The first/last queries are O(1), return 1 on success and 0 for an empty/null list or a null output pointer; the output remains unchanged on failure. Removal by value searches from the head and repairs both links.

## Invariants

- List size equals the number of nodes reachable from the head; there are no cycles.
- Empty lists have size zero and null head (and null tail for doubly linked lists).
- In a doubly linked list, the first predecessor and last successor are null; if A points forward to B, B points back to A.
- Each allocated node has exactly one owner and is freed once.

## Complexity

| Operation | Singly | Doubly |
|---|---|---|
| Insert at front | O(1) | O(1) |
| Insert at back | O(n) | O(1) |
| Search or remove by value | O(n) | O(n) |
| Access arbitrary position (conceptual) | O(n) | O(n) |
| Space | O(n) | O(n) |

Relinking a known node can take O(1) when the necessary neighbors are known, but the public removal-by-value functions still need a search. The double list uses an extra pointer per node; array-based lists typically have better memory locality.

## C example

Use both public headers and link both implementations. The output is [10, 30] followed by [30, 10], showing the removal and reverse traversal.

```c
#include "lista_encadeada.h"
#include "lista_dupla.h"
#include <stdio.h>

int main(void) {
    ListaEncadeada *simples = lista_encadeada_criar();
    ListaDupla dupla;
    lista_dupla_criar(&dupla);
    if (simples == NULL) {
        return 1;
    }
    int ok = lista_encadeada_inserir_fim(simples, 10) &&
             lista_encadeada_inserir_fim(simples, 20) &&
             lista_encadeada_inserir_fim(simples, 30) &&
             lista_encadeada_remover(simples, 20) &&
             lista_dupla_inserir_inicio(&dupla, 10) &&
             lista_dupla_inserir_fim(&dupla, 30);
    if (ok) {
        lista_encadeada_imprimir(simples);
        lista_dupla_imprimir_fim_inicio(&dupla);
    }
    lista_encadeada_destruir(simples);
    lista_dupla_destruir(&dupla);
    return ok ? 0 : 1;
}
```


```bash
make -C Lineares/ListaEncadeada test
make -C Lineares/ListaDuplamenteEncadeada test
```

## Exercises and tests

Trace removing the head, middle and last node; check the size and neighbors after each operation. Compare removing by position versus removing by value. Try the [linked-list exercises](../exercicios/01-listas.md) (Portuguese) and the [sequential list](./List.md).
