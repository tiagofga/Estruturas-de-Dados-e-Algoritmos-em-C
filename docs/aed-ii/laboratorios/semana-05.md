# Laboratório 05 — Árvores rubro-negras

[Percurso AED II](../README.md) · [Aula](../aulas/semana-05.md) · [Notas de aula](../notas-de-aula/semana-05.md) · [Estudo guiado](../estudos-guiados/semana-05.md) · [Laboratório](../laboratorios/semana-05.md) · [Atividades](../atividades/semana-05.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Objetivo

Verificar invariantes de cores e altura negra.

## Exemplo reproduzível

Salve como `semana-05.c`. Exemplo independente; pressupõe estruturas válidas e acíclicas, argumentos válidos e memória suficiente, salvo falhas testadas.

```c
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct No { int x,vermelho; struct No *e,*d; } No;
int negra(const No *p) {
    if(!p) return 1;
    if(p->vermelho!=0 && p->vermelho!=1) return -1;
    if(p->vermelho && ((p->e&&p->e->vermelho)||(p->d&&p->d->vermelho))) return -1;
    int a=negra(p->e),b=negra(p->d);
    if(a<0||b<0||a!=b) return -1;
    return a+!p->vermelho;
}
int ordem(const No *p,const No *lo,const No *hi) {
    if(!p) return 1;
    if((lo&&p->x<=lo->x)||(hi&&p->x>=hi->x)) return 0;
    return ordem(p->e,lo,p)&&ordem(p->d,p,hi);
}
int valida(const No *p) { return (!p||!p->vermelho)&&negra(p)>0&&ordem(p,NULL,NULL); }

int main(void) {
    No a={10,1,NULL,NULL}, b={30,1,NULL,NULL}, r={20,0,&a,&b};
    assert(valida(&r));
    a.vermelho=0; assert(!valida(&r));
    a.vermelho=1; r.vermelho=1; assert(!valida(&r));
    assert(valida(NULL));
    r.vermelho=0;a.x=40;assert(!valida(&r));a.x=10;assert(valida(&r));
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-05.c -o semana-05
./semana-05
```

Resultado esperado: saída vazia e código zero.

## Extensões

Adicionar verificação BST com limites; simular inserção com tio vermelho e tio preto; testar vermelho consecutivo.

## Entrega

Código, testes e análise de complexidade; preserve os módulos originais.

## Contrato adicional

A validação exige árvore finita e acíclica; verifica ordem estrita, cores e altura negra.
