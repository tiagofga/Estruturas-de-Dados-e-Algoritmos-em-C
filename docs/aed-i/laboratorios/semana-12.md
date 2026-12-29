# Laboratório 12 — Ordenação quadrática

[Percurso AED I](../README.md) · [Aula](../aulas/semana-12.md) · [Notas de aula](../notas-de-aula/semana-12.md) · [Estudo guiado](../estudos-guiados/semana-12.md) · [Laboratório](../laboratorios/semana-12.md) · [Atividades](../atividades/semana-12.md)

Referência: [MetodosOrdenacao](../../MetodosOrdenacao.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Objetivo

Comparar trocas, deslocamentos, estabilidade e adaptatividade.

## Exemplo reproduzível

Salve como `semana-12.c`. Exemplo independente, com argumentos válidos salvo casos explicitamente testados.

```c
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

void troca(int *a,int *b) { int t=*a; *a=*b; *b=t; }
size_t bubble(int *v,size_t n) {
    size_t c=0;
    for(size_t k=n;k>1;--k) {
        int mudou=0;
        for(size_t j=1;j<k;++j) {
            ++c; if(v[j-1]>v[j]) { troca(&v[j-1],&v[j]); mudou=1; }
        }
        if(!mudou) break;
    }
    return c;
}
size_t selection(int *v,size_t n) {
    size_t c=0;
    for(size_t i=0;i<n;++i) {
        size_t m=i;
        for(size_t j=i+1;j<n;++j) { ++c; if(v[j]<v[m]) m=j; }
        if(m!=i) troca(&v[i],&v[m]);
    }
    return c;
}
size_t insertion(int *v,size_t n) {
    size_t c=0;
    for(size_t i=1;i<n;++i) {
        int x=v[i]; size_t j=i;
        while(j>0) { ++c; if(v[j-1]<=x) break; v[j]=v[j-1]; --j; }
        v[j]=x;
    }
    return c;
}

int main(void) {
    int a[]={3,1,2,1}, b[]={3,1,2,1}, c[]={3,1,2,1};
    bubble(a,4); assert(selection(b,4)==6); insertion(c,4);
    int esperado[]={1,1,2,3};
    for(size_t i=0;i<4;++i) assert(a[i]==esperado[i] && b[i]==esperado[i] && c[i]==esperado[i]);
    assert(bubble(a,4)==3 && insertion(c,4)==3);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-12.c -o semana-12
./semana-12
```

Resultado esperado: saída vazia e código zero.

## Extensões

1. Contar trocas e deslocamentos separadamente.
2. Testar entradas crescentes, decrescentes e duplicadas.
3. Adaptar para registros e verificar estabilidade.

## Entrega

Código, testes e análise de complexidade; preserve módulos originais.
