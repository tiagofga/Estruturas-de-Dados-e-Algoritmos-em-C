# Notas de aula 05 — Análise de algoritmos e complexidade

[Percurso AED I](../README.md) · [Aula](../aulas/semana-05.md) · [Notas de aula](../notas-de-aula/semana-05.md) · [Estudo guiado](../estudos-guiados/semana-05.md) · [Laboratório](../laboratorios/semana-05.md) · [Atividades](../atividades/semana-05.md)

Referência: [CustoComputacional](../../CustoComputacional.md).

## Conceitos

O fornece limite superior assintótico, Ω inferior e Θ limite justo. Melhor, médio e pior caso são propriedades distintas da notação. Contagem de operações é independente de tempo de relógio; benchmarks complementam a análise.

## Ilustração

![Contagem de pares](../../assets/images/fundamentos/complexidade.svg)

## Pseudocódigo

```text
c ← 0
para i de 0 até n-1:
  para j de i+1 até n-1: c ← c+1
retorne c
```

## Exemplo em C

```c
size_t pares(size_t n) {
    size_t c = 0;
    for (size_t i = 0; i < n; ++i)
        for (size_t j = i + 1; j < n; ++j) ++c;
    return c;
}
```

Usar n pequeno, com n(n−1)/2 representável em size_t; a função é instrumento didático, não rotina para entradas arbitrárias.

## Rastreamento

n=4: 3+2+1+0=6; n=8: 28. A soma é n(n−1)/2.

## Complexidade

Tempo Θ(n²), espaço auxiliar Θ(1).
