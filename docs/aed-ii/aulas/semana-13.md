# Aula 13 — Floyd-Warshall

[Percurso AED II](../README.md) · [Aula](../aulas/semana-13.md) · [Notas de aula](../notas-de-aula/semana-13.md) · [Estudo guiado](../estudos-guiados/semana-13.md) · [Laboratório](../laboratorios/semana-13.md) · [Atividades](../atividades/semana-13.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivos

Explicar contratos, rastrear operações e justificar complexidade.

## Sequência sugerida

1. Diagnóstico: Por que k deve ser o laço externo?
2. Exposição: Programação dinâmica: após etapa k, caminhos podem usar intermediários até k. Diagonal negativa indica ciclo negativo. INF distingue ausência de caminho; não somar INF.
3. Demonstração: d[0][2] passa de 5 para 3 usando intermediário 1.
4. Prática: Adicionar matriz de próximos vértices para reconstrução; testar pesos negativos sem ciclos.
5. Síntese: O(V³), matriz O(V²), espaço auxiliar O(1) na versão in-place. Exemplo limitado a pesos de módulo até 100.

## Diagrama

```mermaid
flowchart TD
 A[Distância 5] --> B[Intermediário 1]
 B --> C[Distância 3]
```

## Ilustração

![Floyd-Warshall](../../assets/images/grafos/floyd.svg)
