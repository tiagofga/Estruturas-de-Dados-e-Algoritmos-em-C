# Notas de aula 08 — Listas duplas e circulares

[Percurso AED I](../README.md) · [Aula](../aulas/semana-08.md) · [Notas de aula](../notas-de-aula/semana-08.md) · [Estudo guiado](../estudos-guiados/semana-08.md) · [Laboratório](../laboratorios/semana-08.md) · [Atividades](../atividades/semana-08.md)

Referência: [ListasEncadeadas](../../ListasEncadeadas.md) · [Lista temática](../../exercicios/01-listas.md).

## Conceitos

Em lista dupla, se a.prox=b então b.ant=a. Em lista circular não vazia, o último aponta para o primeiro; percorrer até NULL não termina. O laboratório usa três nós automáticos para estudar ligações sem alocação. É um exemplo didático, não um novo módulo de lista circular.

## Ilustração

![Ligações duplas circulares](../../assets/images/listas/circular.svg)

## Pseudocódigo

```text
a.prox ← b; b.ant ← a
para remover b entre a e c: a.prox ← c; c.ant ← a
em lista circular: visite até retornar ao início
```

## Exemplo em C

```c
typedef struct No { int valor; struct No *ant, *prox; } No;
void ligar(No *a, No *b) { a->prox = b; b->ant = a; }
size_t contar_ciclo(const No *h) {
    if (!h) return 0;
    const No *p = h;
    size_t n = 0;
    do { ++n; p = p->prox; } while (p != h);
    return n;
}
```

## Rastreamento

10 ↔ 20 ↔ 30 ↔ 10; retirar 20 exige atualizar os dois sentidos entre 10 e 30.

## Complexidade

Religar nós conhecidos Θ(1); localizar nó ou percorrer ciclo Θ(n). contar_ciclo pressupõe ciclo válido contendo h.
