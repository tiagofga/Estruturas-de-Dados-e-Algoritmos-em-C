# Estudo guiado 07 - Listas simplesmente encadeadas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-07.md) · [Notas de aula](../notas-de-aula/semana-07.md) · [Estudo guiado](../estudos-guiados/semana-07.md) · [Laboratório](../laboratorios/semana-07.md) · [Atividades](../atividades/semana-07.md)

Referência: [ListasEncadeadas](../../ListasEncadeadas.md) · [Lista temática](../../exercicios/01-listas.md).

## Preparação

Leia as notas e a referência. Atualizar ligações sem perder nós; remover primeira ocorrência com segurança.

## Questões orientadoras

1. Por que guardar o sucessor antes de free?
2. Qual a vantagem do ponteiro para ponteiro?
3. Qual o custo de inserir no fim sem ponteiro de cauda?

## Verificação

Responda antes de consultar a síntese: Após free o nó não pode ser acessado. A ligação modificada pode ser a cabeça ou o campo prox. O custo é Θ(n).

## Aplicação

Rastreie manualmente: 10 → 20 → 30 → NULL. Remover 20 faz 10 apontar para 30 antes de liberar 20. Justifique os custos: Busca e remoção por valor O(n); inserção no início Θ(1); espaço Θ(n).

## Questões complementares

1. Rastreie a remoção de 20 em 10,20,30.
2. Explique o tipo No **.
3. Implemente inserção com tratamento de falha.
4. Implemente destruição sem uso após free.
5. Demonstre o invariante do laço de busca.
