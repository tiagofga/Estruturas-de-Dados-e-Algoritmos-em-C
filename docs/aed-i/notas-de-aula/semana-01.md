# Notas de aula 01 - C e ambiente de desenvolvimento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [Makefiles](../../Makefiles.md).


**Encontro 1:** seções 1-2 (motivação e cadeia de tradução). **Encontro 2:** seções 3-9 (interfaces, contratos, corretude, complexidade e testes). O laboratório é realizado separadamente.

## 1. Motivação e pré-requisitos

Uma estrutura de dados não é apenas uma representação de valores: é um conjunto de operações cujo comportamento depende da representação, dos contratos e do custo computacional. Antes de implementar listas ou árvores, precisamos dominar a transformação de código C em um executável e distinguir a correção sintática da correção algorítmica. Nesta semana, a soma de um vetor funciona como problema mínimo para estudar essas dimensões sem introduzir alocação dinâmica prematuramente.

Espera-se familiaridade inicial com variáveis, expressões, condicionais e laços. Ao final, o estudante deverá explicar as etapas de tradução, separar interfaces de implementações, especificar contratos de funções, rastrear um algoritmo, justificar sua corretude e medir seu custo por contagem de operações.

## 2. Da fonte ao executável

Em uma cadeia GCC típica, o pré-processador expande diretivas como include e define. A compilação traduz a unidade de tradução para código de montagem; o montador produz código objeto relocável. O ligador combina objetos e bibliotecas, resolvendo referências a símbolos e realizando relocações. O carregador do sistema operacional prepara o processo para execução. Essas etapas descrevem uma cadeia de ferramentas usual, não uma exigência de que todo compilador produza arquivos intermediários físicos.

![Fluxo de compilação e ligação](../../assets/images/fundamentos/compilacao.svg)

| Etapa | Comando ilustrativo | Produto |
|---|---|---|
| Pré-processamento | gcc -E soma.c -o soma.i | Fonte pré-processada |
| Compilação | gcc -S soma.i -o soma.s | Assembly |
| Montagem | gcc -c soma.s -o soma.o | Objeto |
| Ligação | gcc main.o soma.o -o programa | Executável |

A opção -c encerra o processo antes da ligação. Assim, uma chamada a uma função declarada, mas não definida nos objetos fornecidos, pode compilar corretamente e falhar no linker. Um erro de tipo detectável durante a tradução é diferente de uma referência indefinida. Um programa que produz uma soma errada pode atravessar todas essas etapas sem diagnóstico.

### Exemplo resolvido 1 - Diagnóstico

Considere main.c que inclui soma.h e chama soma. Se gcc -c main.c funciona, mas gcc main.o -o programa falha com undefined reference to soma, a hipótese inicial é ausência do objeto que contém a definição. Compile soma.c separadamente e ligue ambos. Se o protótipo estiver incorreto, corrija a interface antes de tentar resolver a ligação. Não trate todos os erros como falhas de compilação.

## 3. Interface, implementação e contratos

Um cabeçalho declara a interface compartilhada. O arquivo de implementação contém a definição. Guardas de inclusão evitam processamento repetido do mesmo cabeçalho dentro de uma unidade de tradução.

```c
#ifndef SOMA_H
#define SOMA_H
#include <stddef.h>
int soma(const int *v, size_t n);
#endif
```

O qualificador const impede modificações dos elementos por meio de v nesta função; não garante que o objeto seja imutável por outros acessos. size_t representa tamanhos e índices não negativos, mas sua aritmética sem sinal exige cuidado com subtrações e limites.

Contrato de soma:

- Pré-condição: se n > 0, v aponta para pelo menos n elementos int legíveis; todas as somas parciais, na ordem de processamento, são representáveis em int.
- Para n = 0, admite-se v igual a NULL, pois nenhum elemento será acessado.
- Pós-condição: o resultado é a soma matemática dos n elementos e o vetor não é modificado.

A exigência sobre somas parciais é mais forte que exigir apenas que o resultado final caiba em int. Em C, overflow de inteiro com sinal tem comportamento indefinido. Não se deve confiar em retorno circular ou em um resultado observado numa execução específica.

## 4. Vetores e limites

Um vetor de n elementos possui índices válidos de zero a n−1 quando n é positivo. Os elementos ocupam posições contíguas; o endereço do elemento i é obtido a partir do início com deslocamento i vezes sizeof(int), em bytes, dentro do objeto válido. A expressão v[i] equivale a *(v+i). Uma função que recebe um ponteiro não recupera automaticamente o comprimento do vetor; por isso n integra a interface.

O operador sizeof aplicado ao vetor no escopo de sua declaração permite calcular sua quantidade de elementos. Aplicado ao parâmetro ponteiro, fornece o tamanho do ponteiro, não o do vetor original. O limite i < n evita acessar v[n]. O caso vazio deve ser tratado sem desreferenciar v.

## 5. Algoritmo e implementação

```text
s ← 0
para i de 0 até n−1:
    s ← s + v[i]
retorne s
```

