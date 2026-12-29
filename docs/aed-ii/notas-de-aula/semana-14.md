# Notas de aula 14 — Union-Find, Kruskal e Prim

[Percurso AED II](../README.md) · [Aula](../aulas/semana-14.md) · [Notas de aula](../notas-de-aula/semana-14.md) · [Estudo guiado](../estudos-guiados/semana-14.md) · [Laboratório](../laboratorios/semana-14.md) · [Atividades](../atividades/semana-14.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Conceitos

Kruskal escolhe arestas crescentes sem ciclos via DSU; Prim expande uma árvore pela aresta mínima do corte. Grafo não direcionado conexo tem AGM com V−1 arestas. Exemplo usa pesos positivos e matriz simétrica.

## Ilustração

![Union-Find, Kruskal e Prim](../../assets/images/grafos/agm.svg)

## Pseudocódigo

```text
Kruskal: ordenar arestas; unir componentes distintas
Prim: selecionar menor chave externa; atualizar vizinhos
```

## Exemplo em C

```c
enum { V=4, INF=10000 };
typedef struct {size_t u,v;int w;} A;
size_t raiz(size_t p[V],size_t u){while(p[u]!=u){p[u]=p[p[u]];u=p[u];}return u;}
int kruskal(A *a,size_t n){
    size_t p[V],tam[V],cont=0;int total=0;
    for(size_t i=0;i<V;++i){p[i]=i;tam[i]=1;}
    for(size_t i=1;i<n;++i){A x=a[i];size_t j=i;while(j&&a[j-1].w>x.w){a[j]=a[j-1];--j;}a[j]=x;}
    for(size_t i=0;i<n;++i){size_t u=raiz(p,a[i].u),v=raiz(p,a[i].v);
        if(u==v)continue;
        if(tam[u]<tam[v]){size_t t=u;u=v;v=t;}
        p[v]=u;tam[u]+=tam[v];total+=a[i].w;++cont;}
    return cont==V-1?total:-1;
}
int prim(int g[V][V]){
    int chave[V],visto[V]={0},total=0;
    for(size_t i=0;i<V;++i)chave[i]=INF;
    chave[0]=0;
    for(size_t k=0;k<V;++k){size_t u=V;
        for(size_t i=0;i<V;++i)if(!visto[i]&&(u==V||chave[i]<chave[u]))u=i;
        if(u==V||chave[u]==INF)return -1;
        visto[u]=1;total+=chave[u];
        for(size_t v=0;v<V;++v)if(!visto[v]&&g[u][v]>0&&g[u][v]<chave[v])chave[v]=g[u][v];}
    return total;
}
```

## Rastreamento

Arestas de pesos 1,2,3 conectam quatro vértices com custo 6; peso 9 é descartado.

## Complexidade

DSU O(α(V)) amortizado; Kruskal usual O(E log E), exemplo O(E²) por Insertion Sort; Prim matriz O(V²).

## Contrato e validação

O exemplo exige pesos estritamente positivos menores que INF, vértices válidos e soma representável em int. O retorno -1 indica desconexão. O laboratório compara os custos de Prim e Kruskal também em caso de empate; as árvores não precisam ser idênticas.
