# Notas de aula 15 — Integração e revisão

[Percurso AED I](../README.md) · [Aula](../aulas/semana-15.md) · [Notas de aula](../notas-de-aula/semana-15.md) · [Estudo guiado](../estudos-guiados/semana-15.md) · [Laboratório](../laboratorios/semana-15.md) · [Atividades](../atividades/semana-15.md)

Referência: [Algoritmos](../../Algoritmos.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Conceitos

Um cadastro com IDs únicos pode usar vetor ordenado para consulta binária e inserção com deslocamento. Uma lista encadeada favorece inserção no início, mas consulta linear. O projeto deve justificar escolha segundo frequência de operações, memória e invariantes.

## Ilustração

![Integração e revisão: sequência de estados](../../assets/images/fundamentos/integracao.svg)

## Pseudocódigo

```text
buscar posição de inserção por limite inferior
rejeitar duplicata ou capacidade esgotada
deslocar sufixo e inserir
consultar por busca binária
```

## Exemplo em C

```c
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
```

## Rastreamento

Inserir 5,1,3 resulta em [1,3,5]; inserir 3 novamente falha sem alterar o estado.

## Complexidade

Consulta O(log n); inserção O(n) devido a deslocamentos; espaço Θ(capacidade).
