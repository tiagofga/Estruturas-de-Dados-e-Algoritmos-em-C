# Laboratório 10 — BFS e DFS

[Percurso AED II](../README.md) · [Aula](../aulas/semana-10.md) · [Notas de aula](../notas-de-aula/semana-10.md) · [Estudo guiado](../estudos-guiados/semana-10.md) · [Laboratório](../laboratorios/semana-10.md) · [Atividades](../atividades/semana-10.md)

Referência: [Grafo](../../Grafo.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivo

Validar operações e invariantes com testes.

## Exemplo reproduzível

Exemplo independente com argumentos válidos, salvo casos testados. Salve como `semana-10.c`.

```c
#include <assert.h>
#include <stddef.h>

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

int main(void){
    Matriz g={{0}};
    g[0][1]=g[0][2]=g[1][3]=g[2][3]=g[3][0]=1;
    int d[V],visto[V]={0};size_t ordem[V],n=0;
    bfs(g,0,d);assert(d[0]==0&&d[1]==1&&d[2]==1&&d[3]==2&&d[4]==-1);
    dfs(g,0,visto,ordem,&n);
    assert(n==4&&ordem[0]==0&&ordem[1]==1&&ordem[2]==3&&ordem[3]==2);
    assert(!visto[4]);
    bfs(g,V,d);for(size_t i=0;i<V;++i)assert(d[i]==-1);
    size_t antes=n;dfs(g,V,visto,ordem,&n);assert(n==antes);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-10.c -o semana-10
./semana-10
```

Resultado esperado: saída vazia e código zero.

## Extensões

Registrar predecessores na BFS; reconstruir caminho mínimo; comparar percursos na lista de adjacência; testar componentes não direcionadas.

## Entrega

Código, testes e análise de complexidade.

## Contrato adicional

Os vetores de saída devem ter V posições; DFS exige estado inicial consistente.
