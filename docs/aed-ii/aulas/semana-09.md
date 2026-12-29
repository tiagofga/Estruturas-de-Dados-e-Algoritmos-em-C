# Aula 09 — Representações de grafos

[Percurso AED II](../README.md) · [Aula](../aulas/semana-09.md) · [Notas de aula](../notas-de-aula/semana-09.md) · [Estudo guiado](../estudos-guiados/semana-09.md) · [Laboratório](../laboratorios/semana-09.md) · [Atividades](../atividades/semana-09.md)

Referência: [GrafoListaAdjacencia](../../GrafoListaAdjacencia.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivos

Explicar invariantes, rastrear operações e justificar custos de Representações de grafos.

## Sequência sugerida

1. Diagnóstico: Quando uma matriz pode ser preferível?
2. Exposição: Matriz usa V² posições e consulta direta; lista guarda vizinhos e custa O(V+E). Em grafo direcionado, cada arco é armazenado uma vez; em não direcionado, normalmente duas. Os módulos reais aceitam pesos positivos; o exemplo representa arcos sem peso.
3. Demonstração: Arcos 0→1, 0→2, 1→2: linha 0 da matriz é 0,1,1,0; cadeia de 0 é 2→1.
4. Prática: Calcular memória teórica para V=1000 e E=2000; adaptar para pesos e arestas não direcionadas; testar vértice isolado.
5. Síntese: Matriz Θ(V²), consulta Θ(1); lista Θ(V+E), consulta O(1+grau de saída). O laboratório mantém ambas para comparação, não para economizar memória.

## Diagrama

```mermaid
flowchart TD
 A[0] --> B[1]
 A --> C[2]
 B --> C
 D[3 isolado]
```

## Ilustração

![Representações de grafos: Arcos 0→1, 0→2, 1→2: linha 0 da matriz é 0,1,1,0; cadeia de 0 é 2→1.](../../assets/images/grafos/representacoes.svg)
