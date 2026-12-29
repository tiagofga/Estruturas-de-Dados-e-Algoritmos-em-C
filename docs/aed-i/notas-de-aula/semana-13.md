# Notas de aula 13 - Merge Sort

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

## Divisão e conquista

Merge Sort divide o intervalo semiaberto [lo,hi) em duas partes, ordena cada parte recursivamente e intercala os resultados. O caso base possui zero ou um elemento. Para n>=2, m=lo+(hi-lo)/2 garante duas partes não vazias e menores que n.

A decomposição separa a dificuldade em três operações: dividir, conquistar e combinar. Diferentemente da busca binária, ambos os subproblemas precisam ser resolvidos. A intercalação é a operação dominante.

## Intercalação e estabilidade

Dados dois intervalos adjacentes já ordenados, mantenha índices i e j para os primeiros elementos ainda não consumidos. Escolha o menor elemento e avance seu índice. Quando um intervalo acabar, copie o restante do outro.

```c
#include <stddef.h>
/* v[lo,m) e v[m,hi) ordenados; tmp independente e com hi posições. */
void intercalar(int *v, int *tmp, size_t lo, size_t m, size_t hi) {
    size_t i = lo, j = m, k = lo;
    while (i < m && j < hi) {
        if (v[i] <= v[j]) tmp[k++] = v[i++];
        else tmp[k++] = v[j++];
    }
    while (i < m) tmp[k++] = v[i++];
    while (j < hi) tmp[k++] = v[j++];
    for (k = lo; k < hi; ++k) v[k] = tmp[k];
}
```

Escolher o elemento esquerdo em empate preserva a ordem relativa de chaves iguais. O buffer deve ser independente da entrada; escrever diretamente no intervalo de origem pode destruir elementos ainda não consumidos.

### Exemplo resolvido

| Etapa | Esquerda restante | Direita restante | Saída parcial |
| --- | --- | --- | --- |
| Inicial | [1,4] | [2,3] | [] |
| 1 | [4] | [2,3] | [1] |
| 2 | [4] | [3] | [1,2] |
| 3 | [4] | [] | [1,2,3] |
| 4 | [] | [] | [1,2,3,4] |

São três comparações entre chaves e quatro escritas no buffer, seguidas de quatro escritas de retorno ao vetor.

## Algoritmo recursivo

```c
void merge_rec(int *v, int *tmp, size_t lo, size_t hi) {
    if (hi - lo < 2) return;
    size_t m = lo + (hi - lo) / 2;
    merge_rec(v, tmp, lo, m);
    merge_rec(v, tmp, m, hi);
    intercalar(v, tmp, lo, m, hi);
}
```

A função pressupõe 0<=lo<=hi<=n e buffer suficiente. A interface pública deve validar o tamanho antes da multiplicação por sizeof, alocar o buffer uma única vez e devolver falha antes de modificar o vetor caso a alocação não seja possível. Para n<2, nenhuma alocação é necessária. O chamador deve conhecer a política de propriedade e liberação.

## Demonstração de corretude

Invariante da intercalação: o prefixo produzido contém, em ordem, os menores elementos consumidos dos dois intervalos. A escolha do menor elemento disponível preserva a propriedade, pois cada intervalo de origem está ordenado. Ao esgotar ambos, a saída contém uma permutação ordenada de toda a entrada.

Por indução forte no comprimento, os casos base estão ordenados. Para n>=2, as chamadas menores produzem duas permutações ordenadas; a intercalação preserva a multiplicidade e estabelece a ordem global. A escolha à esquerda em empate, combinada com estabilidade das chamadas menores, garante estabilidade global.

## Recorrência e custos

T(n)=T(floor(n/2))+T(ceil(n/2))+Θ(n). Para n potência de dois, cada nível de intercalação processa n elementos e existem log2(n) níveis. Portanto T(n)=Θ(n log n). Para tamanhos arbitrários, a árvore permanece balanceada e o mesmo limite vale.

Na implementação apresentada, mesmo entradas ordenadas são intercaladas; o tempo permanece Θ(n log n). Uma otimização que verifica se v[m-1]<=v[m] pode dispensar a intercalação de partes já ordenadas, alterando o melhor caso.

Para n potência de dois, o máximo de comparações é n log2(n)-n+1: em cada intercalação de comprimento s, no máximo s-1 comparações. O buffer ocupa Θ(n) e a pilha O(log n); o espaço auxiliar total é Θ(n).

## Aplicações e avaliação

Merge Sort favorece estabilidade e processamento sequencial. É adequado à ordenação externa, na qual blocos ordenados são intercalados a partir de armazenamento secundário. Em listas encadeadas, a intercalação pode religar nós em vez de copiar valores.

Teste vazio, unitário, tamanhos ímpares, duplicatas, ordem inversa, estabilidade com registros e falha de alocação injetada. Verifique que a falha anterior à ordenação preserva a entrada.

## Referências complementares

- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
- SEDGEWICK, R. Algorithms in C. 3. ed., 1998.
- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.
