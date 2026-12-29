# Estudo guiado 09 - Pilhas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-09.md) · [Notas de aula](../notas-de-aula/semana-09.md) · [Estudo guiado](../estudos-guiados/semana-09.md) · [Laboratório](../laboratorios/semana-09.md) · [Atividades](../atividades/semana-09.md)

Referência: [Pilha](../../Pilha.md) · [Lista temática](../../exercicios/02-pilhas-filas.md).

## Preparação

Leia as notas e a referência. Aplicar LIFO e detectar expressões com delimitadores inválidos.

## Questões orientadoras

1. Por que uma fila não resolve diretamente o problema?
2. O que caracteriza underflow?
3. Por que conferir a pilha ao final?

## Verificação

Responda antes de consultar a síntese: É preciso fechar a abertura mais recente. Underflow é tentar remover de pilha vazia. Aberturas restantes indicam expressão incompleta.

## Aplicação

Rastreie manualmente: ([ ]) sem espaços relevantes: empilha (, empilha [, desempilha [, desempilha (. Justifique os custos: Tempo O(n), espaço auxiliar Θ(1) para limite fixo; versão sem limite fixo usa O(n).

## Questões complementares

1. Rastreie push(4), push(9), pop, push(2), pop.
2. Explique por que top não deve alterar n.
3. Implemente top com indicador de sucesso.
4. Demonstre o invariante do validador de delimitadores.
5. Avalie 8 3 - 2 * em notação pós-fixa.
6. Diferencie erro sintático de pilha cheia.
