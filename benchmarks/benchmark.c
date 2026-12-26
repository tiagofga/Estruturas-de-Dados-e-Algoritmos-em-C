#include "algoritmos_grafos.h"
#include "avl.h"
#include "ordenacao.h"
#include "tabela_hash.h"
#include "comum/memoria_segura.h"

#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define BENCH_SIZE 5000

static double elapsed_ms(clock_t start, clock_t end) {
    return ((double)(end - start) * 1000.0) / (double)CLOCKS_PER_SEC;
}

static void bench_avl(void) {
    AVLNo *raiz = NULL;
    clock_t start = clock();
    for (int i = 0; i < BENCH_SIZE; ++i) {
        raiz = avl_inserir(raiz, i);
    }
    for (int i = 0; i < BENCH_SIZE; ++i) {
        (void)avl_buscar(raiz, i);
    }
    for (int i = 0; i < BENCH_SIZE; i += 2) {
        raiz = avl_remover(raiz, i);
    }
    clock_t end = clock();
    printf("AVL,%d,insert+search+remove_half,%.3f\n", BENCH_SIZE, elapsed_ms(start, end));
    avl_destruir(raiz);
}

static void bench_tabela_hash(void) {
    TabelaHash *tabela = tabela_hash_criar(10007U);
    if (tabela == NULL) {
        fprintf(stderr, "failed to create hash table\n");
        return;
    }

    clock_t start = clock();
    for (int i = 0; i < BENCH_SIZE; ++i) {
        (void)tabela_hash_inserir(tabela, i, i * 2);
    }
    for (int i = 0; i < BENCH_SIZE; ++i) {
        int valor = 0;
        (void)tabela_hash_buscar(tabela, i, &valor);
    }
    for (int i = 0; i < BENCH_SIZE; i += 2) {
        (void)tabela_hash_remover(tabela, i);
    }
    clock_t end = clock();
    printf("TabelaHash,%d,insert+search+remove_half,%.3f\n", BENCH_SIZE, elapsed_ms(start, end));
    tabela_hash_destruir(tabela);
}

static void bench_kruskal(void) {
    const size_t vertices = 200U;
    const size_t edges = vertices * 3U;
    ArestaPeso *arestas = memoria_alocar_vetor(edges, sizeof(*arestas));
    ArestaPeso *mst = memoria_alocar_vetor(vertices - 1U, sizeof(*mst));
    if (arestas == NULL || mst == NULL) {
        free(arestas);
        free(mst);
        fprintf(stderr, "failed to allocate graph benchmark\n");
        return;
    }

    for (size_t i = 0U; i < edges; ++i) {
        arestas[i].origem = i % vertices;
        arestas[i].destino = (i * 37U + 1U) % vertices;
        if (arestas[i].origem == arestas[i].destino) {
            arestas[i].destino = (arestas[i].destino + 1U) % vertices;
        }
        arestas[i].peso = (int)((i * 17U) % 1000U) + 1;
    }

    size_t quantidade = 0U;
    int peso_total = 0;
    clock_t start = clock();
    int ok = kruskal(vertices, arestas, edges, mst, vertices - 1U, &quantidade, &peso_total);
    clock_t end = clock();
    printf("Kruskal,%zu,mst_edges_%zu_ok_%d,%.3f\n", vertices, edges, ok, elapsed_ms(start, end));

    free(arestas);
    free(mst);
}

static int comparar_int(const void *a, const void *b) {
    const int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static int bench_quick(size_t n, unsigned perfil) {
    static const char *const nomes[] = {
        "equal", "few_unique", "ascending", "descending", "pseudo_random"
    };
    int *v = memoria_alocar_vetor(n, sizeof(*v));
    int *referencia = memoria_alocar_vetor(n, sizeof(*referencia));
    if (v == NULL || referencia == NULL) {
        free(v);
        free(referencia);
        fprintf(stderr, "failed to allocate Quick Sort benchmark\n");
        return 0;
    }

    uint32_t estado = 42U;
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
    memcpy(referencia, v, n * sizeof(*v));
    qsort(referencia, n, sizeof(*referencia), comparar_int);

    const clock_t start = clock();
    ordenacao_ordenar(v, n, ORDENACAO_QUICK);
    const clock_t end = clock();

    for (size_t i = 0U; i < n; ++i) {
        if (v[i] != referencia[i]) {
            fprintf(stderr, "Quick Sort benchmark: incorrect result\n");
            free(v);
            free(referencia);
            return 0;
        }
    }
    printf("QuickSort,%zu,%s,%.3f\n", n, nomes[perfil], elapsed_ms(start, end));
    free(v);
    free(referencia);
    return 1;
}

int main(void) {
    puts("module,size,operation,time_ms");
    bench_avl();
    bench_tabela_hash();
    bench_kruskal();
    for (size_t n = 25000U; n <= 100000U; n *= 2U) {
        for (unsigned perfil = 0U; perfil < 5U; ++perfil) {
            if (!bench_quick(n, perfil)) {
                return EXIT_FAILURE;
            }
        }
    }
    return EXIT_SUCCESS;
}
