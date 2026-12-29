# Laboratório 10 - Filas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-10.md) · [Notas de aula](../notas-de-aula/semana-10.md) · [Estudo guiado](../estudos-guiados/semana-10.md) · [Laboratório](../laboratorios/semana-10.md) · [Atividades](../atividades/semana-10.md)

Referência: [Fila](../../Fila.md) · [Lista temática](../../exercicios/02-pilhas-filas.md).

## Objetivo

Manter índices circulares e distinguir fila cheia de vazia.

## Exemplo reproduzível

Salve como `semana-10.c`. O exemplo é independente dos módulos originais e pressupõe argumentos válidos, salvo as falhas explicitamente testadas.

```c
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

enum { CAP = 3 };
typedef struct { int v[CAP]; size_t ini, fim, n; } Fila;
int entrar(Fila *f, int x) {
    if (f->n == CAP) return 0;
    f->v[f->fim] = x;
    f->fim = (f->fim + 1) % CAP; ++f->n;
    return 1;
}
int sair(Fila *f, int *x) {
    if (!f->n || !x) return 0;
    *x = f->v[f->ini];
    f->ini = (f->ini + 1) % CAP; --f->n;
    return 1;
}

int main(void) {
    Fila f = {0}; int x;
    assert(!sair(&f, &x));
    assert(entrar(&f, 10) && entrar(&f, 20) && entrar(&f, 30));
    assert(!entrar(&f, 40));
    assert(sair(&f, &x) && x == 10);
    assert(entrar(&f, 40));
    assert(sair(&f, &x) && x == 20);
    assert(sair(&f, &x) && x == 30);
    assert(sair(&f, &x) && x == 40);
    assert(!sair(&f, &x));
    assert(f.n == 0 && f.ini == f.fim);
    assert(entrar(&f, 99));
    assert(!sair(&f, NULL) && f.n == 1);
    assert(sair(&f, &x) && x == 99);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-10.c -o semana-10
./semana-10
```

Resultado esperado: saída vazia e código zero, com memória suficiente.

## Extensões

1. Simular atendimento com chegadas e saídas intercaladas.
2. Adicionar consulta à frente sem alterar estado.
3. Testar múltiplas voltas e comparar com API Fila do repositório.

## Entrega

Código, testes, comandos e análise de complexidade. Não altere os módulos originais.

## Contrato adicional

A fila deve estar inicializada, com n <= CAP e índices válidos.

## Roteiro supervisionado (100 minutos)

- 15 min: prever estados e contratos.
- 25 min: executar o exemplo original.
- 30 min: implementar front e testar retorno circular.
- 20 min: testar cheio, vazio e operações alternadas com sanitizers.
- 10 min: documentar resultados e custos.
