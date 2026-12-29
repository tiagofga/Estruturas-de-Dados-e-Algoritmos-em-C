# Estudo guiado 09 — Representações de grafos

[Percurso AED II](../README.md) · [Aula](../aulas/semana-09.md) · [Notas de aula](../notas-de-aula/semana-09.md) · [Estudo guiado](../estudos-guiados/semana-09.md) · [Laboratório](../laboratorios/semana-09.md) · [Atividades](../atividades/semana-09.md)

Referência: [GrafoListaAdjacencia](../../GrafoListaAdjacencia.md) · [Exercícios](../../exercicios/05-grafos.md).

## Preparação

Leia as notas e a referência.

## Questões orientadoras

1. Quando uma matriz pode ser preferível?
2. Quais invariantes devem ser preservadas?
3. Qual o custo no pior caso?

## Síntese

Grafos densos ou muitas consultas diretas de existência de aresta. Matriz Θ(V²), consulta Θ(1); lista Θ(V+E), consulta O(1+grau de saída). O laboratório mantém ambas para comparação, não para economizar memória.

## Aplicação

Arcos 0→1, 0→2, 1→2: linha 0 da matriz é 0,1,1,0; cadeia de 0 é 2→1. Calcular memória teórica para V=1000 e E=2000; adaptar para pesos e arestas não direcionadas; testar vértice isolado.
