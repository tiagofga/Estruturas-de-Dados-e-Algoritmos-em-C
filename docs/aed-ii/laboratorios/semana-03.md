# Laboratório 03 — Árvore binária de busca (BST)

[Percurso AED II](../README.md) · [Aula](../aulas/semana-03.md) · [Notas de aula](../notas-de-aula/semana-03.md) · [Estudo guiado](../estudos-guiados/semana-03.md) · [Laboratório](../laboratorios/semana-03.md) · [Atividades](../atividades/semana-03.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Objetivo

Manter propriedade de busca e remover nós.

## Exemplo reproduzível

Salve como `semana-03.c`. Exemplo independente; pressupõe estruturas válidas e acíclicas, argumentos válidos e memória suficiente, salvo falhas testadas.

```c
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct No { int x; struct No *e,*d; } No;
int inserir(No **p,int x) {
    while(*p) {
        if((*p)->x==x) return 0;
        p=x<(*p)->x?&(*p)->e:&(*p)->d;
    }
    No *q=malloc(sizeof *q);
    if(!q) return 0;
    *q=(No){x,NULL,NULL}; *p=q; return 1;
}
int buscar(const No *p,int x) {
    while(p && p->x!=x) p=x<p->x?p->e:p->d;
    return p!=NULL;
}
No *remover(No *p,int x) {
    if(!p) return NULL;
    if(x<p->x) p->e=remover(p->e,x);
    else if(x>p->x) p->d=remover(p->d,x);
    else {
        if(!p->e || !p->d) {
            No *q=p->e?p->e:p->d; free(p); return q;
        }
        No *q=p->d; while(q->e) q=q->e;
        p->x=q->x; p->d=remover(p->d,q->x);
    }
    return p;
}
void destruir(No *p) {
    if(p) { destruir(p->e); destruir(p->d); free(p); }
}

int main(void) {
    No *r=NULL;
    assert(inserir(&r,20)&&inserir(&r,10)&&inserir(&r,30)&&inserir(&r,25));
    assert(!inserir(&r,20));
    r=remover(r,20);
    assert(r->x==25 && !buscar(r,20) && buscar(r,10)&&buscar(r,30));
    r=remover(r,10); r=remover(r,25);
    assert(r->x==30); destruir(r);
    No *vazio=NULL;assert(remover(vazio,1)==NULL&&!buscar(vazio,1));destruir(vazio);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-03.c -o semana-03
./semana-03
```

Resultado esperado: saída vazia e código zero.

## Extensões

Testar folha, um filho, dois filhos e chave ausente; comparar inserções crescentes e aleatórias.

## Entrega

Código, testes e análise de complexidade; preserve os módulos originais.

## Contrato adicional

A árvore deve satisfazer a ordem estrita de BST; inserir exige endereço válido da raiz.
