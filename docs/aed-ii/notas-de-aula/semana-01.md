# Notas de aula 01 — Revisão de complexidade e recursão

[Percurso AED II](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [CustoComputacional](../../CustoComputacional.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Conceitos

Dividir um problema em duas metades até folhas unitárias produz 2n−1 chamadas para n potência de dois. A profundidade é log₂ n, mas o número de chamadas é linear. Trabalho por nível determina o custo total; Merge Sort faz trabalho linear por nível.

## Ilustração

![Revisão de complexidade e recursão: representação esquemática](../../assets/images/arvores/recorrencia.svg)

## Pseudocódigo

```text
se n <= 1: retorne 1
retorne 1 + contar(n/2) + contar(n-n/2)
```

## Exemplo em C

```c
size_t contar(size_t n) {
    if(n<=1) return 1;
    return 1+contar(n/2)+contar(n-n/2);
}
```

## Rastreamento

Para n=4: uma chamada raiz, duas internas e quatro folhas.

## Complexidade

Tempo Θ(n), pilha O(log n) para n≥1; use entradas pequenas para evitar overflow.
