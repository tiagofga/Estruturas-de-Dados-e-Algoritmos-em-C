# Notas de aula 12 — Ordenação quadrática

[Percurso AED I](../README.md) · [Aula](../aulas/semana-12.md) · [Notas de aula](../notas-de-aula/semana-12.md) · [Estudo guiado](../estudos-guiados/semana-12.md) · [Laboratório](../laboratorios/semana-12.md) · [Atividades](../atividades/semana-12.md)

Referência: [MetodosOrdenacao](../../MetodosOrdenacao.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Conceitos

Bubble troca adjacentes fora de ordem e pode parar cedo. Selection seleciona o mínimo do sufixo e faz poucas trocas, mas não é estável na forma usual. Insertion mantém prefixo ordenado e desloca elementos maiores; é estável se não deslocar iguais.

## Ilustração

![Ordenação quadrática: sequência de estados](../../assets/images/ordenacao/quadratica.svg)

## Pseudocódigo

```text
Bubble: repetir passagens adjacentes até nenhuma troca
Selection: escolher mínimo do sufixo e trocar com início
Insertion: inserir chave no prefixo deslocando maiores
```

## Exemplo em C

```c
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
```

## Rastreamento

Insertion em [3,1,2]: [1,3,2] → [1,2,3]. Selection em [2a,2b,1] troca 1 com 2a, invertendo iguais.

## Complexidade

Pior Θ(n²) nos três; melhor Θ(n) para Bubble otimizado e Insertion, Θ(n²) para Selection; espaço Θ(1).

## Validação

O laboratório compara os três métodos com `qsort()` em todos os 81 vetores de quatro elementos do domínio {-1, 0, 1}. A igualdade com a referência verifica ordem e multiplicidade, mas não estabilidade de registros com chaves iguais.
