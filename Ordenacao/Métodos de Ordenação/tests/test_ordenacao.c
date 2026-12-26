#include "ordenacao.h"

#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define PASS(nome) printf("  [OK] %s\n", nome)

/* ------------------------------------------------------------------ */
/* Helpers                                                             */
/* ------------------------------------------------------------------ */

static int vetor_ordenado(const int *v, size_t n) {
    for (size_t i = 1U; i < n; ++i) {
        if (v[i - 1U] > v[i]) {
            return 0;
        }
    }
    return 1;
}

/* ------------------------------------------------------------------ */
/* Testes de ordenação                                                 */
/* ------------------------------------------------------------------ */

static void testar_metodo(OrdenacaoMetodo metodo) {
    int v1[] = {5, 3, 8, 1, 9, 2, 7, 4, 6};
    const size_t n1 = sizeof(v1) / sizeof(v1[0]);
    assert(ordenacao_ordenar_seguro(v1, n1, metodo) == ORDENACAO_SUCESSO);
    assert(vetor_ordenado(v1, n1));

    int v2[] = {9, 8, 7, 6, 5, 4, 3, 2, 1};
    const size_t n2 = sizeof(v2) / sizeof(v2[0]);
    assert(ordenacao_ordenar_seguro(v2, n2, metodo) == ORDENACAO_SUCESSO);
    assert(vetor_ordenado(v2, n2));

    int v3[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    const size_t n3 = sizeof(v3) / sizeof(v3[0]);
    assert(ordenacao_ordenar_seguro(v3, n3, metodo) == ORDENACAO_SUCESSO);
    assert(vetor_ordenado(v3, n3));

    int v4[] = {42};
    assert(ordenacao_ordenar_seguro(v4, 1U, metodo) == ORDENACAO_SUCESSO);
    assert(v4[0] == 42);

    int v5[] = {7, 7, 3, 3, 1};
    const size_t n5 = sizeof(v5) / sizeof(v5[0]);
    assert(ordenacao_ordenar_seguro(v5, n5, metodo) == ORDENACAO_SUCESSO);
    assert(vetor_ordenado(v5, n5));

    ordenacao_ordenar(NULL, 5U, metodo);
    assert(ordenacao_ordenar_seguro(v1, 0U, metodo) == ORDENACAO_SUCESSO);
}

static void test_bubble(void) {
    testar_metodo(ORDENACAO_BUBBLE);
    PASS("test_bubble");
}

static void test_insertion(void) {
    testar_metodo(ORDENACAO_INSERTION);
    PASS("test_insertion");
}

static void test_selection(void) {
    testar_metodo(ORDENACAO_SELECTION);
    PASS("test_selection");
}

static void test_merge(void) {
    testar_metodo(ORDENACAO_MERGE);
    PASS("test_merge");
}

static void test_quick(void) {
    testar_metodo(ORDENACAO_QUICK);
    PASS("test_quick");
}

static int comparar_int(const void *a, const void *b) {
    const int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

/* Compara também o multiconjunto de valores, e não apenas a ordem. */
static void conferir_ordenacao(int *v, size_t n, OrdenacaoMetodo metodo) {
    int *referencia = malloc(n * sizeof(*referencia));
    assert(referencia != NULL);
    memcpy(referencia, v, n * sizeof(*v));
    qsort(referencia, n, sizeof(*referencia), comparar_int);
    assert(ordenacao_ordenar_seguro(v, n, metodo) == ORDENACAO_SUCESSO);
    for (size_t i = 0U; i < n; ++i) {
        assert(v[i] == referencia[i]);
    }
    free(referencia);
}

static void testar_regressao(OrdenacaoMetodo metodo) {
    int extremos[] = {INT_MAX, INT_MIN, 0, INT_MAX, -1, INT_MIN};
    int par[] = {2, 1};
    conferir_ordenacao(extremos, sizeof(extremos) / sizeof(extremos[0]), metodo);
    conferir_ordenacao(par, sizeof(par) / sizeof(par[0]), metodo);

    /* Exaustivo: vetores de 1 a 8 elementos com valores -1, 0 e 1. */
    for (size_t n = 1U, casos = 3U; n <= 8U; ++n, casos *= 3U) {
        for (size_t caso = 0U; caso < casos; ++caso) {
            int v[8];
            size_t codigo = caso;
            for (size_t i = 0U; i < n; ++i) {
                v[i] = (int)(codigo % 3U) - 1;
                codigo /= 3U;
            }
            conferir_ordenacao(v, n, metodo);
        }
    }

    const size_t n = 100000U;
    int *v = malloc(n * sizeof(*v));
    assert(v != NULL);
    uint32_t estado = 42U;
    for (unsigned perfil = 0U; perfil < 5U; ++perfil) {
        for (size_t i = 0U; i < n; ++i) {
            switch (perfil) {
                case 0U: v[i] = 7; break;
                case 1U: v[i] = (int)(i % 5U) - 2; break;
                case 2U: v[i] = (int)i; break;
                case 3U: v[i] = (int)(n - i); break;
                default:
                    estado = estado * UINT32_C(1664525) + UINT32_C(1013904223);
                    v[i] = (int)(estado % UINT32_C(1000000));
                    break;
            }
        }
        conferir_ordenacao(v, n, metodo);
    }
    free(v);
}

static void test_quick_regressao(void) {
    testar_regressao(ORDENACAO_QUICK);
    PASS("test_quick_regressao");
}

static void test_merge_regressao(void) {
    testar_regressao(ORDENACAO_MERGE);
    PASS("test_merge_regressao");
}

static void test_status_e_compatibilidade(void) {
    int v[] = {3, 1, 2};
    const int original[] = {3, 1, 2};
    assert(ordenacao_ordenar_seguro(v, 3U, (OrdenacaoMetodo)99) == ORDENACAO_ERRO_ARGUMENTO);
    assert(ordenacao_ordenar_seguro(NULL, 0U, (OrdenacaoMetodo)99) == ORDENACAO_ERRO_ARGUMENTO);
    assert(ordenacao_ordenar_seguro(v, SIZE_MAX, ORDENACAO_MERGE) == ORDENACAO_ERRO_ARGUMENTO);
    assert(memcmp(v, original, sizeof(v)) == 0);

    /* Compatibilidade: ponteiro para função com a assinatura anterior. */
    void (*legado)(int *, size_t, OrdenacaoMetodo) = ordenacao_ordenar;
    legado(v, 3U, (OrdenacaoMetodo)99);
    legado(NULL, 3U, ORDENACAO_MERGE);
    assert(memcmp(v, original, sizeof(v)) == 0);
    legado(v, 3U, ORDENACAO_MERGE);
    assert(v[0] == 1 && v[1] == 2 && v[2] == 3);
    PASS("test_status_e_compatibilidade");
}

static void test_heap(void) {
    testar_metodo(ORDENACAO_HEAP);
    PASS("test_heap");
}

/* ------------------------------------------------------------------ */
/* Testes de metadados                                                 */
/* ------------------------------------------------------------------ */

static void test_complexidade(void) {
    assert(strcmp(ordenacao_complexidade(ORDENACAO_BUBBLE),
                  "Bubble: O(n) melhor, O(n^2) medio/pior, O(1) espaco, estavel.") == 0);
    assert(strcmp(ordenacao_complexidade(ORDENACAO_INSERTION),
                  "Insertion: O(n) melhor, O(n^2) medio/pior, O(1) espaco, estavel.") == 0);
    assert(strcmp(ordenacao_complexidade(ORDENACAO_SELECTION),
                  "Selection: O(n^2) todos os casos, O(1) espaco, nao estavel.") == 0);
    assert(strcmp(ordenacao_complexidade(ORDENACAO_MERGE),
                  "Merge: O(n log n) todos os casos, O(n) espaco extra, estavel.") == 0);
    assert(strcmp(ordenacao_complexidade(ORDENACAO_QUICK),
                  "Quick: O(n) melhor, O(n log n) medio, O(n^2) pior, O(log n) espaco extra no pior caso, nao estavel.") == 0);
    assert(strcmp(ordenacao_complexidade(ORDENACAO_HEAP),
                  "Heap: O(n log n) todos os casos, O(1) espaco extra, nao estavel.") == 0);
    assert(strcmp(ordenacao_complexidade((OrdenacaoMetodo)99), "Metodo de ordenacao invalido.") == 0);
    PASS("test_complexidade");
}

static void test_nome(void) {
    assert(strcmp(ordenacao_nome(ORDENACAO_BUBBLE),    "Bubble Sort")    == 0);
    assert(strcmp(ordenacao_nome(ORDENACAO_INSERTION), "Insertion Sort") == 0);
    assert(strcmp(ordenacao_nome(ORDENACAO_SELECTION), "Selection Sort") == 0);
    assert(strcmp(ordenacao_nome(ORDENACAO_MERGE),     "Merge Sort")     == 0);
    assert(strcmp(ordenacao_nome(ORDENACAO_QUICK),     "Quick Sort")     == 0);
    assert(strcmp(ordenacao_nome(ORDENACAO_HEAP),      "Heap Sort")      == 0);
    assert(strcmp(ordenacao_nome((OrdenacaoMetodo)99), "Desconhecido")   == 0);
    PASS("test_nome");
}

/* ------------------------------------------------------------------ */
/* main                                                                */
/* ------------------------------------------------------------------ */

int main(void) {
    printf("=== Testes: Métodos de Ordenação ===\n");
    test_bubble();
    test_insertion();
    test_selection();
    test_merge();
    test_merge_regressao();
    test_status_e_compatibilidade();
    test_quick();
    test_quick_regressao();
    test_heap();
    test_complexidade();
    test_nome();
    printf("Todos os testes passaram.\n");
    return 0;
}
