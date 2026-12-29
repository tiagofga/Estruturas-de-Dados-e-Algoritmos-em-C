# Notas de aula 12 — Dijkstra e Bellman-Ford

[Percurso AED II](../README.md) · [Aula](../aulas/semana-12.md) · [Notas de aula](../notas-de-aula/semana-12.md) · [Estudo guiado](../estudos-guiados/semana-12.md) · [Laboratório](../laboratorios/semana-12.md) · [Atividades](../atividades/semana-12.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Conceitos

Dijkstra exige pesos não negativos; Bellman-Ford aceita negativos e detecta ciclos negativos alcançáveis. O exemplo independente usa lista de arestas e pesos limitados a [-100,100], com INF=10000.

## Ilustração

![Dijkstra e Bellman-Ford](../../assets/images/grafos/caminhos-minimos.svg)

## Pseudocódigo

```text
Dijkstra: escolher menor distância não finalizada; relaxar saídas
Bellman-Ford: relaxar todas as arestas V−1 vezes; verificar nova melhora
```

## Exemplo em C

```c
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
```

## Rastreamento

0→1 custa 2; 1→2 custa 1; caminho indireto custa 3, contra 5 direto.

## Complexidade

Bellman-Ford O(VE); Dijkstra deste exemplo O(V²+VE), pois varre todas as arestas a cada seleção. Com lista e seleção linear O(V²+E).

## Contrato e validação

Os vértices devem estar em [0,V), as somas intermediárias devem caber em int e distâncias finitas devem ser menores que INF. O laboratório inclui pesos negativos sem ciclo e verifica a rejeição por Dijkstra.
