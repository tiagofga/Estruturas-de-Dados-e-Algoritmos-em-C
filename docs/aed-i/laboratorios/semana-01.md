# Laboratório 01 — C e ambiente de desenvolvimento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [Makefiles](../../Makefiles.md).

## Objetivo

Distinguir compilação, ligação e execução; utilizar funções, vetores e testes.

## Exemplo reproduzível

Salve como `semana-01.c`.

```c
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>

int soma(const int *v, size_t n) {
    int s = 0;
    for (size_t i = 0; i < n; ++i) s += v[i];
    return s;
}

int main(void) {
    int v[] = {2, 3, 4};
    assert(soma(v, 3) == 9);
    assert(soma(NULL, 0) == 0);
    int negativos[] = {-4, 0, 2};
    assert(soma(negativos, 3) == -2);
    assert(soma(negativos, 1) == -4);
    return 0;
}
```

O exemplo pressupõe que as somas parciais cabem em int e que v aponta para n elementos quando n > 0.

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-01.c -o semana-01
./semana-01
```

Resultado esperado: saída vazia e código de retorno zero.

## Extensões

1. Separar a função em arquivo .c e declaração em .h.
2. Criar Makefile com alvos all, test e clean.
3. Adicionar testes para vetor unitário e valores negativos.

## Entrega

Código, testes, comandos executados e breve análise de complexidade. Não altere os módulos de referência.
