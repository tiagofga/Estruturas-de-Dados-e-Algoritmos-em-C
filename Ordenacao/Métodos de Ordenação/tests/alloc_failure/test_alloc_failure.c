#include "ordenacao.h"

#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* GNU ld --wrap=malloc: injeção de falha somente no executável de teste. */
static size_t chamadas;
static int falhar;

void *__real_malloc(size_t tamanho);

void *__wrap_malloc(size_t tamanho) {
    ++chamadas;
    return falhar ? NULL : __real_malloc(tamanho);
}

int main(void) {
    const int original[] = {9, 2, INT_MAX, -1, 2, INT_MIN, 0, 4};
    const int esperado[] = {INT_MIN, -1, 0, 2, 2, 4, 9, INT_MAX};
    int v[sizeof(original) / sizeof(original[0])];
    const size_t n = sizeof(v) / sizeof(v[0]);
    memcpy(v, original, sizeof(v));

    falhar = 1;
    assert(ordenacao_ordenar_seguro(NULL, 0U, ORDENACAO_MERGE) == ORDENACAO_SUCESSO);
    assert(ordenacao_ordenar_seguro(v, 1U, ORDENACAO_MERGE) == ORDENACAO_SUCESSO);
    assert(ordenacao_ordenar_seguro(NULL, n, ORDENACAO_MERGE) == ORDENACAO_ERRO_ARGUMENTO);
    assert(ordenacao_ordenar_seguro(v, SIZE_MAX, ORDENACAO_MERGE) == ORDENACAO_ERRO_ARGUMENTO);
    assert(chamadas == 0U);

    assert(ordenacao_ordenar_seguro(v, n, ORDENACAO_MERGE) == ORDENACAO_ERRO_MEMORIA);
    assert(chamadas == 1U);
    assert(memcmp(v, original, sizeof(v)) == 0);

    ordenacao_ordenar(v, n, ORDENACAO_MERGE);
    assert(chamadas == 2U);
    assert(memcmp(v, original, sizeof(v)) == 0);

    /* A nova API também funciona com métodos sem alocação dinâmica. */
    assert(ordenacao_ordenar_seguro(v, n, ORDENACAO_INSERTION) == ORDENACAO_SUCESSO);
    assert(chamadas == 2U);
    assert(memcmp(v, esperado, sizeof(v)) == 0);

    /* Nova tentativa: exatamente uma alocação, inclusive para várias
     * intercalações; o vetor deve conter a permutação ordenada.
     */
    memcpy(v, original, sizeof(v));
    falhar = 0;
    chamadas = 0U;
    assert(ordenacao_ordenar_seguro(v, n, ORDENACAO_MERGE) == ORDENACAO_SUCESSO);
    assert(chamadas == 1U);
    assert(memcmp(v, esperado, sizeof(v)) == 0);
    puts("  [OK] test_falha_merge_sort");
    return 0;
}
