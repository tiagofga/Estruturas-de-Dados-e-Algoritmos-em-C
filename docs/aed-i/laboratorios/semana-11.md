# Laboratório 11 - Métodos de busca

[Percurso AED I](../README.md) · [Aula](../aulas/semana-11.md) · [Notas de aula](../notas-de-aula/semana-11.md) · [Estudo guiado](../estudos-guiados/semana-11.md) · [Laboratório](../laboratorios/semana-11.md) · [Atividades](../atividades/semana-11.md)

Referência: [MetodosBusca](../../MetodosBusca.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Objetivo

Comparar busca linear e binária por contagem de comparações.

## Exemplo reproduzível

Salve como `semana-11.c`. Exemplo independente, com argumentos válidos salvo casos explicitamente testados.

```c
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

int linear(const int *v, size_t n, int x, size_t *c) {
    *c = 0;
    for (size_t i = 0; i < n; ++i) {
        ++*c; if (v[i] == x) return 1;
    }
    return 0;
}
int binaria(const int *v, size_t n, int x, size_t *c) {
    size_t lo = 0, hi = n; *c = 0;
    while (lo < hi) {
        size_t m = lo + (hi-lo)/2; ++*c;
        if (v[m] == x) return 1;
        if (v[m] < x) lo = m+1; else hi = m;
    }
    return 0;
}

int main(void) {
    int v[] = {1,3,5,7,9,11,13,15};
    size_t a,b;
    assert(linear(v,8,15,&a) && binaria(v,8,15,&b));
    assert(a == 8 && b == 3);
    assert(!linear(v,8,4,&a) && !binaria(v,8,4,&b));
    assert(!binaria(NULL,0,4,&b));
    int dup[]={-2,0,0,4};
    for(int k=-3;k<=5;++k) assert(linear(dup,4,k,&a)==binaria(dup,4,k,&b));
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-11.c -o semana-11
./semana-11
```

Resultado esperado: saída vazia e código zero.

## Extensões

1. Testar chaves ausentes, duplicadas e extremos.
2. Medir visitas para n=16,32,64,128.
3. Comparar custo de ordenar mais consultas com consultas lineares.

## Entrega

Código, testes e análise de complexidade; preserve módulos originais.

## Contrato adicional

O contador de visitas deve ser válido; busca binária exige vetor ordenado.

## Roteiro supervisionado (100 minutos)

- 15 min: prever resultados e contagens.
- 25 min: executar o exemplo original com sanitizers.
- 30 min: implementar lower bound e instrumentar inspeções.
- 20 min: testar casos-limite e comparar previsões.
- 10 min: registrar evidências e justificar complexidade.
