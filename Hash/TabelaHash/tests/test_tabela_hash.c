#include "tabela_hash.h"

#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define PASS(nome) printf("  [OK] %s\n", nome)

static void test_criar_e_destruir(void) {
    TabelaHash *tabela = tabela_hash_criar(5U);
    assert(tabela != NULL);
    assert(tabela_hash_tamanho(tabela) == 0U);
    assert(tabela_hash_fator_carga(tabela) == 0.0);
    assert(tabela_hash_capacidade(tabela) == 5U);
    tabela_hash_destruir(tabela);
    PASS("test_criar_e_destruir");
}

static void test_inserir_buscar_atualizar(void) {
    TabelaHash *tabela = tabela_hash_criar(3U);
    int valor = 0;
    assert(tabela != NULL);
    assert(tabela_hash_inserir(tabela, 1, 10) == 1);
    assert(tabela_hash_inserir(tabela, 4, 40) == 1);
    assert(tabela_hash_buscar(tabela, 1, &valor) == 1);
    assert(valor == 10);
    assert(tabela_hash_buscar(tabela, 4, &valor) == 1);
    assert(valor == 40);
    assert(tabela_hash_inserir(tabela, 1, 11) == 1);
    assert(tabela_hash_tamanho(tabela) == 2U);
    assert(tabela_hash_buscar(tabela, 1, &valor) == 1);
    assert(valor == 11);
    tabela_hash_destruir(tabela);
    PASS("test_inserir_buscar_atualizar");
}

static void test_remover(void) {
    TabelaHash *tabela = tabela_hash_criar(2U);
    int valor = 0;
    assert(tabela != NULL);
    assert(tabela_hash_inserir(tabela, 1, 10) == 1);
    assert(tabela_hash_inserir(tabela, 3, 30) == 1);
    assert(tabela_hash_remover(tabela, 1) == 1);
    assert(tabela_hash_buscar(tabela, 1, &valor) == 0);
    assert(tabela_hash_tamanho(tabela) == 1U);
    assert(tabela_hash_remover(tabela, 99) == 0);
    tabela_hash_destruir(tabela);
    PASS("test_remover");
}

static void test_limite_carga_e_colisoes(void) {
    TabelaHash *tabela = tabela_hash_criar(4U);
    int valor = 0;
    assert(tabela != NULL);

    /* Com a função hash atual, 0, 2 e 6 colidem no balde 0. */
    assert(tabela_hash_inserir(tabela, 0, 10));
    assert(tabela_hash_inserir(tabela, 2, 20));
    assert(tabela_hash_inserir(tabela, 6, 30));
    assert(tabela_hash_capacidade(tabela) == 4U);
    assert(tabela_hash_fator_carga(tabela) == 0.75);

    assert(tabela_hash_inserir(tabela, 2, 21));
    assert(tabela_hash_capacidade(tabela) == 4U);
    assert(tabela_hash_tamanho(tabela) == 3U);

    /* Remoção no meio da cadeia, seguida de crescimento. */
    assert(tabela_hash_remover(tabela, 2));
    assert(!tabela_hash_contem(tabela, 2));
    assert(tabela_hash_buscar(tabela, 0, &valor) && valor == 10);
    assert(tabela_hash_buscar(tabela, 6, &valor) && valor == 30);
    assert(tabela_hash_inserir(tabela, 2, 22));
    assert(tabela_hash_inserir(tabela, INT_MIN, INT_MAX));
    assert(tabela_hash_capacidade(tabela) == 8U);
    assert(tabela_hash_tamanho(tabela) == 4U);
    assert(tabela_hash_buscar(tabela, 2, &valor) && valor == 22);
    assert(tabela_hash_buscar(tabela, 0, &valor) && valor == 10);
    assert(tabela_hash_buscar(tabela, 6, &valor) && valor == 30);
    assert(tabela_hash_buscar(tabela, INT_MIN, &valor) && valor == INT_MAX);
    tabela_hash_destruir(tabela);
    PASS("test_limite_carga_e_colisoes");
}

static void test_multiplos_redimensionamentos(void) {
    TabelaHash *tabela = tabela_hash_criar(1U);
    assert(tabela != NULL);
    size_t capacidade = 1U, crescimentos = 0U;
    int valor = 0;

    for (int i = -1000; i < 1000; ++i) {
        assert(tabela_hash_inserir(tabela, i, i * 3));
        const size_t atual = tabela_hash_capacidade(tabela);
        if (atual != capacidade) {
            assert(atual == capacidade * 2U);
            capacidade = atual;
            ++crescimentos;
            /* Verifica todos os pares após cada rehash. */
            for (int j = -1000; j <= i; ++j) {
                assert(tabela_hash_buscar(tabela, j, &valor) && valor == j * 3);
            }
        }
        assert(tabela_hash_tamanho(tabela) == (size_t)(i + 1001));
        assert(tabela_hash_fator_carga(tabela) <= 0.75);
    }
    assert(crescimentos > 1U);
    assert(tabela_hash_inserir(tabela, INT_MAX, INT_MIN));
    assert(tabela_hash_buscar(tabela, INT_MAX, &valor) && valor == INT_MIN);
    capacidade = tabela_hash_capacidade(tabela);

    for (int i = -1000; i < 1000; i += 2) {
        assert(tabela_hash_remover(tabela, i));
        assert(!tabela_hash_contem(tabela, i));
    }
    for (int i = -999; i < 1000; i += 2) {
        assert(tabela_hash_buscar(tabela, i, &valor) && valor == i * 3);
        assert(tabela_hash_inserir(tabela, i, -i));
        assert(tabela_hash_buscar(tabela, i, &valor) && valor == -i);
    }
    assert(tabela_hash_capacidade(tabela) == capacidade);
    assert(tabela_hash_tamanho(tabela) == 1001U);
    for (int i = -1000; i < 1000; i += 2) {
        assert(tabela_hash_inserir(tabela, i, i * 3));
    }
    assert(tabela_hash_tamanho(tabela) == 2001U);
    assert(tabela_hash_fator_carga(tabela) <= 0.75);
    tabela_hash_destruir(tabela);
    PASS("test_multiplos_redimensionamentos");
}

static void test_invalidos(void) {
    int valor = 0;
    assert(tabela_hash_criar(0U) == NULL);
    assert(tabela_hash_criar(SIZE_MAX) == NULL);
    assert(tabela_hash_capacidade(NULL) == 0U);
    assert(tabela_hash_inserir(NULL, 1, 1) == 0);
    assert(tabela_hash_buscar(NULL, 1, &valor) == 0);
    assert(tabela_hash_remover(NULL, 1) == 0);
    PASS("test_invalidos");
}

static void test_complexidade(void) {
    assert(strcmp(tabela_hash_complexidade(),
                  "Tabela hash com encadeamento separado: inserir O(1) esperado amortizado, buscar/remover O(1) esperado, O(n) pior caso.") == 0);
    PASS("test_complexidade");
}

int main(void) {
    printf("=== Testes: Tabela Hash ===\n");
    test_criar_e_destruir();
    test_inserir_buscar_atualizar();
    test_remover();
    test_limite_carga_e_colisoes();
    test_multiplos_redimensionamentos();
    test_invalidos();
    test_complexidade();
    printf("Todos os testes passaram.\n");
    return 0;
}
