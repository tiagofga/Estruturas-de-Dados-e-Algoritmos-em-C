# Notas de aula 13 — Merge Sort

[Percurso AED I](../README.md) · [Aula](../aulas/semana-13.md) · [Notas de aula](../notas-de-aula/semana-13.md) · [Estudo guiado](../estudos-guiados/semana-13.md) · [Laboratório](../laboratorios/semana-13.md) · [Atividades](../atividades/semana-13.md)

Referência: [MetodosOrdenacao](../../MetodosOrdenacao.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Conceitos

Divide em metades e intercala escolhendo a esquerda em empate. A API segura do repositório retorna status e aloca um único buffer antes de escrever. O exemplo independente usa status booleano e injeção de alocador para testar falha determinística.

## Ilustração

![Merge Sort: sequência de estados](../../assets/images/ordenacao/merge.svg)

## Pseudocódigo

```text
alocar buffer antes de alterar vetor
ordenar metades recursivamente
intercalar escolhendo esquerda em empate
copiar resultado e liberar buffer
```

## Exemplo em C

```c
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
```

## Rastreamento

[4,1,3,2] divide em [4,1] e [3,2], ordena [1,4] e [2,3], intercala [1,2,3,4]. O alocador deve retornar NULL ou memória suficiente, corretamente alinhada e compatível com `free()`. A falha antes da intercalação preserva o vetor.

## Complexidade

Θ(n log n) para ordenação concluída, buffer Θ(n), pilha O(log n).
