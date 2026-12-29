# Notas de aula 11 - Métodos de busca

[Percurso AED I](../README.md) · [Aula](../aulas/semana-11.md) · [Notas de aula](../notas-de-aula/semana-11.md) · [Estudo guiado](../estudos-guiados/semana-11.md) · [Laboratório](../laboratorios/semana-11.md) · [Atividades](../atividades/semana-11.md)

Referência: [MetodosBusca](../../MetodosBusca.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Conceitos

A busca linear não exige ordenação. A binária mantém um intervalo semiaberto de candidatos em vetor crescente. Salto, interpolação e exponencial são alternativas documentadas no módulo; interpolação depende da distribuição das chaves.

## Ilustração

![Métodos de busca: sequência de estados](../../assets/images/busca/binaria.svg)

## Pseudocódigo

```text
linear: percorra até encontrar x ou esgotar vetor
binária: enquanto lo < hi, compare com meio; descarte metade incompatível
```

## Exemplo em C

```c
int linear(const int *v, size_t n, int x, size_t *c) {
    *c = 0;
    for (size_t i = 0; i < n; ++i) {
        ++*c; if (v[i] == x) return 1;
    }
    return 0;
}
int binaria(const int *v, size_t n, int x, size_t *c) {
    size_t lo = 0, hi = n; *c = 0;
    while (lo < hi) {
        size_t m = lo + (hi-lo)/2; ++*c;
        if (v[m] == x) return 1;
        if (v[m] < x) lo = m+1; else hi = m;
    }
    return 0;
}
```

## Rastreamento

Buscar 15: comparar 9, 13, 15. Uma comparação de chave significa uma visita ao elemento, não cada operador relacional.

## Complexidade

Linear: pior Θ(n); binária: pior Θ(log n), espaço Θ(1). Ordenar previamente tem custo próprio.

## Problema de busca

Dada uma sequência de n elementos e uma chave x, a busca determina se x pertence à sequência e, conforme o contrato, devolve uma posição correspondente. A presença de duplicatas exige distinguir qualquer ocorrência, primeira ocorrência e última ocorrência. Um indicador de sucesso separado do índice evita confundir posição zero com ausência.

A busca linear não exige ordenação. A busca binária exige uma sequência ordenada segundo o mesmo critério utilizado nas comparações e acesso eficiente ao elemento central.

## Busca linear

```c
#include <stddef.h>
int linear(const int *v, size_t n, int x, size_t *pos) {
    for (size_t i = 0; i < n; ++i) {
        if (v[i] == x) {
            *pos = i;
            return 1;
        }
    }
    return 0;
}
```

Contrato: v designa n elementos legíveis (pode ser NULL se n=0); pos designa um objeto modificável independente da entrada. Em sucesso, devolve a primeira ocorrência; em falha, não altera pos.

Invariante: antes de examinar i, nenhuma posição anterior contém x. A inicialização é trivial, pois o prefixo é vazio. Uma comparação negativa preserva o invariante. Ao terminar sem sucesso, todo o vetor foi examinado.

Para n>0, o melhor caso exige uma comparação e o pior n. Se a chave estiver presente e sua primeira ocorrência for uniformemente distribuída, a esperança é (n+1)/2. Se a probabilidade de ausência for p, a esperança é p*n+(1-p)*(n+1)/2 sob essa distribuição condicional.

## Busca binária iterativa

```c
int binaria(const int *v, size_t n, int x, size_t *pos) {
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t m = lo + (hi - lo) / 2;
        if (v[m] == x) {
            *pos = m;
            return 1;
        }
        if (v[m] < x) lo = m + 1;
        else hi = m;
    }
    return 0;
}
```

O intervalo semiaberto [lo,hi) contém todas as posições ainda candidatas. Calcular m pela diferença evita overflow de lo+hi. Se v[m]<x, a ordenação exclui todas as posições até m; se v[m]>x, exclui m e as posteriores. O comprimento hi-lo diminui estritamente, garantindo terminação. Em caso de intervalo vazio, nenhuma ocorrência é possível.

### Rastreamento resolvido

Buscar 15 em [1,3,5,7,9,11,13,15]:

| Intervalo | Meio | Valor | Decisão |
| --- | --- | --- | --- |
| [0,8) | 4 | 9 | lo=5 |
| [5,8) | 6 | 13 | lo=7 |
| [7,8) | 7 | 15 | Encontrado |

São três inspeções. Para buscar 14, a última inspeção reduz hi a 7 e o intervalo fica vazio. Uma inspeção pode executar mais de uma comparação relacional em C.

## Primeira ocorrência e limites

Para encontrar a primeira posição cujo valor é maior ou igual a x, use a variante lower bound:

```c
size_t limite_inferior(const int *v, size_t n, int x) {
    size_t lo = 0, hi = n;
    while (lo < hi) {
        size_t m = lo + (hi - lo) / 2;
        if (v[m] < x) lo = m + 1;
        else hi = m;
    }
    return lo;
}
```

O resultado pode ser n. Para verificar presença, teste i<n antes de acessar v[i]. Em [2,4,4,4,9], o limite inferior de 4 é 1; de 5 é 4; de 10 é 5. O limite superior utiliza <= na condição de descarte. A diferença entre limites superior e inferior fornece a multiplicidade.

## Análise e decisão de engenharia

| Método | Melhor caso (n>0) | Pior caso | Espaço auxiliar |
| --- | --- | --- | --- |
| Linear | Θ(1) | Θ(n) | Θ(1) |
| Binária iterativa | Θ(1) | Θ(log n) | Θ(1) |
| Binária recursiva | Θ(1) | Θ(log n) | O(log n) |

A cada iteração binária, o intervalo restante possui no máximo floor(n/2) elementos. Para n>=1, o número máximo de inspeções é floor(log2(n))+1. A ordenação prévia tem custo: para uma única consulta em dados não ordenados, busca linear pode ser preferível. Para q consultas sobre dados estáticos, compare O(qn) com O(n log n + q log n), assumindo ordenação eficiente por comparações. Atualizações frequentes podem modificar essa escolha.

Em listas simplesmente encadeadas, localizar o meio não custa Θ(1); portanto, a vantagem logarítmica de tempo da busca binária sobre vetor não se transfere automaticamente.

## Referências complementares

- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.
