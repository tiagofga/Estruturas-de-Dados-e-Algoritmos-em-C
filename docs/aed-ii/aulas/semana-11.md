# Aula 11 — Ordenação topológica

[Percurso AED II](../README.md) · [Aula](../aulas/semana-11.md) · [Notas de aula](../notas-de-aula/semana-11.md) · [Estudo guiado](../estudos-guiados/semana-11.md) · [Laboratório](../laboratorios/semana-11.md) · [Atividades](../atividades/semana-11.md)

[Referência](../../Grafo.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivos

Explicar contratos, rastrear operações e justificar complexidade.

## Sequência sugerida

1. Diagnóstico: Por que um ciclo impede ordenação?
2. Exposição: Kahn remove vértices de grau de entrada zero; se menos de V forem removidos, há ciclo. A ordem não é necessariamente única.
3. Demonstração: 0 precede 1 e 2; ambos precedem 3.
4. Prática: Testar DAG desconexo, ciclo e ordens alternativas.
5. Síntese: O(V²) com matriz; O(V+E) com lista; espaço auxiliar O(V).

## Diagrama

```mermaid
flowchart TD
 A[0] --> B[1]
 A --> C[2]
 B --> D[3]
 C --> D
```

## Ilustração

![Ordenação topológica](../../assets/images/grafos/topologica.svg)
