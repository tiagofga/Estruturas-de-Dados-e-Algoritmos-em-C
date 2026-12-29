# Laboratório 12 — Dijkstra e Bellman-Ford

[Percurso AED II](../README.md) · [Aula](../aulas/semana-12.md) · [Notas de aula](../notas-de-aula/semana-12.md) · [Estudo guiado](../estudos-guiados/semana-12.md) · [Laboratório](../laboratorios/semana-12.md) · [Atividades](../atividades/semana-12.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivo

Validar algoritmos com testes.

## Exemplo reproduzível

Exemplo independente de dimensão fixa; pressupõe índices válidos, pesos de módulo até 100 e entradas pequenas (até 16 arestas), salvo casos testados. Salve como `semana-12.c`.

```c
#include <assert.h>
#include <stddef.h>

enum { V=4, INF=10000 };
typedef struct { size_t u,v; int w; } A;
void iniciar(int d[V]){for(size_t i=0;i<V;++i)d[i]=INF;d[0]=0;}
int bellman(const A *a,size_t n,int d[V]){
    iniciar(d);
    for(size_t k=1;k<V;++k)for(size_t i=0;i<n;++i)
        if(d[a[i].u]!=INF&&d[a[i].u]+a[i].w<d[a[i].v])d[a[i].v]=d[a[i].u]+a[i].w;
    for(size_t i=0;i<n;++i)if(d[a[i].u]!=INF&&d[a[i].u]+a[i].w<d[a[i].v])return 0;
    return 1;
}
int dijkstra(const A *a,size_t n,int d[V]){
    int visto[V]={0};iniciar(d);
    for(size_t i=0;i<n;++i)if(a[i].w<0)return 0;
    for(size_t k=0;k<V;++k){size_t u=V;
        for(size_t v=0;v<V;++v)if(!visto[v]&&(u==V||d[v]<d[u]))u=v;
        if(u==V||d[u]==INF)break;
        visto[u]=1;
        for(size_t i=0;i<n;++i)if(a[i].u==u&&d[u]+a[i].w<d[a[i].v])d[a[i].v]=d[u]+a[i].w;
    }return 1;
}

int main(void){
    A a[]={{0,1,2},{0,2,5},{1,2,1}};int d[V],e[V];
    assert(dijkstra(a,3,d)&&bellman(a,3,e));
    for(size_t i=0;i<V;++i)assert(d[i]==e[i]);
    assert(d[2]==3&&d[3]==INF);
    A b[]={{0,1,1},{1,2,-2},{2,1,0}};
    assert(!dijkstra(b,3,d)&&!bellman(b,3,d));
    A neg[]={{0,1,4},{1,2,-2},{0,2,5}};
    assert(bellman(neg,3,d)&&d[2]==2&&!dijkstra(neg,3,e));
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-12.c -o semana-12
./semana-12
```

Resultado esperado: saída vazia e código zero.

## Extensões

Testar aresta negativa sem ciclo, vértice inalcançável e ciclo negativo desconexo. Comparar retornos com a API real, que usa -1 para ciclo negativo.

## Contrato adicional

Vértices devem estar em [0,V); somas intermediárias devem caber em int e distâncias finitas ser menores que INF. Dijkstra rejeita pesos negativos.
