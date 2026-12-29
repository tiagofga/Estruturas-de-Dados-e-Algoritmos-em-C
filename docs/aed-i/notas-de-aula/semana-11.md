# Notas de aula 11 — Métodos de busca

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
