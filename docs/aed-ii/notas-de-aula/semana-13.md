# Notas de aula 13 — Floyd-Warshall

[Percurso AED II](../README.md) · [Aula](../aulas/semana-13.md) · [Notas de aula](../notas-de-aula/semana-13.md) · [Estudo guiado](../estudos-guiados/semana-13.md) · [Laboratório](../laboratorios/semana-13.md) · [Atividades](../atividades/semana-13.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Conceitos

Programação dinâmica: após etapa k, caminhos podem usar intermediários até k. Diagonal negativa indica ciclo negativo. INF distingue ausência de caminho; não somar INF.

## Ilustração

![Floyd-Warshall](../../assets/images/grafos/floyd.svg)

## Pseudocódigo

```text
para k, i, j: se ambos trechos finitos, minimizar d[i][j] com d[i][k]+d[k][j]
```

## Exemplo em C

```c
enum { V=3, INF=10000 };
int floyd(int d[V][V]){
    for(size_t k=0;k<V;++k)for(size_t i=0;i<V;++i)for(size_t j=0;j<V;++j)
        if(d[i][k]!=INF&&d[k][j]!=INF&&d[i][k]+d[k][j]<d[i][j])
            d[i][j]=d[i][k]+d[k][j];
    for(size_t i=0;i<V;++i)if(d[i][i]<0)return 0;
    return 1;
}
```

## Rastreamento

d[0][2] passa de 5 para 3 usando intermediário 1.

## Complexidade

O(V³), matriz O(V²), espaço auxiliar O(1) na versão in-place. Exemplo limitado a pesos de módulo até 100.

## Contrato e validação

A diagonal deve representar distância inicial zero, salvo laços negativos. As somas intermediárias devem caber em int e distâncias finitas ser menores que INF. O laboratório inclui aresta negativa sem ciclo.
