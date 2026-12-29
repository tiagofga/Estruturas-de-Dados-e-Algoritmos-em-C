# Notas de aula 07 — Heap e fila de prioridade

[Percurso AED II](../README.md) · [Aula](../aulas/semana-07.md) · [Notas de aula](../notas-de-aula/semana-07.md) · [Estudo guiado](../estudos-guiados/semana-07.md) · [Laboratório](../laboratorios/semana-07.md) · [Atividades](../atividades/semana-07.md)

Referência: [Heap](../../Heap.md) · [Exercícios](../../exercicios/03-hash-heap.md).

## Conceitos

Heap máximo mantém cada pai maior ou igual aos filhos. Inserção sobe; extração substitui a raiz pelo último elemento e desce. Construção bottom-up custa O(n); Heap Sort usa extrações no próprio vetor e não é estável.

## Ilustração

![Heap e fila de prioridade: Inserir 70 em [40,10] gera [70,10,40]; extrair 70 restaura [40,10].](../../assets/images/heap/subida.svg)

## Pseudocódigo

```text
inserir no fim; subir enquanto pai menor
extrair raiz; mover último para raiz; descer pelo maior filho
```

## Exemplo em C

```c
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
```

## Rastreamento

Inserir 70 em [40,10] gera [70,10,40]; extrair 70 restaura [40,10].

## Complexidade

Consulta O(1), subida/descida O(log n), construção O(n), Heap Sort O(n log n) e espaço auxiliar O(1). O exemplo usa capacidade fixa; o módulo real é dinâmico.
