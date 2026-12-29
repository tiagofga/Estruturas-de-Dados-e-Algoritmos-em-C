# Atividades 04 — TAD e encapsulamento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-04.md) · [Notas de aula](../notas-de-aula/semana-04.md) · [Estudo guiado](../estudos-guiados/semana-04.md) · [Laboratório](../laboratorios/semana-04.md) · [Atividades](../atividades/semana-04.md)

Referência: [TAD](../../TAD.md).

## Questões conceituais

1. O cliente pode usar sizeof(Contador) com tipo incompleto?
2. Qual a diferença entre contrato e representação?
3. Por que incrementar retorna status?

## Exercícios de implementação

1. Mover typedef e protótipos para contador.h.
2. Mover struct e funções para contador.c; compilar cliente separado.
3. Testar dois contadores independentes e documentar propriedade.

## Questão de análise

Explique o custo do exemplo e indique as hipóteses necessárias. Compare com uma alternativa.

## Critérios de autoavaliação

Verifique correção, casos-limite, testes, clareza e justificativa de complexidade. Consulte os [critérios gerais](../../RoteiroAulas.md#criterios-de-avaliacao).

## Questões complementares

1. Especifique pré e pós-condições para incrementar.
2. Demonstre preservação do invariante no limite.
3. Compare duas representações de uma pilha.
4. Explique por que um tipo incompleto impede acesso a campos.
5. Projete testes de caixa-preta para criação, operação e destruição.
