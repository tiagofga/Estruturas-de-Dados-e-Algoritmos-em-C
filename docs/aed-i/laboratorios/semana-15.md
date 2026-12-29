# Laboratório 15 - Integração e revisão

[Percurso AED I](../README.md) · [Aula](../aulas/semana-15.md) · [Notas de aula](../notas-de-aula/semana-15.md) · [Estudo guiado](../estudos-guiados/semana-15.md) · [Laboratório](../laboratorios/semana-15.md) · [Atividades](../atividades/semana-15.md)

Referência: [Algoritmos](../../Algoritmos.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Objetivo

Selecionar estruturas e algoritmos para cadastro e consulta com contratos verificáveis.

## Exemplo reproduzível

Salve como `semana-15.c`. Exemplo independente, com argumentos válidos salvo casos explicitamente testados.

```c
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

enum { CAP=8 };
typedef struct { int id[CAP]; size_t n; } Cadastro;
size_t limite(const Cadastro *c,int x) {
    size_t lo=0,hi=c->n;
    while(lo<hi) {
        size_t m=lo+(hi-lo)/2;
        if(c->id[m]<x) lo=m+1; else hi=m;
    }
    return lo;
}
int inserir(Cadastro *c,int x) {
    size_t p=limite(c,x);
    if(c->n==CAP||(p<c->n&&c->id[p]==x)) return 0;
    for(size_t i=c->n;i>p;--i) c->id[i]=c->id[i-1];
    c->id[p]=x; ++c->n; return 1;
}
int consultar(const Cadastro *c,int x) {
    size_t p=limite(c,x);
    return p<c->n&&c->id[p]==x;
}

int main(void) {
    Cadastro c={0};
    assert(!consultar(&c,5));
    assert(inserir(&c,5)&&inserir(&c,1)&&inserir(&c,3));
    assert(!inserir(&c,3));
    assert(c.id[0]==1&&c.id[1]==3&&c.id[2]==5);
    assert(consultar(&c,3)&&!consultar(&c,4));
    for(int k=6;k<=10;++k)assert(inserir(&c,k));
    assert(c.n==CAP&&!inserir(&c,11));
    for(size_t j=1;j<c.n;++j)assert(c.id[j-1]<c.id[j]);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-15.c -o semana-15
./semana-15
```

Resultado esperado: saída vazia e código zero.

## Extensões

1. Adicionar remoção e testes de capacidade máxima.
2. Separar interface e implementação do TAD.
3. Comparar cadastro sequencial e encadeado com mesma sequência de operações.

## Entrega

Código, testes e análise de complexidade; preserve módulos originais.

## Contrato adicional

O cadastro deve estar inicializado e manter IDs únicos em ordem crescente.

## Roteiro de integração (100 minutos)

- 15 min: definir interface e invariantes do cadastro.
- 25 min: executar o exemplo original e verificar contratos.
- 30 min: comparar vetor ordenado e lista simples com a mesma sequência de operações.
- 20 min: testar duplicatas, ausência, remoção e falhas com sanitizers.
- 10 min: registrar resultados, limitações e decisão de engenharia.

Entregue código, instruções de compilação, casos de teste e tabela de contagens. Preserve os critérios de avaliação do roteiro curricular.
