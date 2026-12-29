# Aula 03 — Árvore binária de busca (BST)

[Percurso AED II](../README.md) · [Aula](../aulas/semana-03.md) · [Notas de aula](../notas-de-aula/semana-03.md) · [Estudo guiado](../estudos-guiados/semana-03.md) · [Laboratório](../laboratorios/semana-03.md) · [Atividades](../atividades/semana-03.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Objetivos

Manter propriedade de busca e remover nós.

## Sequência sugerida

1. Diagnóstico: Por que escolher o sucessor?
2. Exposição: A API BST existente insere, busca, percorre e destrói; não expõe remoção. O exemplo independente acrescenta remoção para fins didáticos. Chaves distintas: esquerda menor, direita maior. Com dois filhos, substitua pela menor chave da direita e remova esse sucessor.
3. Demonstração: Remover 20 com filhos 10 e 30, sendo 25 filho esquerdo de 30: sucessor 25 vira raiz.
4. Prática: Testar folha, um filho, dois filhos e chave ausente; comparar inserções crescentes e aleatórias.
5. Síntese: Operações O(h), pior O(n); altura esperada O(log n) sob inserção aleatória de chaves distintas.

## Diagrama

```mermaid
flowchart TD
 A[20] --> B[10]
 A --> C[30]
 C --> D[25]
```

## Ilustração

![Árvore binária de busca (BST): representação esquemática](../../assets/images/arvores/bst.svg)
