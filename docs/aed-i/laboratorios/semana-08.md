# Laboratório 08 - Listas duplas e circulares

[Percurso AED I](../README.md) · [Aula](../aulas/semana-08.md) · [Notas de aula](../notas-de-aula/semana-08.md) · [Estudo guiado](../estudos-guiados/semana-08.md) · [Laboratório](../laboratorios/semana-08.md) · [Atividades](../atividades/semana-08.md)

Referência: [ListasEncadeadas](../../ListasEncadeadas.md) · [Lista temática](../../exercicios/01-listas.md).

## Objetivo

Verificar reciprocidade de ligações e condição de término circular.

## Exemplo reproduzível

Salve como `semana-08.c`. O exemplo é independente dos módulos originais e pressupõe argumentos válidos, salvo as falhas explicitamente testadas.

```c
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct No { int valor; struct No *ant, *prox; } No;
void ligar(No *a, No *b) { a->prox = b; b->ant = a; }
size_t contar_ciclo(const No *h) {
    if (!h) return 0;
    const No *p = h;
    size_t n = 0;
    do { ++n; p = p->prox; } while (p != h);
    return n;
}

int main(void) {
    No a = {10, NULL, NULL}, b = {20, NULL, NULL};
    No c = {30, NULL, NULL};
    ligar(&a, &b); ligar(&b, &c); ligar(&c, &a);
    assert(contar_ciclo(&a) == 3);
    assert(a.ant == &c && b.ant == &a);
    ligar(&a, &c);
    b.ant = b.prox = NULL;
    assert(contar_ciclo(&a) == 2);
    assert(c.ant == &a && c.prox == &a);
    assert(contar_ciclo(NULL) == 0);
    ligar(&a, &a);
    assert(contar_ciclo(&a) == 1 && a.ant == &a);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-08.c -o semana-08
./semana-08
```

Resultado esperado: saída vazia e código zero, com memória suficiente.

## Extensões

1. Testar ciclo unitário com ambos os ponteiros para o próprio nó.
2. Implementar percurso reverso com retorno à origem.
3. Projetar interface de lista circular e descrever casos vazio, unitário e remoção; módulo completo a desenvolver.

## Entrega

Código, testes, comandos e análise de complexidade. Não altere os módulos originais.

## Contrato adicional

Os nós devem formar um ciclo fechado com ligações recíprocas; ligar exige dois nós válidos.

## Roteiro supervisionado (100 minutos)

- 15 min: prever estados e invariantes.
- 25 min: executar o exemplo original.
- 30 min: implementar religação e verificar reciprocidade.
- 20 min: testar casos-limite com sanitizers.
- 10 min: registrar resultados e justificar custos.
