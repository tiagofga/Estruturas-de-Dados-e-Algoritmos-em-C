# Estudo guiado 13 - Merge Sort

[Percurso AED I](../README.md) · [Aula](../aulas/semana-13.md) · [Notas de aula](../notas-de-aula/semana-13.md) · [Estudo guiado](../estudos-guiados/semana-13.md) · [Laboratório](../laboratorios/semana-13.md) · [Atividades](../atividades/semana-13.md)

Referência: [MetodosOrdenacao](../../MetodosOrdenacao.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Preparação

Implementar intercalação estável e preservar vetor em falha de alocação. Leia as notas e a referência.

## Questões orientadoras

1. Por que escolher esquerda em empate?
2. Por que alocar antes da recursão?
3. Qual a recorrência?

## Verificação

Responda antes de consultar a síntese: Preserva ordem relativa; falha deixa entrada intacta; T(n)=2T(n/2)+Θ(n) para potências de dois.

## Aplicação

[4,1,3,2] divide em [4,1] e [3,2], ordena [1,4] e [2,3], intercala [1,2,3,4]. Alocador deve retornar memória liberável por free. Justifique: Θ(n log n) para ordenação concluída, buffer Θ(n), pilha O(log n).

## Questões complementares

1. Rastreie a árvore de divisão de [4,1,3,2,5].
2. Intercale [1,4,7] e [2,3,8] contando comparações.
3. Demonstre o invariante da intercalação.
4. Resolva a recorrência para n potência de dois.
5. Teste estabilidade com registros identificados.
6. Implemente alocação única do buffer com falha injetável.
7. Compare Merge Sort em vetor e lista encadeada.
