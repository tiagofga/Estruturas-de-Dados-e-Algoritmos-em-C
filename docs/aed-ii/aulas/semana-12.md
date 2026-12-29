# Aula 12 — Dijkstra e Bellman-Ford

[Percurso AED II](../README.md) · [Aula](../aulas/semana-12.md) · [Notas de aula](../notas-de-aula/semana-12.md) · [Estudo guiado](../estudos-guiados/semana-12.md) · [Laboratório](../laboratorios/semana-12.md) · [Atividades](../atividades/semana-12.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivos

Explicar contratos, rastrear operações e justificar complexidade.

## Sequência sugerida

1. Diagnóstico: Por que Dijkstra não aceita pesos negativos?
2. Exposição: Dijkstra exige pesos não negativos; Bellman-Ford aceita negativos e detecta ciclos negativos alcançáveis. O exemplo independente usa lista de arestas e pesos limitados a [-100,100], com INF=10000.
3. Demonstração: 0→1 custa 2; 1→2 custa 1; caminho indireto custa 3, contra 5 direto.
4. Prática: Testar aresta negativa sem ciclo, vértice inalcançável e ciclo negativo desconexo. Comparar retornos com a API real, que usa -1 para ciclo negativo.
5. Síntese: Bellman-Ford O(VE); Dijkstra deste exemplo O(V²+VE), pois varre todas as arestas a cada seleção. Com lista e seleção linear O(V²+E).

## Diagrama

```mermaid
flowchart TD
 A[0] -->|2| B[1]
 A -->|5| C[2]
 B -->|1| C
```

## Ilustração

![Dijkstra e Bellman-Ford](../../assets/images/grafos/caminhos-minimos.svg)
