# Notas de aula 04 — Árvores AVL

[Percurso AED II](../README.md) · [Aula](../aulas/semana-04.md) · [Notas de aula](../notas-de-aula/semana-04.md) · [Estudo guiado](../estudos-guiados/semana-04.md) · [Laboratório](../laboratorios/semana-04.md) · [Atividades](../atividades/semana-04.md)

Referência: [AVL](../../AVL.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Conceitos

Altura nula zero, folha um; fator = altura esquerda − direita. LL exige rotação direita, RR esquerda, LR esquerda e direita, RL direita e esquerda. O exemplo isola LL e verifica invariantes; a API existente implementa inserção e remoção completas.

## Ilustração

![Árvores AVL: representação esquemática](../../assets/images/arvores/avl-rotacao.svg)

## Pseudocódigo

```text
y ← x.esquerda
x.esquerda ← y.direita
y.direita ← x
se alturas forem armazenadas: atualizar altura de x e y
retornar y
```

## Exemplo em C

```c
typedef struct No { int x; struct No *e,*d; } No;
int altura(const No *p) {
    if(!p) return 0;
    int a=altura(p->e),b=altura(p->d);
    return 1+(a>b?a:b);
}
int balanceada(const No *p) {
    if(!p) return 1;
    int f=altura(p->e)-altura(p->d);
    return f>=-1&&f<=1&&balanceada(p->e)&&balanceada(p->d);
}
No *direita(No *x) {
    No *y=x->e; x->e=y->d; y->d=x; return y;
}
```

## Rastreamento

30 → esquerda 20 → esquerda 10; após rotação, 20 tem filhos 10 e 30.

## Complexidade

Rotação Θ(1); AVL com alturas armazenadas tem operações O(log n). O verificador didático recalcula alturas e tem limite superior O(n²); não armazena alturas nos nós. A rotação exige filho esquerdo válido.
