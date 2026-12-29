# Laboratório 09 — Representações de grafos

[Percurso AED II](../README.md) · [Aula](../aulas/semana-09.md) · [Notas de aula](../notas-de-aula/semana-09.md) · [Estudo guiado](../estudos-guiados/semana-09.md) · [Laboratório](../laboratorios/semana-09.md) · [Atividades](../atividades/semana-09.md)

Referência: [GrafoListaAdjacencia](../../GrafoListaAdjacencia.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivo

Validar operações e invariantes com testes.

## Exemplo reproduzível

Exemplo independente com argumentos válidos, salvo casos testados. Salve como `semana-09.c`.

```c
#include <assert.h>
#include <stddef.h>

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

int main(void){
    Grafo g;iniciar(&g);
    assert(adicionar(&g,0,1)&&adicionar(&g,0,2)&&adicionar(&g,1,2));
    assert(adicionar(&g,0,1)&&g.n==3);
    assert(!adicionar(&g,V,0));
    for(size_t u=0;u<V;++u)for(size_t v=0;v<V;++v)
        assert(g.matriz[u][v]==lista_tem(&g,u,v));
    assert(!lista_tem(&g,2,0));
    for(size_t u=0;u<V;++u)for(size_t v=0;v<V;++v)if(g.n<E)assert(adicionar(&g,u,v));
    assert(g.n==E);
    for(size_t u=0;u<V;++u)for(size_t v=0;v<V;++v)assert(g.matriz[u][v]==lista_tem(&g,u,v));
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-09.c -o semana-09
./semana-09
```

Resultado esperado: saída vazia e código zero.

## Extensões

Calcular memória teórica para V=1000 e E=2000; adaptar para pesos e arestas não direcionadas; testar vértice isolado.

## Entrega

Código, testes e análise de complexidade.

## Contrato adicional

O grafo deve estar inicializado; a capacidade de arestas é fixa.
