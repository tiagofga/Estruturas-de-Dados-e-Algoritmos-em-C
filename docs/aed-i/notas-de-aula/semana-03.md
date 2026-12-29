# Notas de aula 03 — Recursividade

[Percurso AED I](../README.md) · [Aula](../aulas/semana-03.md) · [Notas de aula](../notas-de-aula/semana-03.md) · [Estudo guiado](../estudos-guiados/semana-03.md) · [Laboratório](../laboratorios/semana-03.md) · [Atividades](../atividades/semana-03.md)

Referência: [Algoritmos](../../Algoritmos.md).

## Conceitos

Uma função recursiva deve progredir para um caso base. Cada chamada pode consumir um frame de pilha. A busca binária reduz o intervalo pela metade e exige vetor ordenado. Usar intervalo semiaberto evita subtração abaixo de zero.

## Ilustração

![Redução do intervalo recursivo](../../assets/images/fundamentos/recursao.svg)

## Pseudocódigo

```text
se lo = hi: retorne falso
m ← lo + (hi-lo)/2
se v[m] = x: retorne verdadeiro
se x < v[m]: busque [lo,m)
senão: busque [m+1,hi)
```

## Exemplo em C

```c
int busca(const int *v, size_t lo, size_t hi, int x) {
    if (lo == hi) return 0;
    size_t m = lo + (hi - lo) / 2;
    if (v[m] == x) return 1;
    if (x < v[m]) return busca(v, lo, m, x);
    return busca(v, m + 1, hi, x);
}
```

Contrato: 0 ≤ lo ≤ hi ≤ tamanho do vetor; vetor ordenado em ordem crescente.

## Rastreamento

Buscar 2 em [1,3,5,7]: intervalos [0,4), [0,2), [0,1), [1,1).

## Complexidade

Pior caso Θ(log n) para n≥2, espaço auxiliar O(log n) sem otimização de cauda.
