# Notas de aula 09 - Pilhas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-09.md) · [Notas de aula](../notas-de-aula/semana-09.md) · [Estudo guiado](../estudos-guiados/semana-09.md) · [Laboratório](../laboratorios/semana-09.md) · [Atividades](../atividades/semana-09.md)

Referência: [Pilha](../../Pilha.md) · [Lista temática](../../exercicios/02-pilhas-filas.md).

## Conceitos

A pilha remove o último item inserido. O módulo usa array alocado dinamicamente com capacidade fixa. O exemplo usa pilha local de 64 caracteres e aceita apenas delimitadores (), [] e {}; demais caracteres são ignorados. Exceder a capacidade retorna falha, mesmo que a expressão seja balanceada.

## Ilustração

![Pilha de delimitadores](../../assets/images/pilhas/lifo.svg)

## Pseudocódigo

```text
para cada caractere: se abertura, empilhe
se fechamento: rejeite pilha vazia ou topo incompatível; desempilhe
aceite se pilha vazia
```

## Exemplo em C

```c
int balanceada(const char *s) {
    char p[64]; size_t n = 0;
    if (!s) return 0;
    for (; *s; ++s) {
        char c = *s;
        if (c == '(' || c == '[' || c == '{') {
            if (n == sizeof p) return 0;
            p[n++] = c;
        } else if (c == ')' || c == ']' || c == '}') {
            char a = c == ')' ? '(' : c == ']' ? '[' : '{';
            if (!n || p[--n] != a) return 0;
        }
    }
    return n == 0;
}
```

## Rastreamento

([ ]) sem espaços relevantes: empilha (, empilha [, desempilha [, desempilha (.

## Complexidade

Tempo O(n), espaço auxiliar Θ(1) para limite fixo; versão sem limite fixo usa O(n).

## Semântica e representação

Uma pilha é um TAD cuja remoção devolve o elemento inserido mais recentemente entre os ainda presentes (LIFO). As operações fundamentais são push, pop, top e empty. O contrato de pop em pilha vazia deve indicar falha sem modificar o estado; um valor inteiro reservado não é um indicador de erro adequado quando todo int é um elemento válido.

Uma implementação por vetor mantém n elementos em v[0..n), com 0 <= n <= capacidade. O topo é v[n-1] quando n>0. Em uma implementação encadeada, o topo é a cabeça da lista. Inserção e remoção no topo exigem alterações constantes de ponteiros, excluindo custo do alocador.

## Implementação com capacidade fixa

```c
#include <stddef.h>
enum { CAP = 8 };
typedef struct { int v[CAP]; size_t n; } Pilha;

int push(Pilha *p, int x) {
    if (p->n == CAP) return 0;
    p->v[p->n++] = x;
    return 1;
}
int pop(Pilha *p, int *saida) {
    if (p->n == 0) return 0;
    *saida = p->v[--p->n];
    return 1;
}
```

Contrato: p aponta para pilha inicializada com n<=CAP; saida aponta para objeto modificável independente do estado da pilha. Inicialize com Pilha p={0}. A rejeição de overflow estrutural e underflow preserva o invariante. Uma pilha dinâmica pode crescer geometricamente, tornando push amortizado O(1), embora uma expansão isolada custe Θ(n).

| Operação | Estado da base ao topo | Retorno |
| --- | --- | --- |
| push(10) | [10] | sucesso |
| push(20) | [10,20] | sucesso |
| pop | [10] | 20 |
| pop | [] | 10 |
| pop | [] | falha |

## Validação de delimitadores

Percorra a expressão da esquerda para a direita. Empilhe cada abertura. Ao encontrar fechamento, rejeite se a pilha estiver vazia ou se o topo não corresponder ao tipo esperado; caso contrário, desempilhe. Aceite ao final somente se a pilha estiver vazia. Caracteres que não são delimitadores podem ser ignorados conforme o contrato.

Para ([{}]), os três primeiros símbolos são empilhados e os três últimos removem na ordem inversa. Para ([)], o primeiro fechamento encontra [ no topo e deve ser rejeitado. Contar aberturas e fechamentos não é suficiente para verificar aninhamento.

Invariante: após processar um prefixo válido, a pilha contém exatamente as aberturas ainda sem fechamento, na ordem em que ocorreram. Cada abertura acrescenta uma obrigação; cada fechamento válido resolve a última obrigação. A condição final garante que nenhuma obrigação permaneça.

Para uma expressão de comprimento n, o tempo é Θ(n) no pior caso e o espaço auxiliar é O(n). Com capacidade fixa, uma expressão sintaticamente válida pode exceder a capacidade; diferencie erro de sintaxe de insuficiência de armazenamento.

## Aplicações

Pilhas representam chamadas pendentes, desfazer operações, avaliação de expressões pós-fixas e busca em profundidade. Na avaliação pós-fixa, empilhe operandos; para operador binário, retire primeiro o operando direito e depois o esquerdo. Por exemplo, 8 3 - resulta em 5, não -5. Valide quantidade de operandos, divisão por zero e overflow.

## Referências complementares

- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.
- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
