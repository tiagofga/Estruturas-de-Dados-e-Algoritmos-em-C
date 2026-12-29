# Estudo guiado 11 — Ordenação topológica

[Percurso AED II](../README.md) · [Aula](../aulas/semana-11.md) · [Notas de aula](../notas-de-aula/semana-11.md) · [Estudo guiado](../estudos-guiados/semana-11.md) · [Laboratório](../laboratorios/semana-11.md) · [Atividades](../atividades/semana-11.md)

[Referência](../../Grafo.md) · [Exercícios](../../exercicios/05-grafos.md).

## Preparação

Leia as notas e a referência.

## Questões orientadoras

1. Por que um ciclo impede ordenação?
2. Quais pré-condições são necessárias?
3. Qual o custo temporal e espacial?

## Síntese

Nenhum vértice do ciclo pode preceder todos os seus predecessores. O(V²) com matriz; O(V+E) com lista; espaço auxiliar O(V).

## Aplicação

0 precede 1 e 2; ambos precedem 3. Testar DAG desconexo, ciclo e ordens alternativas.
