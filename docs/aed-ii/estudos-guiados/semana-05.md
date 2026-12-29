# Estudo guiado 05 — Árvores rubro-negras

[Percurso AED II](../README.md) · [Aula](../aulas/semana-05.md) · [Notas de aula](../notas-de-aula/semana-05.md) · [Estudo guiado](../estudos-guiados/semana-05.md) · [Laboratório](../laboratorios/semana-05.md) · [Atividades](../atividades/semana-05.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Preparação

Verificar invariantes de cores e altura negra. Leia as notas e a referência.

## Questões orientadoras

1. Por que a altura negra limita a altura total?
2. Quais invariantes e pré-condições são necessários?
3. Como altura e número de nós afetam o custo?

## Verificação

Não há vermelhos consecutivos, então o caminho mais longo tem no máximo aproximadamente o dobro da altura negra.

Verificação de cores Θ(n) no pior caso, pilha O(h). Operações de uma rubro-negra completa O(log n). O verificador não testa ordenação BST.

## Aplicação

Raiz 20 preta com filhos 10 e 30 vermelhos é válida; tornar apenas 10 preto quebra igualdade de altura negra. Adicionar verificação BST com limites; simular inserção com tio vermelho e tio preto; testar vermelho consecutivo.
