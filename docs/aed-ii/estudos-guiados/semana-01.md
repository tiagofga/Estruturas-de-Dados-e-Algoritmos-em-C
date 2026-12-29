# Estudo guiado 01 — Revisão de complexidade e recursão

[Percurso AED II](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [CustoComputacional](../../CustoComputacional.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Preparação

Relacionar recorrências, altura e custo. Leia as notas e a referência.

## Questões orientadoras

1. Por que profundidade não equivale ao total de chamadas?
2. Quais invariantes e pré-condições são necessários?
3. Como altura e número de nós afetam o custo?

## Verificação

A profundidade mede um caminho; o total inclui todos os ramos.

Tempo Θ(n), pilha O(log n) para n≥1; use entradas pequenas para evitar overflow.

## Aplicação

Para n=4: uma chamada raiz, duas internas e quatro folhas. Instrumentar profundidade máxima; comparar recorrências T(n)=T(n/2)+1 e T(n)=2T(n/2)+n.
