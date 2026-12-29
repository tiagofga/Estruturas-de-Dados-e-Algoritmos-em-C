# Notas de aula 07 — Listas simplesmente encadeadas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-07.md) · [Notas de aula](../notas-de-aula/semana-07.md) · [Estudo guiado](../estudos-guiados/semana-07.md) · [Laboratório](../laboratorios/semana-07.md) · [Atividades](../atividades/semana-07.md)

Referência: [ListasEncadeadas](../../ListasEncadeadas.md) · [Lista temática](../../exercicios/01-listas.md).

## Conceitos

Cada nó guarda valor e sucessor. O último aponta para NULL. O módulo existente é opaco e não guarda ponteiro de fim; inserir no fim exige percurso. O exemplo usa ponteiro para ponteiro para tratar início e meio uniformemente. Todos os nós removidos devem ter sido alocados dinamicamente.

## Ilustração

![Religação após remoção intermediária](../../assets/images/listas/encadeada.svg)

## Pseudocódigo

```text
ligação ← endereço do início
enquanto nó existe e valor difere: ligação ← endereço do próximo
se nó inexistente: falha
alvo ← nó; ligação ← sucessor; libere alvo
```

## Exemplo em C

```c
typedef struct No { int valor; struct No *prox; } No;
int inserir(No **h, int x) {
    No *p = malloc(sizeof *p);
    if (!p) return 0;
    p->valor = x; p->prox = *h; *h = p;
    return 1;
}
int remover(No **h, int x) {
    while (*h && (*h)->valor != x) h = &(*h)->prox;
    if (!*h) return 0;
    No *p = *h; *h = p->prox; free(p);
    return 1;
}
```

## Rastreamento

10 → 20 → 30 → NULL. Remover 20 faz 10 apontar para 30 antes de liberar 20.

## Complexidade

Busca e remoção por valor O(n); inserção no início Θ(1); espaço Θ(n).
