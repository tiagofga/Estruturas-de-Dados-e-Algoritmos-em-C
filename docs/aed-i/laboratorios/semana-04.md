# Laboratório 04 — TAD e encapsulamento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-04.md) · [Notas de aula](../notas-de-aula/semana-04.md) · [Estudo guiado](../estudos-guiados/semana-04.md) · [Laboratório](../laboratorios/semana-04.md) · [Atividades](../atividades/semana-04.md)

Referência: [TAD](../../TAD.md).

## Objetivo

Especificar contratos e invariantes; separar representação de interface.

## Exemplo reproduzível

Salve como `semana-04.c`.

```c
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>

typedef struct Contador Contador;
struct Contador { unsigned valor; };
Contador *criar(void) {
    Contador *c = malloc(sizeof *c);
    if (c) c->valor = 0;
    return c;
}
int incrementar(Contador *c) {
    if (!c || c->valor == UINT_MAX) return 0;
    ++c->valor;
    return 1;
}
unsigned consultar(const Contador *c) { return c->valor; }
void destruir(Contador *c) { free(c); }

int main(void) {
    Contador *c = criar();
    assert(c != NULL);
    assert(consultar(c) == 0);
    assert(incrementar(c));
    assert(consultar(c) == 1);
    assert(!incrementar(NULL));
    destruir(c);
    Contador *lim = criar();
    assert(lim);
    lim->valor = UINT_MAX;
    assert(!incrementar(lim) && consultar(lim) == UINT_MAX);
    destruir(lim);
    return 0;
}
```

Consultar exige objeto válido. O exemplo reúne interface e implementação para execução isolada; o laboratório exige separação real.

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-04.c -o semana-04
./semana-04
```

Resultado esperado: saída vazia e código de retorno zero.

## Extensões

1. Mover typedef e protótipos para contador.h.
2. Mover struct e funções para contador.c; compilar cliente separado.
3. Testar dois contadores independentes e documentar propriedade.

## Entrega

Código, testes, comandos executados e breve análise de complexidade. Não altere os módulos de referência.

## Roteiro supervisionado

- 15 min: especificar contratos e prever resultados.
- 25 min: executar o exemplo original.
- 30 min: separar interface e implementação e testar limites.
- 20 min: testar e comparar previsões.
- 10 min: registrar conclusões.
