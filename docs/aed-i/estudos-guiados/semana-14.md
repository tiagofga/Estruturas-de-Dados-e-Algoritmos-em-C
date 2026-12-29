# Estudo guiado 14 - Quick Sort

[Percurso AED I](../README.md) · [Aula](../aulas/semana-14.md) · [Notas de aula](../notas-de-aula/semana-14.md) · [Estudo guiado](../estudos-guiados/semana-14.md) · [Laboratório](../laboratorios/semana-14.md) · [Atividades](../atividades/semana-14.md)

Referência: [MetodosOrdenacao](../../MetodosOrdenacao.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Preparação

Rastrear partição em três vias e limitar profundidade recursiva. Leia as notas e a referência.

## Questões orientadoras

1. Por que não avançar i após trocar com gt?
2. Por que recorrer no lado menor?
3. Mediana de três garante tempo n log n?

## Verificação

Responda antes de consultar a síntese: Elemento recebido ainda não foi classificado; lado menor tem no máximo metade; não.

## Aplicação

Com pivô 3, [3,1,3,2,3,4] termina a partição com regiões [1,2], [3,3,3], [4] (ordem interna pode variar). Justifique: Melhor Θ(n) para todos iguais; médio O(n log n) sob distribuição usual; pior O(n²); pilha O(log n).

## Questões complementares

1. Rastreie a partição de [3,1,3,5,2].
2. Demonstre os quatro invariantes da partição.
3. Explique por que i não avança no ramo maior.
4. Resolva as recorrências balanceada e degenerada.
5. Prove o limite de profundidade com recursão na menor região.
6. Compare pivô central, aleatório e mediana de três.
7. Instrumente partições em entradas com todas as chaves iguais.
