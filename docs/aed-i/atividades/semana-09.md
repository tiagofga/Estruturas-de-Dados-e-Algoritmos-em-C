# Atividades 09 - Pilhas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-09.md) · [Notas de aula](../notas-de-aula/semana-09.md) · [Estudo guiado](../estudos-guiados/semana-09.md) · [Laboratório](../laboratorios/semana-09.md) · [Atividades](../atividades/semana-09.md)

Referência: [Pilha](../../Pilha.md) · [Lista temática](../../exercicios/02-pilhas-filas.md).

## Questões conceituais

1. Por que uma fila não resolve diretamente o problema?
2. O que caracteriza underflow?
3. Por que conferir a pilha ao final?

## Exercícios de implementação

1. Testar capacidade máxima com expressão de 64 pares aninhados.
2. Distinguir erro de capacidade de expressão inválida por enum.
3. Reimplementar com a API Pilha e comparar os contratos.

## Análise

Compare a representação com uma alternativa, justificando invariantes, tempo e espaço.

## Autoavaliação

Verifique casos-limite, correção, testes e documentação. Consulte os [critérios gerais](../../RoteiroAulas.md#criterios-de-avaliacao).

## Questões complementares

1. Rastreie push(4), push(9), pop, push(2), pop.
2. Explique por que top não deve alterar n.
3. Implemente top com indicador de sucesso.
4. Demonstre o invariante do validador de delimitadores.
5. Avalie 8 3 - 2 * em notação pós-fixa.
6. Diferencie erro sintático de pilha cheia.
