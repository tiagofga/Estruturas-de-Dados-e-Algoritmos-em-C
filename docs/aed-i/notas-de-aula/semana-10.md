# Notas de aula 10 — Filas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-10.md) · [Notas de aula](../notas-de-aula/semana-10.md) · [Estudo guiado](../estudos-guiados/semana-10.md) · [Laboratório](../laboratorios/semana-10.md) · [Atividades](../atividades/semana-10.md)

Referência: [Fila](../../Fila.md) · [Lista temática](../../exercicios/02-pilhas-filas.md).

## Conceitos

FIFO preserva a ordem de chegada. O módulo usa array circular de capacidade fixa. inicio indica a próxima remoção; fim a próxima inserção; tamanho distingue cheio e vazio mesmo quando os índices coincidem. O exemplo usa capacidade três e armazenamento embutido.

## Ilustração

![Ordem física e lógica do buffer circular](../../assets/images/filas/fifo.svg)

## Pseudocódigo

```text
enfileirar: se cheio, falha; escreva em fim; fim ← (fim+1) mod capacidade; tamanho++
desenfileirar: se vazio, falha; leia inicio; avance inicio circularmente; tamanho--
```

## Exemplo em C

```c
enum { CAP = 3 };
typedef struct { int v[CAP]; size_t ini, fim, n; } Fila;
int entrar(Fila *f, int x) {
    if (f->n == CAP) return 0;
    f->v[f->fim] = x;
    f->fim = (f->fim + 1) % CAP; ++f->n;
    return 1;
}
int sair(Fila *f, int *x) {
    if (!f->n || !x) return 0;
    *x = f->v[f->ini];
    f->ini = (f->ini + 1) % CAP; --f->n;
    return 1;
}
```

## Rastreamento

Enfileirar 10,20,30; remover 10; inserir 40 na posição física 0. Ordem lógica: 20,30,40.

## Complexidade

Enfileirar e desenfileirar Θ(1); armazenamento Θ(capacidade).
