# Notas de aula 12 - Ordenação quadrática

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

## Especificação da ordenação

Ordenar significa produzir uma permutação da entrada em ordem não decrescente segundo um comparador. A corretude exige duas propriedades: ordenação e preservação da multiplicidade dos elementos. Um algoritmo estável mantém a ordem relativa dos registros com chaves iguais. Um algoritmo in-place utiliza espaço auxiliar constante ou, conforme convenção explicitada, pequeno em relação à entrada.

Comparações e movimentações devem ser contabilizadas separadamente. Uma troca de dois elementos costuma envolver três atribuições, enquanto uma inserção por deslocamento utiliza uma atribuição por elemento deslocado e a escrita final da chave.

## Bubble Sort

```c
#include <stddef.h>
void bubble(int *v, size_t n) {
    for (size_t fim = n; fim > 1; --fim) {
        int mudou = 0;
        for (size_t j = 1; j < fim; ++j) {
            if (v[j-1] > v[j]) {
                int t = v[j-1]; v[j-1] = v[j]; v[j] = t;
                mudou = 1;
            }
        }
        if (!mudou) break;
    }
}
```

Após cada passagem, o maior elemento da região ativa ocupa sua posição final. O sufixo já ordenado não precisa ser visitado novamente. Trocar apenas quando a chave esquerda é estritamente maior preserva estabilidade. Se não ocorrer troca, a região ativa já está ordenada.

Para [3,1,2], a primeira passagem produz [1,2,3] com duas trocas; a segunda confirma a ordem. O pior caso exige n(n-1)/2 comparações. Com interrupção antecipada, o melhor caso exige n-1 comparações para n>=2.

## Selection Sort

```c
void selection(int *v, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        size_t m = i;
        for (size_t j = i + 1; j < n; ++j)
            if (v[j] < v[m]) m = j;
        if (m != i) {
            int t = v[i]; v[i] = v[m]; v[m] = t;
        }
    }
}
```

Antes da iteração i, o prefixo contém os i menores elementos em ordem. A busca do mínimo da região restante e sua troca com i estendem esse prefixo. O número de comparações é n(n-1)/2, independentemente da ordem inicial. Há no máximo n-1 trocas.

A implementação por troca não é estável: [2a,2b,1] torna-se [1,2b,2a] após a primeira troca, invertendo registros de mesma chave.

## Insertion Sort

```c
void insertion(int *v, size_t n) {
    for (size_t i = 1; i < n; ++i) {
        int chave = v[i];
        size_t j = i;
        while (j > 0 && v[j-1] > chave) {
            v[j] = v[j-1];
            --j;
        }
        v[j] = chave;
    }
}
```

Invariante externo: antes da iteração i, o prefixo [0,i) está ordenado e contém uma permutação dos elementos originais desse prefixo. O laço interno desloca elementos maiores, preservando a chave em variável temporária. A inserção na posição encontrada estende o prefixo ordenado. A condição estrita > mantém estabilidade.

### Exemplo resolvido

| Iteração | Chave | Deslocamentos | Estado |
| --- | --- | --- | --- |
| Inicial | - | 0 | [5,2,4,1] |
| 1 | 2 | 1 | [2,5,4,1] |
| 2 | 4 | 1 | [2,4,5,1] |
| 3 | 1 | 3 | [1,2,4,5] |

Uma inversão é um par i<j com v[i]>v[j]. O número de deslocamentos do Insertion Sort é exatamente o número de inversões I da entrada. Cada deslocamento elimina uma inversão da chave atual com um elemento anterior. Assim, o tempo é Θ(n+I), para n>=2, tornando o algoritmo adaptativo a dados quase ordenados.

## Comparação dos algoritmos

| Algoritmo | Melhor tempo | Pior tempo | Estável | Espaço auxiliar |
| --- | --- | --- | --- | --- |
| Bubble com parada | Θ(n) | Θ(n²) | Sim | Θ(1) |
| Selection por troca | Θ(n²) | Θ(n²) | Não | Θ(1) |
| Insertion | Θ(n) | Θ(n²) | Sim | Θ(1) |

Selection reduz trocas quando escrever é caro, mas mantém comparações quadráticas. Insertion é útil para pequenas partições ou entradas quase ordenadas. Bubble tem valor didático, mas costuma ser menos competitivo. Para entradas grandes, algoritmos de divisão e conquista oferecem melhores limites assintóticos.

## Avaliação experimental

Compare vetores ordenados, inversos, quase ordenados, aleatórios e com duplicatas. Use a mesma entrada original para cada algoritmo, contando comparações de chaves e movimentações com definições consistentes. Verifique ordenação e preservação dos elementos. Para testar estabilidade, use registros com chave e identificador original; inteiros isolados não evidenciam a ordem relativa de duplicatas.

Medições de tempo devem excluir geração de entradas e impressão, repetir experimentos e informar compilador, otimização e tamanho. Sanitizers servem à validação de memória, não à comparação de desempenho de produção.

## Referências complementares

- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
- SEDGEWICK, R. Algorithms in C. 3. ed., 1998.
- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.
