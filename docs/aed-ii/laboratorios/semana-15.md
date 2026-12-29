# Laboratório 15 — Integração e revisão

[Percurso AED II](../README.md) · [Aula](../aulas/semana-15.md) · [Notas de aula](../notas-de-aula/semana-15.md) · [Estudo guiado](../estudos-guiados/semana-15.md) · [Laboratório](../laboratorios/semana-15.md) · [Atividades](../atividades/semana-15.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivo

Validar algoritmos com testes.

## Exemplo reproduzível

Exemplo independente de dimensão fixa; pressupõe índices válidos, pesos de módulo até 100 e entradas pequenas (até 16 arestas), salvo casos testados. Salve como `semana-15.c`.

```c
#include <assert.h>
#include <stddef.h>

enum { V=3, INF=10000 };
int menor_rota(int g[V][V]){
    int d[V][V];
    for(size_t i=0;i<V;++i)for(size_t j=0;j<V;++j)d[i][j]=i==j?0:g[i][j]?g[i][j]:INF;
    for(size_t k=0;k<V;++k)for(size_t i=0;i<V;++i)for(size_t j=0;j<V;++j)
        if(d[i][k]!=INF&&d[k][j]!=INF&&d[i][k]+d[k][j]<d[i][j])d[i][j]=d[i][k]+d[k][j];
    return d[0][2];
}

int main(void){
    int g[V][V]={{0,2,5},{2,0,1},{5,1,0}};
    assert(menor_rota(g)==3);
    g[0][1]=g[1][0]=g[0][2]=g[2][0]=0;
    assert(menor_rota(g)==INF);
    g[0][2]=g[2][0]=7;assert(menor_rota(g)==7);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-15.c -o semana-15
./semana-15
```

Resultado esperado: saída vazia e código zero.

## Extensões

Implementar projeto integrador com módulos existentes, testes e relatório.

[Projeto integrador](../projeto-integrador.md) · [Simulado público](../simulados/revisao.md).

## Contrato adicional

Pesos positivos; zero indica ausência de aresta. Somas devem caber em int e distâncias finitas ser menores que INF. Não trata ciclos negativos.
