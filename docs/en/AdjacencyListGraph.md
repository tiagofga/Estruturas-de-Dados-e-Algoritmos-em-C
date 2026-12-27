# Graph — Adjacency List

[Português](../GrafoListaAdjacencia.md) | **English**

## Learning objectives

- Interpret a directed or undirected weighted graph and its representation.
- Trace BFS, DFS and Dijkstra, distinguishing edge count from weight.
- Compare adjacency matrix and list in dense and sparse scenarios.

## Representation

An adjacency list stores one head per vertex; each node contains a destination, positive weight and next pointer. No entry means no edge. This is suitable for sparse graphs. In the example below, inserting edges 0→1, 0→2, 1→2 puts vertex 2 first in the chain of vertex 0 because new entries are inserted at the head.

```c
typedef struct GrafoListaAresta {
    size_t destino;
    int peso;
    struct GrafoListaAresta *proximo;
} GrafoListaAresta;

typedef struct {
    size_t vertices;
    int direcionado;
    GrafoListaAresta **adjacencias;
} GrafoLista;
```


```mermaid
flowchart LR
    accTitle: Directed weighted graph with three vertices
    A["0"] -->|2| B["1"]
    A -->|5| C["2"]
    B -->|1| C
```


The pairs in the chains mean (destination, weight). Each outgoing edge occurs once.

```mermaid
flowchart LR
    accTitle: Adjacency lists for the same directed graph
    A["0"] --> B["(2, 5)"] --> C["(1, 2)"] --> N0["NULL"]
    D["1"] --> E["(2, 1)"] --> N1["NULL"]
    F["2"] --> N2["NULL"]
```


## Main operations

```c
int grafo_lista_criar(GrafoLista *grafo, size_t vertices, int direcionado);
void grafo_lista_destruir(GrafoLista *grafo);
int grafo_lista_adicionar_aresta(GrafoLista *grafo, size_t origem, size_t destino);
int grafo_lista_adicionar_aresta_ponderada(GrafoLista *grafo, size_t origem, size_t destino, int peso);
int grafo_lista_remover_aresta(GrafoLista *grafo, size_t origem, size_t destino);
int grafo_lista_tem_aresta(const GrafoLista *grafo, size_t origem, size_t destino);
int grafo_lista_bfs(const GrafoLista *grafo, size_t inicio, size_t *ordem, size_t capacidade, size_t *visitados);
int grafo_lista_dfs(const GrafoLista *grafo, size_t inicio, size_t *ordem, size_t capacidade, size_t *visitados);
int grafo_lista_dijkstra(const GrafoLista *grafo, size_t origem, int *distancias, size_t capacidade);
void grafo_lista_imprimir(const GrafoLista *grafo);
const char *grafo_lista_complexidade(void);
```

- Check creation and edge-operation returns (1 success, 0 failure). Invalid vertex indices and nonpositive weights are rejected.
- In undirected mode, an edge is stored in both directions (a self-loop needs only one entry); in directed mode only from origin to destination.
- Checking an edge returns its stored weight or zero if missing or invalid. Adding an existing edge updates the weight.
- BFS and DFS write visit order and count to caller-provided buffers; only reachable vertices are visited. Dijkstra takes a distance buffer of capacity at least V; negative weights are unsupported.

## Algorithms

BFS uses a queue and visits by number of edges from the source, so it finds shortest paths in unweighted graphs. DFS explores a branch before backtracking; the order depends on neighbor iteration. Dijkstra selects an unvisited vertex with smallest tentative distance and relaxes outgoing edges. For the diagram above, distance 0→2 is 3 via 0→1→2, not 5 via the direct edge.

## Invariants

- Every stored edge has valid endpoints and positive weight; no parallel duplicates for the same ordered pair.
- Undirected representations are symmetric; directed edges need not have a reverse edge.
- The caller owns the graph object and must release internal storage through the destructor. Do not shallow-copy or manipulate fields directly.

## Complexity

| Operation | Cost |
|---|---|
| Space | O(V + E) |
| Create | O(V) |
| Destroy | O(V + E) |
| Read / remove / update edge | O(1 + deg(u)) directed |
| BFS / DFS | O(V + E) |
| Dijkstra (linear minimum selection) | O(V² + E) |

For an undirected edge, insertion and removal may traverse both endpoint chains, costing O(deg(u) + deg(v) + 1). V is the vertex count and E the edge count; adjacency lists use O(V + E) even though undirected edges may be stored twice.

See also: [Adjacency matrix](./Graph.md).

## C example


```c
#include "grafo_lista.h"
#include <stdio.h>

int main(void) {
    GrafoLista g;
    int dist[3];
    if (!grafo_lista_criar(&g, 3U, 1)) {
        return 1;
    }
    int ok = grafo_lista_adicionar_aresta_ponderada(&g, 0U, 1U, 2) &&
             grafo_lista_adicionar_aresta_ponderada(&g, 0U, 2U, 5) &&
             grafo_lista_adicionar_aresta_ponderada(&g, 1U, 2U, 1) &&
             grafo_lista_dijkstra(&g, 0U, dist, 3U);
    if (ok) {
        printf("%d %d %d\n", dist[0], dist[1], dist[2]);
    }
    grafo_lista_destruir(&g);
    return ok ? 0 : 1;
}
```


Expected output: `0 2 3`.

## Exercises and tests

Compute the matrix and lists for the example, change the weight of 1→2, and recalculate Dijkstra distances. Compare the visit orders in BFS and DFS (neighbor order may differ). Test invalid endpoints, disconnected vertices and updates of existing edges. Solve the [graph exercises](../exercicios/05-grafos.md) (Portuguese).
