# Grafo — Lista de Adjacência

**Português** | [English](./en/AdjacencyListGraph.md)

## Objetivos de aprendizagem

- Interpretar um grafo direcionado ou não-direcionado ponderado e sua representação.
- Rastrear BFS, DFS e Dijkstra, distinguindo quantidade de arestas de peso.
- Comparar matriz e lista de adjacência em grafos densos e esparsos.

## Representação

A lista de adjacência guarda um início por vértice; cada nó contém destino, peso positivo e próximo ponteiro. Ausência de entrada indica ausência de aresta. É adequada para grafos esparsos. No exemplo abaixo, inserir 0→1, 0→2, 1→2 coloca o vértice 2 primeiro na cadeia de 0, pois novas entradas são inseridas no início.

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
    accTitle: Grafo direcionado ponderado com três vértices
    A["0"] -->|2| B["1"]
    A -->|5| C["2"]
    B -->|1| C
```


Os pares nas cadeias significam (destino, peso). Cada aresta de saída ocorre uma vez.

```mermaid
flowchart LR
    accTitle: Listas de adjacência do mesmo grafo direcionado
    A["0"] --> B["(2, 5)"] --> C["(1, 2)"] --> N0["NULL"]
    D["1"] --> E["(2, 1)"] --> N1["NULL"]
    F["2"] --> N2["NULL"]
```


## Operações principais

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

- Verifique o retorno da criação e das operações de aresta (1 sucesso, 0 falha). Índices inválidos e pesos não positivos são rejeitados.
- No modo não-direcionado, a aresta é armazenada nos dois sentidos (laço próprio necessita de uma entrada); no direcionado, apenas de origem para destino.
- Consultar aresta retorna seu peso ou zero se inexistente/inválida. Inserir aresta existente atualiza o peso.
- BFS e DFS escrevem ordem de visita e quantidade em vetores fornecidos pelo chamador; visitam apenas vértices alcançáveis. Dijkstra recebe vetor de distâncias de capacidade pelo menos V; pesos negativos não são suportados.

## Algoritmos

BFS usa fila e visita por número de arestas a partir da origem, encontrando caminhos mínimos em grafos não ponderados. DFS explora um ramo antes de retornar; a ordem depende da iteração dos vizinhos. Dijkstra seleciona um vértice não visitado de menor distância provisória e relaxa suas arestas de saída. No diagrama, a distância 0→2 é 3 pelo caminho 0→1→2, não 5 pela aresta direta.

## Invariantes

- Toda aresta armazenada possui extremos válidos e peso positivo; não há duplicatas paralelas do mesmo par ordenado.
- Representações não-direcionadas são simétricas; arestas direcionadas não exigem uma aresta reversa.
- O chamador é proprietário do objeto grafo e deve liberar o armazenamento interno pelo destrutor. Não copie superficialmente nem manipule campos diretamente.

## Complexidade

| Operação | Custo |
|---|---|
| Espaço | O(V + E) |
| Criar | O(V) |
| Destruir | O(V + E) |
| Consultar / remover / atualizar aresta | O(1 + grau(u)) direcionado |
| BFS / DFS | O(V + E) |
| Dijkstra (seleção linear do mínimo) | O(V² + E) |

Para arestas não-direcionadas, inserção e remoção podem percorrer as duas cadeias, custando O(grau(u) + grau(v) + 1). V é o número de vértices e E o de arestas; listas usam O(V + E) mesmo armazenando arestas não-direcionadas duas vezes.

Veja também: [Matriz de adjacência](./Grafo.md).

## Exemplo C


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


Saída esperada: `0 2 3`.

## Exercícios e testes

Monte a matriz e as listas do exemplo, altere o peso de 1→2 e recalcule as distâncias de Dijkstra. Compare as ordens de BFS e DFS (a ordem dos vizinhos pode diferir). Teste extremos inválidos, vértices desconexos e atualização de arestas existentes. Resolva os [exercícios de grafos](./exercicios/05-grafos.md).
