# Laboratório 05 — Análise de algoritmos e complexidade

[Percurso AED I](../README.md) · [Aula](../aulas/semana-05.md) · [Notas de aula](../notas-de-aula/semana-05.md) · [Estudo guiado](../estudos-guiados/semana-05.md) · [Laboratório](../laboratorios/semana-05.md) · [Atividades](../atividades/semana-05.md)

Referência: [CustoComputacional](../../CustoComputacional.md).

## Objetivo

Contar operações, distinguir O, Ω e Θ e comparar crescimento.

## Exemplo reproduzível

Salve como `semana-05.c`.

```c
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>

size_t pares(size_t n) {
    size_t c = 0;
    for (size_t i = 0; i < n; ++i)
        for (size_t j = i + 1; j < n; ++j) ++c;
    return c;
}

int main(void) {
    assert(pares(0) == 0);
    assert(pares(1) == 0);
    assert(pares(4) == 6);
    assert(pares(8) == 28);
    for (size_t k = 0; k < 32; ++k)
        assert(pares(k) == (k ? k*(k-1)/2 : 0));
    return 0;
}
```

Usar n pequeno, com n(n−1)/2 representável em size_t; a função é instrumento didático, não rotina para entradas arbitrárias.

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-05.c -o semana-05
./semana-05
```

Resultado esperado: saída vazia e código de retorno zero.

## Extensões

1. Instrumentar laço linear e busca binária.
2. Gerar CSV com contagens para n=16,32,64,128.
3. Comparar contagem teórica e tempo medido, repetindo medições.

## Entrega

Código, testes, comandos executados e breve análise de complexidade. Não altere os módulos de referência.

## Roteiro supervisionado

- 15 min: especificar contratos e prever resultados.
- 25 min: executar o exemplo original.
- 30 min: instrumentar contagens para n=0, 1, 4, 8 e 16.
- 20 min: testar e comparar previsões.
- 10 min: registrar conclusões.
