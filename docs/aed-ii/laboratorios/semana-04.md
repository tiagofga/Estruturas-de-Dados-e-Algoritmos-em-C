# Laboratório 04 — Árvores AVL

[Percurso AED II](../README.md) · [Aula](../aulas/semana-04.md) · [Notas de aula](../notas-de-aula/semana-04.md) · [Estudo guiado](../estudos-guiados/semana-04.md) · [Laboratório](../laboratorios/semana-04.md) · [Atividades](../atividades/semana-04.md)

Referência: [AVL](../../AVL.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Objetivo

Identificar rotações e verificar alturas.

## Exemplo reproduzível

Salve como `semana-04.c`. Exemplo independente; pressupõe estruturas válidas e acíclicas, argumentos válidos e memória suficiente, salvo falhas testadas.

```c
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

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

int main(void) {
    No a={10,NULL,NULL}, b={20,&a,NULL}, c={30,&b,NULL};
    assert(!balanceada(&c));
    No *r=direita(&c);
    assert(r==&b && r->e==&a && r->d==&c);
    assert(balanceada(r)&&altura(r)==2);
    assert(balanceada(NULL)&&altura(NULL)==0);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-04.c -o semana-04
./semana-04
```

Resultado esperado: saída vazia e código zero.

## Extensões

Desenhar RR, LR e RL; testar sequências na API avl_inserir e avl_remover; verificar avl_esta_balanceada.

## Entrega

Código, testes e análise de complexidade; preserve os módulos originais.

## Contrato adicional

A rotação exige filho esquerdo válido e custa O(1); a verificação recalcula alturas, com limite superior O(n²).
