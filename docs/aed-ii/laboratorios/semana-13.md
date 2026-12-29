# Laboratório 13 — Floyd-Warshall

[Percurso AED II](../README.md) · [Aula](../aulas/semana-13.md) · [Notas de aula](../notas-de-aula/semana-13.md) · [Estudo guiado](../estudos-guiados/semana-13.md) · [Laboratório](../laboratorios/semana-13.md) · [Atividades](../atividades/semana-13.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivo

Validar algoritmos com testes.

## Exemplo reproduzível

Exemplo independente de dimensão fixa; pressupõe índices válidos, pesos de módulo até 100 e entradas pequenas (até 16 arestas), salvo casos testados. Salve como `semana-13.c`.

```c
#include <assert.h>
#include <stddef.h>

enum { V=3, INF=10000 };
int floyd(int d[V][V]){
    for(size_t k=0;k<V;++k)for(size_t i=0;i<V;++i)for(size_t j=0;j<V;++j)
        if(d[i][k]!=INF&&d[k][j]!=INF&&d[i][k]+d[k][j]<d[i][j])
            d[i][j]=d[i][k]+d[k][j];
    for(size_t i=0;i<V;++i)if(d[i][i]<0)return 0;
    return 1;
}

int main(void){
    int d[V][V]={{0,2,5},{INF,0,1},{INF,INF,0}};
    assert(floyd(d)&&d[0][2]==3&&d[2][0]==INF);
    int c[V][V]={{0,-2,INF},{1,0,INF},{INF,INF,0}};
    assert(!floyd(c));
    int neg[V][V]={{0,4,5},{INF,0,-2},{INF,INF,0}};
    assert(floyd(neg)&&neg[0][2]==2);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-13.c -o semana-13
./semana-13
```

Resultado esperado: saída vazia e código zero.

## Extensões

Adicionar matriz de próximos vértices para reconstrução; testar pesos negativos sem ciclos.

## Contrato adicional

INF representa ausência de caminho; somas intermediárias devem caber em int e distâncias finitas ser menores que INF.
