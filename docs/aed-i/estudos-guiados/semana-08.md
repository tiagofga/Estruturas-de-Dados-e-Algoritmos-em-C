# Estudo guiado 08 - Listas duplas e circulares

[Percurso AED I](../README.md) · [Aula](../aulas/semana-08.md) · [Notas de aula](../notas-de-aula/semana-08.md) · [Estudo guiado](../estudos-guiados/semana-08.md) · [Laboratório](../laboratorios/semana-08.md) · [Atividades](../atividades/semana-08.md)

Referência: [ListasEncadeadas](../../ListasEncadeadas.md) · [Lista temática](../../exercicios/01-listas.md).

## Preparação

Leia as notas e a referência. Verificar reciprocidade de ligações e condição de término circular.

## Questões orientadoras

1. Qual a invariante entre ant e prox?
2. Por que NULL não serve de parada circular?
3. Remover por valor é sempre O(1)?

## Verificação

Responda antes de consultar a síntese: Os enlaces são recíprocos. Um ciclo válido retorna à origem. Localizar o valor pode exigir Θ(n).

## Aplicação

Rastreie manualmente: 10 ↔ 20 ↔ 30 ↔ 10; retirar 20 exige atualizar os dois sentidos entre 10 e 30. Justifique os custos: Religar nós conhecidos Θ(1); localizar nó ou percorrer ciclo Θ(n). contar_ciclo pressupõe ciclo válido contendo h.

## Questões complementares

1. Desenhe remoção central em lista dupla.
2. Mostre estados circulares com zero, um e dois nós.
3. Implemente inserção antes de nó conhecido.
4. Valide percurso circular com limite de visitas.
5. Projete lista dupla circular com sentinela.
