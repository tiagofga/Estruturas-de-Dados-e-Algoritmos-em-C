# Notas de aula 05 — Análise de algoritmos e complexidade

[Percurso AED I](../README.md) · [Aula](../aulas/semana-05.md) · [Notas de aula](../notas-de-aula/semana-05.md) · [Estudo guiado](../estudos-guiados/semana-05.md) · [Laboratório](../laboratorios/semana-05.md) · [Atividades](../atividades/semana-05.md)

Referência: [CustoComputacional](../../CustoComputacional.md).

## Conceitos

O fornece limite superior assintótico, Ω inferior e Θ limite justo. Melhor, médio e pior caso são propriedades distintas da notação. Contagem de operações é independente de tempo de relógio; benchmarks complementam a análise.

## Ilustração

![Contagem de pares](../../assets/images/fundamentos/complexidade.svg)

## Pseudocódigo

```text
c ← 0
para i de 0 até n-1:
  para j de i+1 até n-1: c ← c+1
retorne c
```

## Exemplo em C

```c
size_t pares(size_t n) {
    size_t c = 0;
    for (size_t i = 0; i < n; ++i)
        for (size_t j = i + 1; j < n; ++j) ++c;
    return c;
}
```

Usar n pequeno, com n(n−1)/2 representável em size_t; a função é instrumento didático, não rotina para entradas arbitrárias.

## Rastreamento

n=4: 3+2+1+0=6; n=8: 28. A soma é n(n−1)/2.

## Complexidade

Tempo Θ(n²), espaço auxiliar Θ(1).

## Modelo de custo

Análise de algoritmos relaciona recursos consumidos ao tamanho da entrada. No modelo RAM, operações elementares sobre palavras de tamanho fixo têm custo constante. Essa hipótese não equivale a afirmar que todas as instruções têm a mesma latência física. Escolha a medida de entrada e a operação dominante antes de contar.

Para um vetor de n elementos, um laço que inspeciona cada posição realiza n inspeções. Um laço interno cujo limite depende do índice externo não deve ser analisado apenas multiplicando limites máximos.

## Exemplo resolvido: pares distintos

```c
for (size_t i = 0; i < n; ++i)
    for (size_t j = i + 1; j < n; ++j)
        /* processar o par (i,j) */;
```

O número de pares é (n-1)+(n-2)+...+1 = n(n-1)/2. Para n=4, existem seis pares. Se o processamento de cada par custa tempo constante, o custo é Θ(n²). O espaço auxiliar dos índices é Θ(1), excluindo armazenamento da entrada e de eventual saída.

## Definições assintóticas

Para funções não negativas a partir de algum ponto:

- f pertence a O(g) se existem c>0 e n0 tais que f(n) <= c g(n) para todo n>=n0.
- f pertence a Ω(g) se existem c>0 e n0 tais que f(n) >= c g(n) para todo n>=n0.
- f pertence a Θ(g) quando satisfaz ambos os limites.

Para f(n)=3n²+2n+1 e n>=1, temos 3n² <= f(n) <= 6n². Escolhendo c1=3, c2=6 e n0=1, demonstramos Θ(n²). O limite superior O(n³) também é verdadeiro, mas menos informativo.

## Casos de execução

Melhor e pior caso são mínimo e máximo de custo entre entradas de mesmo tamanho. Caso médio requer uma distribuição de probabilidade explícita. Na busca linear com chave presente uniformemente distribuída, o número esperado de inspeções é (n+1)/2; com chave ausente, são n. Não confunda O com pior caso nem Ω com melhor caso: são relações entre funções.

## Crescimento e comparação

| n | log2(n) | n | n log2(n) | n² |
| --- | --- | --- | --- | --- |
| 16 | 4 | 16 | 64 | 256 |
| 64 | 6 | 64 | 384 | 4096 |
| 256 | 8 | 256 | 2048 | 65536 |

As constantes e o custo de preparação podem inverter a preferência para entradas pequenas. A análise assintótica descreve tendências, não tempos absolutos. Compare medições com contagens de operações, mantendo ambiente e entradas controlados.

## Espaço e custo amortizado

Espaço auxiliar exclui a entrada e, conforme a convenção declarada, a saída. A pilha de chamadas deve ser contabilizada. Uma sequência de inserções em vetor com capacidade dobrada copia no máximo uma soma geométrica proporcional ao número de inserções. Isso fornece custo amortizado O(1) por inserção, embora uma inserção individual possa custar Θ(n). Não se trata de média probabilística.

## Referências complementares

- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.
- KLEINBERG, J.; TARDOS, E. Algorithm Design. 2005.
