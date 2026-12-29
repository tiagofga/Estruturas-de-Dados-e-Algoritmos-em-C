# Notas de aula 10 — BFS e DFS

[Percurso AED II](../README.md) · [Aula](../aulas/semana-10.md) · [Notas de aula](../notas-de-aula/semana-10.md) · [Estudo guiado](../estudos-guiados/semana-10.md) · [Laboratório](../laboratorios/semana-10.md) · [Atividades](../atividades/semana-10.md)

Referência: [Grafo](../../Grafo.md) · [Exercícios](../../exercicios/05-grafos.md).

## Conceitos

BFS usa fila e encontra distâncias mínimas em número de arestas; DFS explora ramos recursivamente. Marcar na entrada evita ciclos. Uma origem visita apenas vértices alcançáveis; em grafo não direcionado, repetir a partir de não visitados identifica componentes. Em direcionado isso não identifica necessariamente componentes fortemente conexas.

## Ilustração

![BFS e DFS: Com vizinhos em ordem crescente: BFS 0,1,2,3; DFS 0,1,3,2; vértice 4 isolado.](../../assets/images/grafos/percursos.svg)

## Pseudocódigo

```text
BFS: marcar origem e enfileirar; retirar e marcar vizinhos inéditos
DFS: marcar origem; visitar recursivamente vizinhos inéditos
```

## Exemplo em C

```c
enum { V=5 };
typedef int Matriz[V][V];
void bfs(Matriz g,size_t s,int dist[V]){
    size_t q[V],a=0,b=0;
    for(size_t i=0;i<V;++i)dist[i]=-1;
    if(s>=V)return;
    dist[s]=0;q[b++]=s;
    while(a<b){size_t u=q[a++];
        for(size_t v=0;v<V;++v)if(g[u][v]&&dist[v]<0){
            dist[v]=dist[u]+1;q[b++]=v;}}
}
void dfs(Matriz g,size_t u,int visto[V],size_t ordem[V],size_t *n){
    if(u>=V||visto[u])return;
    visto[u]=1;ordem[(*n)++]=u;
    for(size_t v=0;v<V;++v)if(g[u][v])dfs(g,v,visto,ordem,n);
}
```

## Rastreamento

Com vizinhos em ordem crescente: BFS 0,1,2,3; DFS 0,1,3,2; vértice 4 isolado.

## Complexidade

Matriz: O(V²) no pior caso; lista: O(V+E). Fila, marcações e pilha recursiva O(V).
