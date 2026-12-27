# Graph — Adjacency Matrix and Graph Algorithms

[Português](../Grafo.md) | **English**

## Learning objectives

- Interpret a directed or undirected weighted graph and its representation.
- Trace BFS, DFS and Dijkstra, distinguishing edge count from weight.
- Compare adjacency matrix and list in dense and sparse scenarios.

## Representation

The matrix has V rows and V columns. Each vertex is an index from 0 to V-1. Entry M[u][v] is zero for no edge and a positive weight otherwise; unweighted edges have weight 1.

```c
typedef struct {
    size_t vertices;
    int direcionado;
    int **matriz;
} Grafo;
```


```mermaid
flowchart LR
    accTitle: Directed weighted graph with three vertices
    A["0"] -->|2| B["1"]
    A -->|5| C["2"]
    B -->|1| C
```


Rows are origins; columns are destinations. The same graph has the following matrix.

| Origin / destination | 0 | 1 | 2 |
|---|---:|---:|---:|
| 0 | 0 | 2 | 5 |
| 1 | 0 | 0 | 1 |
| 2 | 0 | 0 | 0 |

## Main operations

```c
int grafo_criar(Grafo *grafo, size_t vertices);
int grafo_criar_direcionado(Grafo *grafo, size_t vertices, int direcionado);
void grafo_destruir(Grafo *grafo);
int grafo_adicionar_aresta(Grafo *grafo, size_t origem, size_t destino);
int grafo_adicionar_aresta_ponderada(Grafo *grafo, size_t origem, size_t destino, int peso);
int grafo_remover_aresta(Grafo *grafo, size_t origem, size_t destino);
int grafo_tem_aresta(const Grafo *grafo, size_t origem, size_t destino);
int grafo_bfs(const Grafo *grafo, size_t inicio, size_t *ordem, size_t capacidade, size_t *visitados);
int grafo_dfs(const Grafo *grafo, size_t inicio, size_t *ordem, size_t capacidade, size_t *visitados);
int grafo_dijkstra(const Grafo *grafo, size_t origem, int *distancias, size_t capacidade);
int grafo_ordenacao_topologica(const Grafo *grafo, size_t *ordem, size_t capacidade, size_t *tamanho_ordem);
void grafo_imprimir(const Grafo *grafo);
```

- Check creation and edge-operation returns (1 success, 0 failure). Invalid vertex indices and nonpositive weights are rejected.
- In undirected mode, an edge is stored in both directions (a self-loop needs only one entry); in directed mode only from origin to destination.
- Checking an edge returns its stored weight or zero if missing or invalid. Adding an existing edge updates the weight.
- BFS and DFS write visit order and count to caller-provided buffers; only reachable vertices are visited. Dijkstra takes a distance buffer of capacity at least V; negative weights are unsupported.

## Algorithms

BFS uses a queue and visits by number of edges from the source, so it finds shortest paths in unweighted graphs. DFS explores a branch before backtracking; the order depends on neighbor iteration. Dijkstra selects an unvisited vertex with smallest tentative distance and relaxes outgoing edges. For the diagram above, distance 0→2 is 3 via 0→1→2, not 5 via the direct edge.

The matrix module also implements Kahn's topological sort for directed acyclic graphs; it returns failure for cycles or undirected graphs. A valid order for the example is 0, 1, 2.

## Invariants

- Every stored edge has valid endpoints and positive weight; no parallel duplicates for the same ordered pair.
- Undirected representations are symmetric; directed edges need not have a reverse edge.
- The caller owns the graph object and must release internal storage through the destructor. Do not shallow-copy or manipulate fields directly.

## Complexity

| Operation | Cost |
|---|---|
| Space / create | O(V²) |
| Destroy (row frees) | O(V) |
| Add / remove / check edge | O(1) |
| List neighbors | O(V) |
| BFS / DFS / Dijkstra / topological sort | O(V²) |

A matrix is ideal when edge lookup must be constant time, but allocates all V² cells even for sparse graphs.

See also: [Adjacency list](./AdjacencyListGraph.md).

## C example


```c
#include "grafo.h"
#include <stdio.h>

int main(void) {
    Grafo g;
    int dist[3];
    if (!grafo_criar_direcionado(&g, 3U, 1)) {
        return 1;
    }
    int ok = grafo_adicionar_aresta_ponderada(&g, 0U, 1U, 2) &&
             grafo_adicionar_aresta_ponderada(&g, 0U, 2U, 5) &&
             grafo_adicionar_aresta_ponderada(&g, 1U, 2U, 1) &&
             grafo_dijkstra(&g, 0U, dist, 3U);
    if (ok) {
        printf("%d %d %d\n", dist[0], dist[1], dist[2]);
    }
    grafo_destruir(&g);
    return ok ? 0 : 1;
}
```


Expected output: `0 2 3`.

## Exercises and tests

Compute the matrix and lists for the example, change the weight of 1→2, and recalculate Dijkstra distances. Compare the visit orders in BFS and DFS (neighbor order may differ). Test invalid endpoints, disconnected vertices and updates of existing edges. Solve the [graph exercises](../exercicios/05-grafos.md) (Portuguese).
