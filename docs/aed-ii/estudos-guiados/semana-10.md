# Estudo guiado 10 — BFS e DFS

[Percurso AED II](../README.md) · [Aula](../aulas/semana-10.md) · [Notas de aula](../notas-de-aula/semana-10.md) · [Estudo guiado](../estudos-guiados/semana-10.md) · [Laboratório](../laboratorios/semana-10.md) · [Atividades](../atividades/semana-10.md)

Referência: [Grafo](../../Grafo.md) · [Exercícios](../../exercicios/05-grafos.md).

## Preparação

Leia as notas e a referência.

## Questões orientadoras

1. Por que marcar na inserção na fila, e não na retirada?
2. Quais invariantes devem ser preservadas?
3. Qual o custo no pior caso?

## Síntese

Impede enfileirar o mesmo vértice várias vezes e garante capacidade V. Matriz: O(V²) no pior caso; lista: O(V+E). Fila, marcações e pilha recursiva O(V).

## Aplicação

Com vizinhos em ordem crescente: BFS 0,1,2,3; DFS 0,1,3,2; vértice 4 isolado. Registrar predecessores na BFS; reconstruir caminho mínimo; comparar percursos na lista de adjacência; testar componentes não direcionadas.
