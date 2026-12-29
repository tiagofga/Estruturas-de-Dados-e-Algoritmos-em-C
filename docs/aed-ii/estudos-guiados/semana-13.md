# Estudo guiado 13 — Floyd-Warshall

[Percurso AED II](../README.md) · [Aula](../aulas/semana-13.md) · [Notas de aula](../notas-de-aula/semana-13.md) · [Estudo guiado](../estudos-guiados/semana-13.md) · [Laboratório](../laboratorios/semana-13.md) · [Atividades](../atividades/semana-13.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Preparação

Leia as notas e a referência.

## Questões orientadoras

1. Por que k deve ser o laço externo?
2. Quais pré-condições são necessárias?
3. Qual o custo temporal e espacial?

## Síntese

Preserva a recorrência por conjunto de intermediários permitidos. O(V³), matriz O(V²), espaço auxiliar O(1) na versão in-place. Exemplo limitado a pesos de módulo até 100.

## Aplicação

d[0][2] passa de 5 para 3 usando intermediário 1. Adicionar matriz de próximos vértices para reconstrução; testar pesos negativos sem ciclos.