```c
#include <stddef.h>
int soma(const int *v, size_t n) {
    int s = 0;
    for (size_t i = 0; i < n; ++i) {
        s += v[i];
    }
    return s;
}
```

A implementação é intencionalmente simples e depende do contrato anterior. Não é uma API que detecta overflow ou valida a extensão de um objeto apontado. Uma interface de produção pode retornar um estado de erro e usar um parâmetro de saída; a detecção de overflow deve ocorrer antes da adição.

### Exemplo resolvido 2 - Rastreamento

| Iteração | Elemento | Acumulador antes | Acumulador depois |
|---|---:|---:|---:|
| 0 | 2 | 0 | 2 |
| 1 | 3 | 2 | 5 |
| 2 | 4 | 5 | 9 |

Para o vetor vazio, nenhuma iteração ocorre e o resultado é zero, elemento neutro da adição. Para [-4, 0, 2], as somas parciais são -4, -4 e -2. Valores negativos não alteram a estrutura do algoritmo.

## 6. Demonstração de corretude

O invariante do laço é: no início da iteração de índice i, s é a soma dos primeiros i elementos. A prova utiliza três etapas.

**Inicialização.** Antes da primeira iteração, i = 0 e s = 0, que é a soma vazia.

**Manutenção.** Suponha o invariante verdadeiro para i e i < n. A adição de v[i] produz a soma dos primeiros i+1 elementos. A atualização do índice estabelece o invariante para a próxima iteração. O contrato assegura acesso válido e adição representável.

**Término.** A quantidade n−i diminui uma unidade a cada iteração e é não negativa enquanto o laço executa. Ao terminar, i = n; pelo invariante, s é a soma de todos os elementos. Assim, sob as pré-condições, o algoritmo termina e satisfaz a pós-condição.

A prova não depende dos valores concretos do vetor. Testes verificam instâncias particulares; o invariante justifica a família de entradas admitidas.

## 7. Análise de complexidade

No modelo de custo unitário para operações sobre int e size_t, o laço executa n adições, n incrementos e n+1 verificações da condição. Há também inicializações e retorno de custo constante. Uma expressão de custo possível é T(n) = a·n + b, com a positivo e b constante. Portanto, T(n) pertence a Θ(n).

O espaço auxiliar é Θ(1): acumulador e índice ocupam quantidade fixa de memória, independentemente de n. O vetor de entrada ocupa Θ(n), mas não integra o espaço auxiliar. A distinção evita confundir memória total com memória adicional utilizada pelo algoritmo.

### Exemplo resolvido 3 - Comparação

Para n = 4, há quatro adições e cinco testes da condição. Para n = 8, oito adições e nove testes. A duplicação da entrada duplica o número de adições, mas não implica exatamente duplicar o tempo medido: custos fixos, cache, otimização e ruído do sistema interferem.

Uma alternativa recursiva que soma o primeiro elemento ao resultado da soma do restante também executa Θ(n) operações, mas pode consumir Θ(n) frames de pilha. A ordem de associação muda e, com inteiros de tamanho limitado, as hipóteses de representabilidade precisam ser revistas. A versão iterativa é preferível neste caso por usar espaço auxiliar constante.

## 8. Testes e ferramentas de diagnóstico

Compile com C11, avisos habilitados e informações de depuração. O laboratório utiliza AddressSanitizer e UndefinedBehaviorSanitizer para detectar classes de acessos inválidos e comportamento indefinido durante a execução. Essas ferramentas não demonstram ausência de erros em entradas não exercitadas. Avisos tratados como erros ajudam a manter disciplina de compilação, mas não substituem testes nem provas.

Uma matriz mínima inclui vetor vazio, unitário, positivos, negativos, zeros e valores próximos dos limites representáveis, sempre respeitando o contrato. Um teste de entrada fora do contrato não deve exigir um resultado numérico específico da implementação original. Para estudar overflow, crie uma variante com detecção explícita e teste seu estado de erro.

## 9. Aplicações e síntese

A mesma estrutura de percurso aparece em contagem de ocorrências, busca linear, cálculo de estatísticas e inspeção de registros. Ao substituir o acumulador por uma estrutura mais rica, surgem novos invariantes. Ao modificar o acesso aos elementos, surgem custos de memória e localidade. A separação entre interface e implementação será essencial quando os vetores forem substituídos por listas ou árvores.

O estudante deve conseguir explicar por que um programa compilável pode estar incorreto, por que n faz parte da interface, quais entradas são válidas e como a prova do laço estabelece o resultado. Prossiga para o laboratório e as atividades antes de avançar para alocação dinâmica.

## Referências

- King, K. N. C Programming: A Modern Approach. 2. ed. W. W. Norton, 2008. Vetores, funções, ponteiros e programas com múltiplos arquivos.
- Cormen, T. H. et al. Introduction to Algorithms. 4. ed. MIT Press, 2022. Invariantes e análise de algoritmos.
- ISO/IEC 9899:2011. Programming Languages - C. Semântica de expressões, vetores e tradução.
- [GCC - Overall Options](https://gcc.gnu.org/onlinedocs/gcc/Overall-Options.html).
- [GNU Make Manual](https://www.gnu.org/software/make/manual/).
