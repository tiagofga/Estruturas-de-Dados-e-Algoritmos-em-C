# Laboratório 03 - Recursividade

[Percurso AED I](../README.md) · [Aula](../aulas/semana-03.md) · [Notas de aula](../notas-de-aula/semana-03.md) · [Estudo guiado](../estudos-guiados/semana-03.md) · [Laboratório](../laboratorios/semana-03.md) · [Atividades](../atividades/semana-03.md)

Referência: [Algoritmos](../../Algoritmos.md).

## Objetivo

Definir caso base, redução do problema e custo da pilha.

## Exemplo reproduzível

Salve como `semana-03.c`.

```c
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>

int busca(const int *v, size_t lo, size_t hi, int x) {
    if (lo == hi) return 0;
    size_t m = lo + (hi - lo) / 2;
    if (v[m] == x) return 1;
    if (x < v[m]) return busca(v, lo, m, x);
    return busca(v, m + 1, hi, x);
}

int main(void) {
    int v[] = {1, 3, 5, 7};
    assert(busca(v, 0, 4, 5));
    assert(!busca(v, 0, 4, 2));
    assert(!busca(NULL, 0, 0, 2));
    assert(busca(v, 0, 4, 1) && busca(v, 0, 4, 7));
    assert(!busca(v, 0, 4, 8));
    return 0;
}
```

Contrato: 0 ≤ lo ≤ hi ≤ tamanho do vetor; vetor ordenado em ordem crescente.

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-03.c -o semana-03
./semana-03
```

Resultado esperado: saída vazia e código de retorno zero.

## Extensões

1. Implementar fatorial com limite explícito para evitar overflow.
2. Implementar busca binária iterativa.
3. Comparar profundidade e número de comparações.

## Entrega

Código, testes, comandos executados e breve análise de complexidade. Não altere os módulos de referência.

## Roteiro supervisionado (100 minutos)

- 15 min: prever resultados e contratos.
- 25 min: compilar e executar o exemplo.
- 30 min: implementar fatorial limitado e busca iterativa .
- 20 min: testar casos-limite com sanitizers e registrar contagens.
- 10 min: discutir resultados e entregar evidências.

## Matriz de testes

| Caso | Resultado esperado |
| --- | --- |
| Intervalo vazio | Ausente |
| Primeiro e último elemento | Encontrado |
| Chave intermediária ausente | Ausente |
| Fatorial 0 e 20 | Resultado representável |
| Fatorial 21 | Rejeição pela interface |
