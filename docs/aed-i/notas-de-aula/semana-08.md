# Notas de aula 08 - Listas duplas e circulares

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

## Encadeamento duplo

Cada nó possui predecessor e sucessor. Em lista linear, cabeça tem ant=NULL e cauda tem prox=NULL. Se a->prox=b, então b->ant=a. A relação inversa também vale.

```c
typedef struct NoD {
    int valor;
    struct NoD *ant, *prox;
} NoD;
```

## Remoção de nó conhecido

```c
#include <stdlib.h>
/* x pertence à lista linear válida e foi alocado dinamicamente. */
void remover(NoD **inicio, NoD **fim, NoD *x) {
    if (x->ant) x->ant->prox = x->prox;
    else *inicio = x->prox;
    if (x->prox) x->prox->ant = x->ant;
    else *fim = x->ant;
    free(x);
}
```

Remover 20 de [10,20,30] exige ligar 10 a 30 e 30 a 10 antes de liberar 20. Em lista unitária, ambas as extremidades tornam-se NULL. O contrato pressupõe ponteiros de controle válidos e pertencimento do nó.

## Circularidade

Em lista circular não vazia, o sucessor da cauda é a cabeça. Na versão dupla, o predecessor da cabeça é a cauda. Um nó único aponta para si mesmo. O percurso termina ao retornar ao início, não ao encontrar NULL.

```c
if (inicio) {
    NoD *p = inicio;
    do {
        /* processar p->valor */
        p = p->prox;
    } while (p != inicio);
}
```

Uma sentinela é um nó de controle que não integra a sequência lógica. Em lista dupla circular com sentinela s, o estado vazio satisfaz s->prox=s e s->ant=s. Inserir entre vizinhos requer quatro atualizações de elos. Remover exige religar os vizinhos, sem remover a sentinela.

## Análise e validação

Religar nó conhecido custa Θ(1); localizar nó custa O(n). O armazenamento é Θ(n), com um ponteiro adicional por nó em relação à lista simples. Listas circulares servem a escalonamento round-robin; listas duplas permitem navegação bidirecional.

Verifique reciprocidade, tamanho e extremidades. Para ciclo de tamanho n, percorra exatamente n nós, rejeitando retorno prematuro e verificando retorno ao início. Teste transições vazio, unitário e múltiplos nós. O laboratório com nós automáticos não deve chamar free nesses nós.

## Referências complementares

- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.
- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
