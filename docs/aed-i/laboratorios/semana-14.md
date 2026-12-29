# Laboratório 14 — Quick Sort

[Percurso AED I](../README.md) · [Aula](../aulas/semana-14.md) · [Notas de aula](../notas-de-aula/semana-14.md) · [Estudo guiado](../estudos-guiados/semana-14.md) · [Laboratório](../laboratorios/semana-14.md) · [Atividades](../atividades/semana-14.md)

Referência: [MetodosOrdenacao](../../MetodosOrdenacao.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Objetivo

Rastrear partição em três vias e limitar profundidade recursiva.

## Exemplo reproduzível

Salve como `semana-14.c`. Exemplo independente, com argumentos válidos salvo casos explicitamente testados.

```c
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

void troca(int *a,int *b) { int t=*a; *a=*b; *b=t; }
int mediana(int a,int b,int c) {
    if(a>b) troca(&a,&b);
    if(b>c) troca(&b,&c);
    if(a>b) troca(&a,&b);
    return b;
}
void quick(int *v,size_t lo,size_t hi) {
    while(hi-lo>1) {
        int p=mediana(v[lo],v[lo+(hi-lo)/2],v[hi-1]);
        size_t lt=lo,i=lo,gt=hi;
        while(i<gt) {
            if(v[i]<p) { troca(&v[lt],&v[i]); ++lt; ++i; }
            else if(v[i]>p) { --gt; troca(&v[i],&v[gt]); }
            else ++i;
        }
        if(lt-lo<hi-gt) { quick(v,lo,lt); lo=gt; }
        else { quick(v,gt,hi); hi=lt; }
    }
}

int main(void) {
    int v[]={3,1,3,2,3,4}, e[]={1,2,3,3,3,4};
    quick(v,0,6);
    for(size_t i=0;i<6;++i) assert(v[i]==e[i]);
    quick(v,0,6);
    int iguais[]={2,2,2}; quick(iguais,0,3);
    assert(iguais[0]==2 && iguais[2]==2);
    quick(NULL,0,0);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-14.c -o semana-14
./semana-14
```

Resultado esperado: saída vazia e código zero.

## Extensões

1. Testar vetor inverso, duplicatas e extremos INT_MIN/INT_MAX.
2. Instrumentar profundidade máxima.
3. Verificar ordenação e preservação do multiconjunto.

## Entrega

Código, testes e análise de complexidade; preserve módulos originais.
