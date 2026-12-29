# Laboratório 06 — Árvores B e B+

[Percurso AED II](../README.md) · [Aula](../aulas/semana-06.md) · [Notas de aula](../notas-de-aula/semana-06.md) · [Estudo guiado](../estudos-guiados/semana-06.md) · [Laboratório](../laboratorios/semana-06.md) · [Atividades](../atividades/semana-06.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Objetivo

Distinguir organização multivias e divisão de nós.

## Exemplo reproduzível

Salve como `semana-06.c`. Exemplo independente; pressupõe estruturas válidas e acíclicas, argumentos válidos e memória suficiente, salvo falhas testadas.

```c
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct { int k[3]; size_t n; } Folha;
int dividir(Folha cheia,Folha *e,int *meio,Folha *d) {
    if(cheia.n!=3 || !e || !meio || !d || e==d) return 0;
    if(!(cheia.k[0]<cheia.k[1]&&cheia.k[1]<cheia.k[2])) return 0;
    *e=(Folha){{cheia.k[0],0,0},1};
    *meio=cheia.k[1];
    *d=(Folha){{cheia.k[2],0,0},1};
    return 1;
}

int main(void) {
    Folha f={{10,20,30},3},e,d; int m;
    assert(dividir(f,&e,&m,&d));
    assert(e.n==1&&e.k[0]==10&&m==20&&d.n==1&&d.k[0]==30);
    f.n=2; assert(!dividir(f,&e,&m,&d));
    f=(Folha){{10,10,30},3};assert(!dividir(f,&e,&m,&d));
    f=(Folha){{30,20,10},3};assert(!dividir(f,&e,&m,&d));
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-06.c -o semana-06
./semana-06
```

Resultado esperado: saída vazia e código zero.

## Extensões

Simular divisão de raiz e propagação ao pai; desenhar B+ com folhas ligadas; comparar acessos a blocos.

## Entrega

Código, testes e análise de complexidade; preserve os módulos originais.

## Contrato adicional

As saídas devem ser válidas e não sobrepostas; as três chaves devem ser estritamente crescentes.
