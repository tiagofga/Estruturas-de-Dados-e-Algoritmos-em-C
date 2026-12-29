# Estudo guiado 12 - Ordenação quadrática

[Percurso AED I](../README.md) · [Aula](../aulas/semana-12.md) · [Notas de aula](../notas-de-aula/semana-12.md) · [Estudo guiado](../estudos-guiados/semana-12.md) · [Laboratório](../laboratorios/semana-12.md) · [Atividades](../atividades/semana-12.md)

Referência: [MetodosOrdenacao](../../MetodosOrdenacao.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Preparação

Comparar trocas, deslocamentos, estabilidade e adaptatividade. Leia as notas e a referência.

## Questões orientadoras

1. Qual algoritmo faz sempre n(n−1)/2 comparações?
2. Como testar estabilidade?
3. Qual favorece dados quase ordenados?

## Verificação

Responda antes de consultar a síntese: Selection; usar registros com chave e identidade; Insertion ou Bubble otimizado.

## Aplicação

Insertion em [3,1,2]: [1,3,2] → [1,2,3]. Selection em [2a,2b,1] troca 1 com 2a, invertendo iguais. Justifique: Pior Θ(n²) nos três; melhor Θ(n) para Bubble otimizado e Insertion, Θ(n²) para Selection; espaço Θ(1).

## Questões complementares

1. Rastreie os três algoritmos em [5,2,4,1].
2. Demonstre o invariante do prefixo do Selection Sort.
3. Mostre um contraexemplo de estabilidade do Selection Sort.
4. Conte inversões e deslocamentos do Insertion Sort.
5. Instrumente comparações e escritas separadamente.
6. Teste estabilidade com registros de chave e identificador.
7. Compare resultados em entradas ordenadas, inversas e quase ordenadas.
