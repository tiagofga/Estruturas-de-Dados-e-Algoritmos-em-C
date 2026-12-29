# Aula 14 — Union-Find, Kruskal e Prim

[Percurso AED II](../README.md) · [Aula](../aulas/semana-14.md) · [Notas de aula](../notas-de-aula/semana-14.md) · [Estudo guiado](../estudos-guiados/semana-14.md) · [Laboratório](../laboratorios/semana-14.md) · [Atividades](../atividades/semana-14.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivos

Explicar contratos, rastrear operações e justificar complexidade.

## Sequência sugerida

1. Diagnóstico: Por que a menor aresta pode ser rejeitada por Kruskal?
2. Exposição: Kruskal escolhe arestas crescentes sem ciclos via DSU; Prim expande uma árvore pela aresta mínima do corte. Grafo não direcionado conexo tem AGM com V−1 arestas. Exemplo usa pesos positivos e matriz simétrica.
3. Demonstração: Arestas de pesos 1,2,3 conectam quatro vértices com custo 6; peso 9 é descartado.
4. Prática: Substituir ordenação por algoritmo O(E log E); testar empates e grafos desconexos.
5. Síntese: DSU O(α(V)) amortizado; Kruskal usual O(E log E), exemplo O(E²) por Insertion Sort; Prim matriz O(V²).

## Diagrama

```mermaid
flowchart TD
 A[0] ---|1| B[1]
 B ---|2| C[2]
 C ---|3| D[3]
```

## Ilustração

![Union-Find, Kruskal e Prim](../../assets/images/grafos/agm.svg)
