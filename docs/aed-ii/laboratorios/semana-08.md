# Laboratório 08 — Tabelas hash

[Percurso AED II](../README.md) · [Aula](../aulas/semana-08.md) · [Notas de aula](../notas-de-aula/semana-08.md) · [Estudo guiado](../estudos-guiados/semana-08.md) · [Laboratório](../laboratorios/semana-08.md) · [Atividades](../atividades/semana-08.md)

Referência: [TabelaHash](../../TabelaHash.md) · [Exercícios](../../exercicios/03-hash-heap.md).

## Objetivo

Validar operações e invariantes com testes.

## Exemplo reproduzível

Exemplo independente com argumentos válidos, salvo casos testados. Salve como `semana-08.c`.

```c
#include <assert.h>
#include <stddef.h>

enum { MAX=16 };
typedef struct { unsigned chave; int valor,prox; } No;
typedef struct { No nos[MAX]; int balde[MAX]; size_t n,m; } Hash;
void rehash(Hash *h,size_t m){
    if(m!=4&&m!=8&&m!=16)return;
    h->m=m;
    for(size_t i=0;i<m;++i)h->balde[i]=-1;
    for(size_t i=0;i<h->n;++i){size_t b=h->nos[i].chave%m;
        h->nos[i].prox=h->balde[b];h->balde[b]=(int)i;}
}
int buscar(const Hash *h,unsigned k){
    for(int i=h->balde[k%h->m];i>=0;i=h->nos[i].prox)
        if(h->nos[i].chave==k)return i;
    return -1;
}
int inserir(Hash *h,unsigned k,int v){
    int i=buscar(h,k);
    if(i>=0){h->nos[i].valor=v;return 1;}
    if(h->n==MAX)return 0;
    if(h->n+1>3*h->m/4){
        if(h->m==MAX)return 0;
        rehash(h,2*h->m);
    }
    size_t b=k%h->m,j=h->n++;
    h->nos[j]=(No){k,v,h->balde[b]};h->balde[b]=(int)j;
    return 1;
}

int main(void){
    Hash h={0};rehash(&h,4);
    assert(inserir(&h,1,10)&&inserir(&h,5,50)&&inserir(&h,9,90));
    assert(h.m==4&&h.n==3);
    assert(inserir(&h,2,20)&&h.m==8);
    assert(h.n==4&&h.nos[buscar(&h,5)].valor==50);
    assert(inserir(&h,5,55)&&h.n==4);
    assert(h.nos[buscar(&h,5)].valor==55&&buscar(&h,99)==-1);
    for(unsigned k=100;k<108;++k)assert(inserir(&h,k,(int)k));
    assert(h.m==MAX&&h.n==12);assert(!inserir(&h,200,1));
    for(unsigned k=100;k<108;++k)assert(h.nos[buscar(&h,k)].valor==(int)k);
    rehash(&h,0);assert(h.m==MAX);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-08.c -o semana-08
./semana-08
```

Resultado esperado: saída vazia e código zero.

## Extensões

Medir comprimentos de cadeias; testar atualização e limite de capacidade; comparar com a API tabela_hash_capacidade e tabela_hash_fator_carga.

## Entrega

Código, testes e análise de complexidade.

## Contrato adicional

Inicializar com rehash(&h,4); capacidades admitidas são 4, 8 e 16. O limite de carga restringe a 12 chaves. Capacidade inválida não altera a tabela.
