# Aula 04 — Árvores AVL

[Percurso AED II](../README.md) · [Aula](../aulas/semana-04.md) · [Notas de aula](../notas-de-aula/semana-04.md) · [Estudo guiado](../estudos-guiados/semana-04.md) · [Laboratório](../laboratorios/semana-04.md) · [Atividades](../atividades/semana-04.md)

Referência: [AVL](../../AVL.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Objetivos

Identificar rotações e verificar alturas.

## Sequência sugerida

1. Diagnóstico: Por que guardar a raiz retornada?
2. Exposição: Altura nula zero, folha um; fator = altura esquerda − direita. LL exige rotação direita, RR esquerda, LR esquerda e direita, RL direita e esquerda. O exemplo isola LL e verifica invariantes; a API existente implementa inserção e remoção completas.
3. Demonstração: 30 → esquerda 20 → esquerda 10; após rotação, 20 tem filhos 10 e 30.
4. Prática: Desenhar RR, LR e RL; testar sequências na API avl_inserir e avl_remover; verificar avl_esta_balanceada.
5. Síntese: Rotação Θ(1); AVL com alturas armazenadas tem operações O(log n). Verificador didático recalcula alturas e pode custar O(n²).

## Diagrama

```mermaid
flowchart TD
 A[30] --> B[20]
 B --> C[10]
 D[20] --> E[10]
 D --> F[30]
```

## Ilustração

![Árvores AVL: representação esquemática](../../assets/images/arvores/avl-rotacao.svg)
