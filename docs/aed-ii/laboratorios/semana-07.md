# Laboratório 07 — Heap e fila de prioridade

[Percurso AED II](../README.md) · [Aula](../aulas/semana-07.md) · [Notas de aula](../notas-de-aula/semana-07.md) · [Estudo guiado](../estudos-guiados/semana-07.md) · [Laboratório](../laboratorios/semana-07.md) · [Atividades](../atividades/semana-07.md)

Referência: [Heap](../../Heap.md) · [Exercícios](../../exercicios/03-hash-heap.md).

## Objetivo

Validar operações e invariantes com testes.

## Exemplo reproduzível

Exemplo independente com argumentos válidos, salvo casos testados. Salve como `semana-07.c`.

```c
#include <assert.h>
#include <stddef.h>

enum { CAP=16 };
typedef struct { int v[CAP]; size_t n; } Heap;
void trocar(int *a,int *b){int t=*a;*a=*b;*b=t;}
int inserir(Heap *h,int x){
    if(h->n==CAP)return 0;
    size_t i=h->n++; h->v[i]=x;
    while(i>0){size_t p=(i-1)/2;if(h->v[p]>=h->v[i])break;
        trocar(&h->v[p],&h->v[i]);i=p;}
    return 1;
}
void descer(int *v,size_t n,size_t i){
    while(i<n/2){size_t j=2*i+1;
        if(j+1<n&&v[j+1]>v[j])++j;
        if(v[i]>=v[j])break;
        trocar(&v[i],&v[j]);i=j;}
}
int extrair(Heap *h,int *x){
    if(!h->n)return 0;
    *x=h->v[0]; h->v[0]=h->v[--h->n];
    descer(h->v,h->n,0);return 1;
}
void ordenar(int *v,size_t n){
    for(size_t i=n/2;i>0;--i)descer(v,n,i-1);
    for(size_t k=n;k>1;--k){trocar(&v[0],&v[k-1]);descer(v,k-1,0);}
}

int main(void){
    Heap h={0};int x;
    assert(!extrair(&h,&x));
    assert(inserir(&h,40)&&inserir(&h,10)&&inserir(&h,70));
    assert(extrair(&h,&x)&&x==70);
    assert(extrair(&h,&x)&&x==40);
    assert(extrair(&h,&x)&&x==10);
    int v[]={4,1,4,-2};ordenar(v,4);
    assert(v[0]==-2&&v[1]==1&&v[2]==4&&v[3]==4);
    for(int k=0;k<CAP;++k){assert(inserir(&h,k));for(size_t j=1;j<h.n;++j)assert(h.v[(j-1)/2]>=h.v[j]);}
    assert(!inserir(&h,99));
    for(int k=CAP-1;k>=0;--k)assert(extrair(&h,&x)&&x==k);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-07.c -o semana-07
./semana-07
```

Resultado esperado: saída vazia e código zero.

## Extensões

Testar capacidade máxima, duplicatas e negativos; comparar heap_construir com inserções sucessivas no módulo real.

## Entrega

Código, testes e análise de complexidade.

## Contrato adicional

O heap deve estar inicializado; extrair exige ponteiro de saída válido.
