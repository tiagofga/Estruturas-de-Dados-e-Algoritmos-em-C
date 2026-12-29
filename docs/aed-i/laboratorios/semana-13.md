# Laboratório 13 - Merge Sort

[Percurso AED I](../README.md) · [Aula](../aulas/semana-13.md) · [Notas de aula](../notas-de-aula/semana-13.md) · [Estudo guiado](../estudos-guiados/semana-13.md) · [Laboratório](../laboratorios/semana-13.md) · [Atividades](../atividades/semana-13.md)

Referência: [MetodosOrdenacao](../../MetodosOrdenacao.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Objetivo

Implementar intercalação estável e preservar vetor em falha de alocação.

## Exemplo reproduzível

Salve como `semana-13.c`. Exemplo independente, com argumentos válidos salvo casos explicitamente testados.

```c
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

typedef void *(*Alocador)(size_t);
void dividir(int *v,int *b,size_t lo,size_t hi) {
    if(hi-lo<2) return;
    size_t m=lo+(hi-lo)/2;
    dividir(v,b,lo,m); dividir(v,b,m,hi);
    size_t i=lo,j=m,k=lo;
    while(i<m && j<hi) b[k++]=v[i]<=v[j]?v[i++]:v[j++];
    while(i<m) b[k++]=v[i++];
    while(j<hi) b[k++]=v[j++];
    for(k=lo;k<hi;++k) v[k]=b[k];
}
int merge(int *v,size_t n,Alocador alocar) {
    if((n && !v)||n>SIZE_MAX/sizeof *v||!alocar) return 0;
    if(n<2) return 1;
    int *b=alocar(n*sizeof *b);
    if(!b) return 0;
    dividir(v,b,0,n); free(b); return 1;
}
void *falhar(size_t n) { (void)n; return NULL; }

int main(void) {
    int v[]={5,2,4,2,1}, original[]={5,2,4,2,1};
    assert(!merge(v,5,falhar));
    for(size_t i=0;i<5;++i) assert(v[i]==original[i]);
    assert(merge(v,5,malloc));
    int esperado[]={1,2,2,4,5};
    for(size_t i=0;i<5;++i) assert(v[i]==esperado[i]);
    assert(merge(NULL,0,malloc));
    assert(!merge(NULL,1,malloc));
    assert(!merge(v,5,NULL));
    assert(merge(v,1,falhar));
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-13.c -o semana-13
./semana-13
```

Resultado esperado: saída vazia e código zero.

## Extensões

1. Testar estabilidade com registros chave e identidade.
2. Testar n=0,1 e tamanho inválido.
3. Comparar status booleano com OrdenacaoStatus da API existente.

## Entrega

Código, testes e análise de complexidade; preserve módulos originais.

## Contrato adicional

O alocador deve retornar NULL ou memória suficiente, alinhada e compatível com free().

## Roteiro supervisionado (100 minutos)

- 15 min: prever divisões, operações e invariantes.
- 25 min: executar o exemplo original com sanitizers.
- 30 min: instrumentar comparações e testar falha de alocação.
- 20 min: comparar entradas ordenadas, inversas e duplicadas.
- 10 min: registrar resultados e justificar complexidade.
