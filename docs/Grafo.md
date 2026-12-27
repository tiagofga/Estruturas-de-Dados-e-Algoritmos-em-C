# Grafo — Grafo direcionado e não-direcionado com Matriz de Adjacência

**Português** | [English](./en/Graph.md)

## Objetivos de aprendizagem

- Interpretar um grafo direcionado ou não-direcionado ponderado e sua representação.
- Rastrear BFS, DFS e Dijkstra, distinguindo quantidade de arestas de peso.
- Comparar matriz e lista de adjacência em grafos densos e esparsos.

## Representação

A matriz possui V linhas e V colunas. Cada vértice é um índice de 0 a V-1. M[u][v] vale zero quando não há aresta e um peso positivo caso contrário; arestas não ponderadas usam peso 1.

```c
typedef struct {
    size_t vertices;
    int direcionado;
    int **matriz;
} Grafo;
```


```mermaid
flowchart LR
    accTitle: Grafo direcionado ponderado com três vértices
    A["0"] -->|2| B["1"]
    A -->|5| C["2"]
    B -->|1| C
```


Linhas são origens; colunas, destinos. O mesmo grafo possui a seguinte matriz.

| Origem / destino | 0 | 1 | 2 |
|---|---:|---:|---:|
| 0 | 0 | 2 | 5 |
| 1 | 0 | 0 | 1 |
| 2 | 0 | 0 | 0 |

## Operações principais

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

- Verifique o retorno da criação e das operações de aresta (1 sucesso, 0 falha). Índices inválidos e pesos não positivos são rejeitados.
- No modo não-direcionado, a aresta é armazenada nos dois sentidos (laço próprio necessita de uma entrada); no direcionado, apenas de origem para destino.
- Consultar aresta retorna seu peso ou zero se inexistente/inválida. Inserir aresta existente atualiza o peso.
- BFS e DFS escrevem ordem de visita e quantidade em vetores fornecidos pelo chamador; visitam apenas vértices alcançáveis. Dijkstra recebe vetor de distâncias de capacidade pelo menos V; pesos negativos não são suportados.

## Algoritmos

BFS usa fila e visita por número de arestas a partir da origem, encontrando caminhos mínimos em grafos não ponderados. DFS explora um ramo antes de retornar; a ordem depende da iteração dos vizinhos. Dijkstra seleciona um vértice não visitado de menor distância provisória e relaxa suas arestas de saída. No diagrama, a distância 0→2 é 3 pelo caminho 0→1→2, não 5 pela aresta direta.

O módulo de matriz também implementa ordenação topológica de Kahn para grafos direcionados acíclicos; retorna falha para ciclos ou grafos não-direcionados. Uma ordem válida no exemplo é 0, 1, 2.

## Invariantes

- Toda aresta armazenada possui extremos válidos e peso positivo; não há duplicatas paralelas do mesmo par ordenado.
- Representações não-direcionadas são simétricas; arestas direcionadas não exigem uma aresta reversa.
- O chamador é proprietário do objeto grafo e deve liberar o armazenamento interno pelo destrutor. Não copie superficialmente nem manipule campos diretamente.

## Complexidade

| Operação | Custo |
|---|---|
| Espaço / criar | O(V²) |
| Destruir (liberar linhas) | O(V) |
| Inserir / remover / consultar aresta | O(1) |
| Listar vizinhos | O(V) |
| BFS / DFS / Dijkstra / ordenação topológica | O(V²) |

A matriz é adequada quando a consulta de arestas deve ser constante, mas aloca todas as V² células mesmo em grafos esparsos.

Veja também: [Lista de adjacência](./GrafoListaAdjacencia.md).

## Exemplo C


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


Saída esperada: `0 2 3`.

## Exercícios e testes

Monte a matriz e as listas do exemplo, altere o peso de 1→2 e recalcule as distâncias de Dijkstra. Compare as ordens de BFS e DFS (a ordem dos vizinhos pode diferir). Teste extremos inválidos, vértices desconexos e atualização de arestas existentes. Resolva os [exercícios de grafos](./exercicios/05-grafos.md).
