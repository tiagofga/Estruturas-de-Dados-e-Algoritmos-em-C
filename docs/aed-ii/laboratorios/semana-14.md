# Laboratório 14 — Union-Find, Kruskal e Prim

[Percurso AED II](../README.md) · [Aula](../aulas/semana-14.md) · [Notas de aula](../notas-de-aula/semana-14.md) · [Estudo guiado](../estudos-guiados/semana-14.md) · [Laboratório](../laboratorios/semana-14.md) · [Atividades](../atividades/semana-14.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivo

Validar algoritmos com testes.

## Exemplo reproduzível

Exemplo independente de dimensão fixa; pressupõe índices válidos, pesos de módulo até 100 e entradas pequenas (até 16 arestas), salvo casos testados. Salve como `semana-14.c`.

```c
#include <assert.h>
#include <stddef.h>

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

int main(void){
    A a[]={{0,1,1},{1,2,2},{2,3,3},{0,3,9}};
    int g[V][V]={{0}};
    for(size_t i=0;i<4;++i)g[a[i].u][a[i].v]=g[a[i].v][a[i].u]=a[i].w;
    assert(kruskal(a,4)==6&&prim(g)==6);
    assert(kruskal(a,1)==-1);
    int vazio[V][V]={{0}};assert(prim(vazio)==-1);
    A empate[]={{0,1,1},{1,2,1},{2,3,1},{3,0,1}};int ge[V][V]={{0}};
    for(size_t i=0;i<4;++i)ge[empate[i].u][empate[i].v]=ge[empate[i].v][empate[i].u]=1;
    assert(kruskal(empate,4)==3&&prim(ge)==3);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-14.c -o semana-14
./semana-14
```

Resultado esperado: saída vazia e código zero.

## Extensões

Substituir ordenação por algoritmo O(E log E); testar empates e grafos desconexos.

## Contrato adicional

Grafo não dirigido, pesos estritamente positivos menores que INF e soma representável em int; -1 indica desconexão.
