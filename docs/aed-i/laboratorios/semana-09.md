# Laboratório 09 - Pilhas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-09.md) · [Notas de aula](../notas-de-aula/semana-09.md) · [Estudo guiado](../estudos-guiados/semana-09.md) · [Laboratório](../laboratorios/semana-09.md) · [Atividades](../atividades/semana-09.md)

Referência: [Pilha](../../Pilha.md) · [Lista temática](../../exercicios/02-pilhas-filas.md).

## Objetivo

Aplicar LIFO e detectar expressões com delimitadores inválidos.

## Exemplo reproduzível

Salve como `semana-09.c`. O exemplo é independente dos módulos originais e pressupõe argumentos válidos, salvo as falhas explicitamente testadas.

```c
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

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

int main(void) {
    assert(balanceada("a[({b})]"));
    assert(balanceada(""));
    assert(!balanceada("([)]"));
    assert(!balanceada(")"));
    assert(!balanceada("("));
    char longa[66];
    for (size_t i = 0; i < 65; ++i) longa[i] = '(';
    longa[65] = '\0';
    assert(!balanceada(longa));
    char limite[129];
    for (size_t i=0; i<64; ++i) { limite[i]='('; limite[64+i]=')'; }
    limite[128]='\0';
    assert(balanceada(limite));
    assert(!balanceada(NULL));
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-09.c -o semana-09
./semana-09
```

Resultado esperado: saída vazia e código zero, com memória suficiente.

## Extensões

1. Testar capacidade máxima com expressão de 64 pares aninhados.
2. Distinguir erro de capacidade de expressão inválida por enum.
3. Reimplementar com a API Pilha e comparar os contratos.

## Entrega

Código, testes, comandos e análise de complexidade. Não altere os módulos originais.

## Contrato adicional

A entrada deve ser uma string terminada em NUL; profundidade superior a 64 é rejeitada.

## Roteiro supervisionado (100 minutos)

- 15 min: prever estados e contratos.
- 25 min: executar o exemplo original.
- 30 min: implementar top e testar delimitadores.
- 20 min: testar cheio, vazio e operações alternadas com sanitizers.
- 10 min: documentar resultados e custos.
