# Aula 01 — Revisão de complexidade e recursão

[Percurso AED II](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [CustoComputacional](../../CustoComputacional.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Objetivos

Relacionar recorrências, altura e custo.

## Sequência sugerida

1. Diagnóstico: Por que profundidade não equivale ao total de chamadas?
2. Exposição: Dividir um problema em duas metades até folhas unitárias produz 2n−1 chamadas para n potência de dois. A profundidade é log₂ n, mas o número de chamadas é linear. Trabalho por nível determina o custo total; Merge Sort faz trabalho linear por nível.
3. Demonstração: Para n=4: uma chamada raiz, duas internas e quatro folhas.
4. Prática: Instrumentar profundidade máxima; comparar recorrências T(n)=T(n/2)+1 e T(n)=2T(n/2)+n.
5. Síntese: Tempo Θ(n), pilha O(log n) para n≥1; use entradas pequenas para evitar overflow.

## Diagrama

```mermaid
flowchart TD
 A[4] --> B[2]
 A --> C[2]
 B --> D[1]
 B --> E[1]
 C --> F[1]
 C --> G[1]
```

## Ilustração

![Revisão de complexidade e recursão: representação esquemática](../../assets/images/arvores/recorrencia.svg)
