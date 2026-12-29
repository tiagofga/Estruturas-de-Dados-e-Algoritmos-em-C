# Notas de aula 03 - Recursividade

[Percurso AED I](../README.md) · [Aula](../aulas/semana-03.md) · [Notas de aula](../notas-de-aula/semana-03.md) · [Estudo guiado](../estudos-guiados/semana-03.md) · [Laboratório](../laboratorios/semana-03.md) · [Atividades](../atividades/semana-03.md)

Referência: [Algoritmos](../../Algoritmos.md).


## 1. Definição e terminação

Recursividade é uma técnica em que uma função resolve uma instância por meio de chamadas a si própria, diretamente ou por outras funções. Uma definição recursiva precisa de casos base e de uma regra de redução. Para demonstrar terminação, escolha uma medida inteira não negativa que diminua estritamente a cada chamada.

### Exemplo resolvido: fatorial

Para n natural, 0! = 1 e n! = n × (n-1)!. A medida n diminui até zero.

```c
#include <stdint.h>
uint64_t fat(unsigned n) {
    return n == 0 ? 1 : n * fat(n - 1);
}
```

Contrato: n <= 20 para uint64_t. 20! cabe nesse tipo; 21! não cabe. O limite deve ser validado pelo chamador ou por uma interface que devolva um indicador de erro.

## 2. Registros de ativação

Cada chamada possui seus parâmetros, variáveis locais e informação de retorno. Em implementações usuais, chamadas ainda não concluídas ocupam registros de ativação na pilha. O padrão C não exige uma organização física específica nem garante eliminação de chamadas de cauda.

Para fat(3):

| Evento | Chamadas pendentes | Resultado |
| --- | --- | --- |
| Entrada | fat(3) | Aguardando |
| Descida | fat(3), fat(2) | Aguardando |
| Descida | fat(3), fat(2), fat(1) | Aguardando |
| Base | fat(3), fat(2), fat(1), fat(0) | 1 |
| Retorno | fat(3), fat(2), fat(1) | 1 |
| Retorno | fat(3), fat(2) | 2 |
| Retorno | fat(3) | 6 |

A profundidade máxima é quatro chamadas, incluindo a base. O número de multiplicações é três. Não confunda profundidade máxima com total de chamadas.

## 3. Tipos de recursividade

Recursividade direta ocorre quando uma função chama a si mesma. Na indireta, uma função chama outra que pode voltar à primeira. Uma chamada está em posição de cauda quando seu resultado é devolvido sem trabalho adicional. O fatorial anterior não é de cauda, pois resta uma multiplicação após o retorno.

Uma versão com acumulador pode ser de cauda, mas o compilador não é obrigado a reutilizar o registro de ativação. Para garantir espaço auxiliar constante no modelo usual, use um laço explícito.

## 4. Recorrências e árvores de chamadas

O tempo de uma função recursiva pode ser expresso em função do tamanho da entrada. Para fatorial, T(0)=c e T(n)=T(n-1)+d. Expandindo k vezes, T(n)=T(n-k)+kd. Com k=n, obtemos T(n)=c+nd, portanto Θ(n). A profundidade também é Θ(n).

### Exemplo resolvido: Fibonacci

F(0)=0, F(1)=1 e F(n)=F(n-1)+F(n-2). A implementação direta repete subproblemas. Para n=4, são nove chamadas: uma para 4, uma para 3, duas para 2, três para 1 e duas para 0.

A contagem satisfaz C(0)=C(1)=1 e C(n)=1+C(n-1)+C(n-2). Logo C(n)=2F(n+1)-1, com crescimento Θ(φⁿ), em que φ é a razão áurea. A profundidade é Θ(n), não exponencial, pois os ramos são executados sequencialmente. Uma versão iterativa mantém os dois últimos valores e custa Θ(n) tempo e Θ(1) espaço auxiliar, respeitados os limites numéricos.

## 5. Busca binária recursiva

O contrato exige vetor ordenado, intervalo semiaberto [lo,hi) válido e acesso somente quando lo < hi. O meio é lo+(hi-lo)/2, evitando overflow da soma direta. Se a chave for menor que v[m], apenas [lo,m) pode contê-la; se maior, apenas [m+1,hi). O intervalo vazio é a base.

```c
#include <stddef.h>
int busca(const int *v, size_t lo, size_t hi, int x) {
    if (lo == hi) return 0;
    size_t m = lo + (hi - lo) / 2;
    if (v[m] == x) return 1;
    if (x < v[m]) return busca(v, lo, m, x);
    return busca(v, m + 1, hi, x);
}
```

### Rastreamento resolvido

Para buscar 2 em [1,3,5,7]:

| Intervalo | Meio | Valor | Decisão |
| --- | --- | --- | --- |
| [0,4) | 2 | 5 | Esquerda |
| [0,2) | 1 | 3 | Esquerda |
| [0,1) | 0 | 1 | Direita |
| [1,1) | Não existe | Não existe | Ausente |

São três inspeções de elementos e quatro chamadas. Uma inspeção pode envolver dois testes relacionais no código C.

## 6. Prova de corretude

Use indução forte sobre n=hi-lo. Para n=0, não há elementos e retornar falso é correto. Suponha que a função seja correta para todo intervalo menor que n. Se o elemento central coincide com a chave, retornar verdadeiro é correto. Caso contrário, a ordenação exclui o ramo descartado. O ramo escolhido é estritamente menor, logo a hipótese de indução garante o resultado correto. A mesma redução prova terminação.

No pior caso T(n)=T(floor(n/2))+Θ(1), para n>0. Após k reduções o tamanho é no máximo floor(n/2^k). Assim o número de chamadas é Θ(log n) para n>=2. O espaço auxiliar é O(log n) sem eliminação de chamadas. A versão iterativa usa espaço auxiliar constante.

## 7. Outro exemplo: algoritmo de Euclides

```c
unsigned mdc(unsigned a, unsigned b) {
    return b == 0 ? a : mdc(b, a % b);
}
```

Para (48,18), as chamadas são (18,12), (12,6), (6,0), retornando 6. A identidade mdc(a,b)=mdc(b,a mod b) decorre da preservação dos divisores comuns. O resto é menor que b quando b>0, garantindo terminação. O custo em operações aritméticas é O(log min(a,b)) para entradas positivas maiores que um, considerando a divisão de inteiros de tamanho fixo como constante.

## 8. Escolha de implementação

| Problema | Recursiva | Alternativa |
| --- | --- | --- |
| Fatorial | Θ(n) espaço de pilha | Laço, Θ(1) espaço |
| Fibonacci ingênuo | Tempo exponencial | Laço, tempo linear |
| Busca binária | Profundidade logarítmica | Laço, espaço constante |
| Percurso de árvore | Expressa a estrutura naturalmente | Pilha explícita |

A recursividade é uma ferramenta de decomposição, não uma garantia de eficiência. Considere limites de entrada, profundidade, repetição de subproblemas e clareza do contrato.

## 9. Referências

- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
- KING, K. N. C Programming: A Modern Approach. 2. ed., 2008.
- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.

## Ilustração

![Redução do intervalo recursivo](../../assets/images/fundamentos/recursao.svg)

