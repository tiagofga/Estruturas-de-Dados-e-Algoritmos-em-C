# Atividades 06 - Listas sequenciais

[Percurso AED I](../README.md) · [Aula](../aulas/semana-06.md) · [Notas de aula](../notas-de-aula/semana-06.md) · [Estudo guiado](../estudos-guiados/semana-06.md) · [Laboratório](../laboratorios/semana-06.md) · [Atividades](../atividades/semana-06.md)

Referência: [Lista](../../Lista.md) · [Lista temática](../../exercicios/01-listas.md).

## Questões conceituais

1. Por que tamanho não é capacidade?
2. Quantos deslocamentos ocorrem ao remover o primeiro elemento?
3. Por que a inserção no fim pode ser amortizada O(1)?

## Exercícios de implementação

1. Implementar inserção posicional com capacidade fixa e testar lista cheia.
2. Instrumentar deslocamentos para posições inicial, central e final.
3. Comparar com lista dinâmica do repositório, incluindo crescimento e falha de alocação.

## Análise

Compare a representação com uma alternativa, justificando invariantes, tempo e espaço.

## Autoavaliação

Verifique casos-limite, correção, testes e documentação. Consulte os [critérios gerais](../../RoteiroAulas.md#criterios-de-avaliacao).

## Questões complementares

1. Rastreie inserção de 15 em [10,20,30,40].
2. Prove que deslocar em ordem crescente pode corromper a inserção.
3. Implemente remoção com validação de índice.
4. Conte cópias em nove inserções com capacidade inicial 1.
5. Teste falha de crescimento e preservação do estado.
