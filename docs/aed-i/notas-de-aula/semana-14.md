# Notas de aula 14 - Quick Sort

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

## Estratégia de particionamento

Quick Sort escolhe um pivô e reorganiza o intervalo de modo que elementos menores, iguais e maiores ocupem regiões distintas. Depois ordena recursivamente as regiões estritamente menor e maior. Diferentemente do Merge Sort, a combinação é implícita: a partição já estabelece a relação de ordem entre regiões.

A escolha do pivô influencia o equilíbrio. Primeiro elemento, último elemento, seleção aleatória e mediana de três são estratégias possíveis. Mediana de três reduz alguns casos ruins comuns, mas não elimina o pior caso quadrático.

## Particionamento em três vias

```c
#include <stddef.h>
static void troca(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}
/* lo < hi; pivô copiado de um elemento do intervalo. */
void particao(int *v, size_t lo, size_t hi, int p,
              size_t *menor, size_t *maior) {
    size_t lt = lo, i = lo, gt = hi;
    while (i < gt) {
        if (v[i] < p) {
            troca(&v[lt], &v[i]);
            ++lt; ++i;
        } else if (v[i] > p) {
            --gt;
            troca(&v[i], &v[gt]);
        } else {
            ++i;
        }
    }
    *menor = lt; *maior = gt;
}
```

Invariantes: [lo,lt) contém valores menores que p; [lt,i) contém iguais; [i,gt) ainda não foi classificado; [gt,hi) contém maiores. Quando um elemento maior é trocado com a extremidade direita, i não avança, pois o elemento recebido ainda precisa ser classificado.

A medida gt-i diminui exatamente uma unidade por iteração. Ao terminar, a região desconhecida está vazia. As trocas preservam a multiplicidade e os limites das regiões estabelecem a propriedade de partição.

### Exemplo resolvido

Para [3,1,3,5,2] e pivô 3:

| Estado do vetor | lt | i | gt |
| --- | --- | --- | --- |
| [3,1,3,5,2] | 0 | 0 | 5 |
| [3,1,3,5,2] | 0 | 1 | 5 |
| [1,3,3,5,2] | 1 | 2 | 5 |
| [1,3,3,5,2] | 1 | 3 | 5 |
| [1,3,3,2,5] | 1 | 3 | 4 |
| [1,2,3,3,5] | 2 | 4 | 4 |

As regiões finais são [1,2], [3,3] e [5]. A região igual não precisa de chamadas adicionais.

## Controle da profundidade

```c
void quick(int *v, size_t lo, size_t hi) {
    while (hi - lo > 1) {
        int p = v[lo + (hi - lo) / 2];
        size_t lt, gt;
        particao(v, lo, hi, p, &lt, &gt);
        if (lt - lo < hi - gt) {
            quick(v, lo, lt);
            lo = gt;
        } else {
            quick(v, gt, hi);
            hi = lt;
        }
    }
}
```

A implementação didática usa o elemento central como pivô; o módulo do repositório pode empregar mediana de três. A chamada recursiva processa a menor região e o laço continua na maior. Como o pivô pertence à entrada, a região igual é não vazia e o intervalo diminui. A menor região possui no máximo metade dos elementos, limitando a profundidade da pilha a O(log n), mesmo quando o tempo é quadrático.

## Corretude e análise

Por indução forte, ordenar as duas regiões menores produz sequências ordenadas. Todos os elementos da primeira são menores que os da região igual, que são menores que os da última. A concatenação física já existente é, portanto, uma permutação ordenada.

Com partições balanceadas, T(n)=2T(n/2)+Θ(n), resultando em Θ(n log n). Com pivô extremo e chaves distintas, T(n)=T(n-1)+Θ(n), resultando em Θ(n²). Sob escolha uniforme aleatória de pivô e chaves distintas, o tempo esperado é Θ(n log n). Para todas as chaves iguais, a partição em três vias termina em Θ(n).

A partição utiliza Θ(1) espaço auxiliar; a implementação com recursão na menor região usa O(log n) de pilha. A ordenação por trocas não é estável em geral.

## Comparação e testes

| Propriedade | Merge Sort apresentado | Quick Sort em três vias |
| --- | --- | --- |
| Pior tempo | Θ(n log n) | Θ(n²) |
| Estabilidade | Sim | Não garantida |
| Espaço auxiliar | Θ(n) | O(log n) com recursão menor |
| Muitas chaves iguais | Θ(n log n) sem otimização | Pode reduzir trabalho |

Teste entradas vazias, unitárias, ordenadas, inversas, iguais, duplicadas e adversariais. Instrumente inspeções, trocas e profundidade separadamente. Compare o resultado com uma ordenação de referência, verificando multiplicidade e não apenas ordem.

## Referências complementares

- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
- SEDGEWICK, R. Algorithms in C. 3. ed., 1998.
- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.
