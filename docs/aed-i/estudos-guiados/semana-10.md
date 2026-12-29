# Estudo guiado 10 — Filas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-10.md) · [Notas de aula](../notas-de-aula/semana-10.md) · [Estudo guiado](../estudos-guiados/semana-10.md) · [Laboratório](../laboratorios/semana-10.md) · [Atividades](../atividades/semana-10.md)

Referência: [Fila](../../Fila.md) · [Lista temática](../../exercicios/02-pilhas-filas.md).

## Preparação

Leia as notas e a referência. Manter índices circulares e distinguir fila cheia de vazia.

## Questões orientadoras

1. Como distinguir cheio de vazio quando inicio=fim?
2. Por que usar módulo?
3. Qual a diferença entre ordem física e lógica?

## Verificação

Responda antes de consultar a síntese: Usar tamanho. O módulo retorna o índice ao início. A ordem lógica começa em inicio e pode atravessar o fim físico.

## Aplicação

Rastreie manualmente: Enfileirar 10,20,30; remover 10; inserir 40 na posição física 0. Ordem lógica: 20,30,40. Justifique os custos: Enfileirar e desenfileirar Θ(1); armazenamento Θ(capacidade).
