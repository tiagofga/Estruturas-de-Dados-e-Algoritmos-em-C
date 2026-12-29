# Estudo guiado 07 — Heap e fila de prioridade

[Percurso AED II](../README.md) · [Aula](../aulas/semana-07.md) · [Notas de aula](../notas-de-aula/semana-07.md) · [Estudo guiado](../estudos-guiados/semana-07.md) · [Laboratório](../laboratorios/semana-07.md) · [Atividades](../atividades/semana-07.md)

Referência: [Heap](../../Heap.md) · [Exercícios](../../exercicios/03-hash-heap.md).

## Preparação

Leia as notas e a referência.

## Questões orientadoras

1. Por que um heap não é necessariamente um vetor ordenado?
2. Quais invariantes devem ser preservadas?
3. Qual o custo no pior caso?

## Síntese

A relação de ordem é apenas entre pais e filhos. Consulta O(1), subida/descida O(log n), construção O(n), Heap Sort O(n log n) e espaço auxiliar O(1). O exemplo usa capacidade fixa; o módulo real é dinâmico.

## Aplicação

Inserir 70 em [40,10] gera [70,10,40]; extrair 70 restaura [40,10]. Testar capacidade máxima, duplicatas e negativos; comparar heap_construir com inserções sucessivas no módulo real.
