# Aula 05 — Árvores rubro-negras

[Percurso AED II](../README.md) · [Aula](../aulas/semana-05.md) · [Notas de aula](../notas-de-aula/semana-05.md) · [Estudo guiado](../estudos-guiados/semana-05.md) · [Laboratório](../laboratorios/semana-05.md) · [Atividades](../atividades/semana-05.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Objetivos

Verificar invariantes de cores e altura negra.

## Sequência sugerida

1. Diagnóstico: Por que a altura negra limita a altura total?
2. Exposição: Raiz e folhas nulas pretas; vermelho não tem filho vermelho; caminhos de cada nó até folhas nulas têm mesma altura negra. Inserção vermelha pode exigir recoloração e rotações. O laboratório é verificador, não implementação de inserção ou remoção.
3. Demonstração: Raiz 20 preta com filhos 10 e 30 vermelhos é válida; tornar apenas 10 preto quebra igualdade de altura negra.
4. Prática: Adicionar verificação BST com limites; simular inserção com tio vermelho e tio preto; testar vermelho consecutivo.
5. Síntese: Verificação de cores Θ(n) no pior caso, pilha O(h). Operações de uma rubro-negra completa O(log n). O verificador não testa ordenação BST.

## Diagrama

```mermaid
flowchart TD
 A[20 preto] --> B[10 vermelho]
 A --> C[30 vermelho]
```

## Ilustração

![Árvores rubro-negras: representação esquemática](../../assets/images/arvores/rubro-negra.svg)
