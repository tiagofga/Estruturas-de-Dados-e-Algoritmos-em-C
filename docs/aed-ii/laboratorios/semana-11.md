# Laboratório 11 — Ordenação topológica

[Percurso AED II](../README.md) · [Aula](../aulas/semana-11.md) · [Notas de aula](../notas-de-aula/semana-11.md) · [Estudo guiado](../estudos-guiados/semana-11.md) · [Laboratório](../laboratorios/semana-11.md) · [Atividades](../atividades/semana-11.md)

[Referência](../../Grafo.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivo

Validar algoritmos com testes.

## Exemplo reproduzível

Exemplo independente de dimensão fixa; pressupõe índices válidos, pesos de módulo até 100 e entradas pequenas (até 16 arestas), salvo casos testados. Salve como `semana-11.c`.

```c
#include <assert.h>
#include <stddef.h>

enum { V=4 };
size_t kahn(int g[V][V],size_t ordem[V]){
    size_t grau[V]={0},q[V],a=0,b=0,n=0;
    for(size_t u=0;u<V;++u)for(size_t v=0;v<V;++v)if(g[u][v])++grau[v];
    for(size_t v=0;v<V;++v)if(!grau[v])q[b++]=v;
    while(a<b){size_t u=q[a++];ordem[n++]=u;
        for(size_t v=0;v<V;++v)if(g[u][v]&&!--grau[v])q[b++]=v;}
    return n;
}

int main(void){
    int g[V][V]={{0}};size_t o[V];
    g[0][1]=g[0][2]=g[1][3]=g[2][3]=1;
    assert(kahn(g,o)==V&&o[0]==0&&o[3]==3);
    g[3][0]=1;assert(kahn(g,o)<V);
    g[3][0]=0;assert(kahn(g,o)==V);
    size_t pos[V];for(size_t i=0;i<V;++i)pos[o[i]]=i;
    for(size_t u=0;u<V;++u)for(size_t v=0;v<V;++v)if(g[u][v])assert(pos[u]<pos[v]);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-11.c -o semana-11
./semana-11
```

Resultado esperado: saída vazia e código zero.

## Extensões

Testar DAG desconexo, ciclo e ordens alternativas.

## Contrato adicional

A matriz representa grafo dirigido; ordem deve ter V posições. Retorno inferior a V indica ciclo.
