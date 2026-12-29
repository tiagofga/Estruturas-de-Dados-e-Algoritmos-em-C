# Notas de aula 14 — Quick Sort

[Percurso AED I](../README.md) · [Aula](../aulas/semana-14.md) · [Notas de aula](../notas-de-aula/semana-14.md) · [Estudo guiado](../estudos-guiados/semana-14.md) · [Laboratório](../laboratorios/semana-14.md) · [Atividades](../atividades/semana-14.md)

Referência: [MetodosOrdenacao](../../MetodosOrdenacao.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Conceitos

O módulo usa mediana de três e partição em menores, iguais e maiores. Recursão apenas no lado menor limita pilha mesmo quando partições são desequilibradas. A mediana de três não elimina pior caso quadrático.

## Ilustração

![Quick Sort: sequência de estados](../../assets/images/ordenacao/quick.svg)

## Pseudocódigo

```text
escolher pivô pela mediana de três
particionar em [lo,lt), [lt,gt), [gt,hi)
recorrer no menor lado; iterar no maior
```

## Exemplo em C

```c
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
```

## Rastreamento

Com pivô 3, [3,1,3,2,3,4] termina a partição com regiões [1,2], [3,3,3], [4] (ordem interna pode variar).

## Complexidade

Melhor Θ(n) para todos iguais; médio O(n log n) sob distribuição usual; pior O(n²); pilha O(log n).

## Validação

O laboratório compara o resultado com `qsort()` nos 243 vetores de cinco elementos do domínio {0, 1, 2}. O intervalo [lo, hi) deve ser válido, com lo ≤ hi. A comparação não constitui prova geral de correção.
