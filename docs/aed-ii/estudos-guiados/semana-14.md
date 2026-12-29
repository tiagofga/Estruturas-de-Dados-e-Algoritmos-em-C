# Estudo guiado 14 — Union-Find, Kruskal e Prim

[Percurso AED II](../README.md) · [Aula](../aulas/semana-14.md) · [Notas de aula](../notas-de-aula/semana-14.md) · [Estudo guiado](../estudos-guiados/semana-14.md) · [Laboratório](../laboratorios/semana-14.md) · [Atividades](../atividades/semana-14.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Preparação

Leia as notas e a referência.

## Questões orientadoras

1. Por que a menor aresta pode ser rejeitada por Kruskal?
2. Quais pré-condições são necessárias?
3. Qual o custo temporal e espacial?

## Síntese

Se os extremos já estão conectados, ela criaria ciclo. DSU O(α(V)) amortizado; Kruskal usual O(E log E), exemplo O(E²) por Insertion Sort; Prim matriz O(V²).

## Aplicação

Arestas de pesos 1,2,3 conectam quatro vértices com custo 6; peso 9 é descartado. Substituir ordenação por algoritmo O(E log E); testar empates e grafos desconexos.
