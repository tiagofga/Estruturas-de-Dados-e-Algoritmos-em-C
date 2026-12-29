# Estudo guiado 04 — Árvores AVL

[Percurso AED II](../README.md) · [Aula](../aulas/semana-04.md) · [Notas de aula](../notas-de-aula/semana-04.md) · [Estudo guiado](../estudos-guiados/semana-04.md) · [Laboratório](../laboratorios/semana-04.md) · [Atividades](../atividades/semana-04.md)

Referência: [AVL](../../AVL.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Preparação

Identificar rotações e verificar alturas. Leia as notas e a referência.

## Questões orientadoras

1. Por que guardar a raiz retornada?
2. Quais invariantes e pré-condições são necessários?
3. Como altura e número de nós afetam o custo?

## Verificação

Rotações podem alterar a raiz da subárvore.

Rotação Θ(1); AVL com alturas armazenadas tem operações O(log n). Verificador didático recalcula alturas e pode custar O(n²).

## Aplicação

30 → esquerda 20 → esquerda 10; após rotação, 20 tem filhos 10 e 30. Desenhar RR, LR e RL; testar sequências na API avl_inserir e avl_remover; verificar avl_esta_balanceada.
