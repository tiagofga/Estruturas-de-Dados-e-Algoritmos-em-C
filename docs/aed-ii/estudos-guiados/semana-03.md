# Estudo guiado 03 — Árvore binária de busca (BST)

[Percurso AED II](../README.md) · [Aula](../aulas/semana-03.md) · [Notas de aula](../notas-de-aula/semana-03.md) · [Estudo guiado](../estudos-guiados/semana-03.md) · [Laboratório](../laboratorios/semana-03.md) · [Atividades](../atividades/semana-03.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Preparação

Manter propriedade de busca e remover nós. Leia as notas e a referência.

## Questões orientadoras

1. Por que escolher o sucessor?
2. Quais invariantes e pré-condições são necessários?
3. Como altura e número de nós afetam o custo?

## Verificação

É a menor chave maior que a removida, preservando a propriedade BST.

Operações O(h), pior O(n); altura esperada O(log n) sob inserção aleatória de chaves distintas.

## Aplicação

Remover 20 com filhos 10 e 30, sendo 25 filho esquerdo de 30: sucessor 25 vira raiz. Testar folha, um filho, dois filhos e chave ausente; comparar inserções crescentes e aleatórias.
