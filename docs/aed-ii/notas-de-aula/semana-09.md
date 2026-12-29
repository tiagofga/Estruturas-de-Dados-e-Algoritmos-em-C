# Notas de aula 09 — Representações de grafos

[Percurso AED II](../README.md) · [Aula](../aulas/semana-09.md) · [Notas de aula](../notas-de-aula/semana-09.md) · [Estudo guiado](../estudos-guiados/semana-09.md) · [Laboratório](../laboratorios/semana-09.md) · [Atividades](../atividades/semana-09.md)

Referência: [GrafoListaAdjacencia](../../GrafoListaAdjacencia.md) · [Exercícios](../../exercicios/05-grafos.md).

## Conceitos

Matriz usa V² posições e consulta direta; lista guarda vizinhos e custa O(V+E). Em grafo direcionado, cada arco é armazenado uma vez; em não direcionado, normalmente duas. Os módulos reais aceitam pesos positivos; o exemplo representa arcos sem peso.

## Ilustração

![Representações de grafos: Arcos 0→1, 0→2, 1→2: linha 0 da matriz é 0,1,1,0; cadeia de 0 é 2→1.](../../assets/images/grafos/representacoes.svg)

## Pseudocódigo

```text
para cada arco u→v: matriz[u][v]=1
adicionar v à cadeia de u
comparar todas as consultas
```

## Exemplo em C

```c
enum { V=4, E=8 };
typedef struct { size_t destino; int prox; } Aresta;
typedef struct { int matriz[V][V],inicio[V]; Aresta a[E]; size_t n; } Grafo;
void iniciar(Grafo *g){
    *g=(Grafo){0};for(size_t i=0;i<V;++i)g->inicio[i]=-1;
}
int adicionar(Grafo *g,size_t u,size_t v){
    if(u>=V||v>=V)return 0;
    if(g->matriz[u][v])return 1;
    if(g->n==E)return 0;
    size_t i=g->n++;g->a[i]=(Aresta){v,g->inicio[u]};
    g->inicio[u]=(int)i;g->matriz[u][v]=1;return 1;
}
int lista_tem(const Grafo *g,size_t u,size_t v){
    if(u>=V||v>=V)return 0;
    for(int i=g->inicio[u];i>=0;i=g->a[i].prox)
        if(g->a[i].destino==v)return 1;
    return 0;
}
```

## Rastreamento

Arcos 0→1, 0→2, 1→2: linha 0 da matriz é 0,1,1,0; cadeia de 0 é 2→1.

## Complexidade

Matriz Θ(V²), consulta Θ(1); lista Θ(V+E), consulta O(1+grau de saída). O laboratório mantém ambas para comparação, não para economizar memória.
