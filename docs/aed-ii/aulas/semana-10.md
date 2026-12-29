# Aula 10 — BFS e DFS

[Percurso AED II](../README.md) · [Aula](../aulas/semana-10.md) · [Notas de aula](../notas-de-aula/semana-10.md) · [Estudo guiado](../estudos-guiados/semana-10.md) · [Laboratório](../laboratorios/semana-10.md) · [Atividades](../atividades/semana-10.md)

Referência: [Grafo](../../Grafo.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivos

Explicar invariantes, rastrear operações e justificar custos de BFS e DFS.

## Sequência sugerida

1. Diagnóstico: Por que marcar na inserção na fila, e não na retirada?
2. Exposição: BFS usa fila e encontra distâncias mínimas em número de arestas; DFS explora ramos recursivamente. Marcar na entrada evita ciclos. Uma origem visita apenas vértices alcançáveis; em grafo não direcionado, repetir a partir de não visitados identifica componentes. Em direcionado isso não identifica necessariamente componentes fortemente conexas.
3. Demonstração: Com vizinhos em ordem crescente: BFS 0,1,2,3; DFS 0,1,3,2; vértice 4 isolado.
4. Prática: Registrar predecessores na BFS; reconstruir caminho mínimo; comparar percursos na lista de adjacência; testar componentes não direcionadas.
5. Síntese: Matriz: O(V²) no pior caso; lista: O(V+E). Fila, marcações e pilha recursiva O(V).

## Diagrama

```mermaid
flowchart TD
 A[0] --> B[1]
 A --> C[2]
 B --> D[3]
 C --> D
 D --> A
 E[4 isolado]
```

## Ilustração

![BFS e DFS: Com vizinhos em ordem crescente: BFS 0,1,2,3; DFS 0,1,3,2; vértice 4 isolado.](../../assets/images/grafos/percursos.svg)
