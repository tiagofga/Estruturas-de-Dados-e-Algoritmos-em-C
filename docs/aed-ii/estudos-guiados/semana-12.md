# Estudo guiado 12 — Dijkstra e Bellman-Ford

[Percurso AED II](../README.md) · [Aula](../aulas/semana-12.md) · [Notas de aula](../notas-de-aula/semana-12.md) · [Estudo guiado](../estudos-guiados/semana-12.md) · [Laboratório](../laboratorios/semana-12.md) · [Atividades](../atividades/semana-12.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Preparação

Leia as notas e a referência.

## Questões orientadoras

1. Por que Dijkstra não aceita pesos negativos?
2. Quais pré-condições são necessárias?
3. Qual o custo temporal e espacial?

## Síntese

Uma distância finalizada poderia melhorar posteriormente. Bellman-Ford O(VE); Dijkstra deste exemplo O(V²+VE), pois varre todas as arestas a cada seleção. Com lista e seleção linear O(V²+E).

## Aplicação

0→1 custa 2; 1→2 custa 1; caminho indireto custa 3, contra 5 direto. Testar aresta negativa sem ciclo, vértice inalcançável e ciclo negativo desconexo. Comparar retornos com a API real, que usa -1 para ciclo negativo.
