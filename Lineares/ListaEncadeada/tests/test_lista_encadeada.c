#define _POSIX_C_SOURCE 200809L

#include "lista_encadeada.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define PASS(nome) printf("  [OK] %s\n", nome)

static void test_criar_inserir_buscar(void) {
    ListaEncadeada *lista = lista_encadeada_criar();
    assert(lista != NULL);
    assert(lista_encadeada_tamanho(lista) == 0U);
    assert(lista_encadeada_inserir_inicio(lista, 2) == 1);
    assert(lista_encadeada_inserir_inicio(lista, 1) == 1);
    assert(lista_encadeada_inserir_fim(lista, 3) == 1);
    assert(lista_encadeada_tamanho(lista) == 3U);
    assert(lista_encadeada_buscar(lista, 1) == 1);
    assert(lista_encadeada_buscar(lista, 3) == 1);
    assert(lista_encadeada_buscar(lista, 99) == 0);
    lista_encadeada_destruir(lista);
    PASS("test_criar_inserir_buscar");
}

/* A lista e opaca: verifica a ordem pela API publica, sem acessar os nos. */
static void assert_estado(const ListaEncadeada *lista, size_t tamanho,
                          const char *ordem) {
    assert(lista_encadeada_tamanho(lista) == tamanho);

    FILE *captura = tmpfile();
    assert(captura != NULL);
    assert(fflush(stdout) == 0);
    int stdout_original = dup(STDOUT_FILENO);
    assert(stdout_original >= 0);
    assert(dup2(fileno(captura), STDOUT_FILENO) >= 0);

    lista_encadeada_imprimir(lista);

    assert(fflush(stdout) == 0);
    assert(dup2(stdout_original, STDOUT_FILENO) >= 0);
    assert(close(stdout_original) == 0);

    rewind(captura);
    char linha[128];
    assert(fgets(linha, sizeof(linha), captura) != NULL);
    assert(strcmp(linha, ordem) == 0);
    assert(fgetc(captura) == EOF);
    assert(fclose(captura) == 0);
}

static void test_remover_meio(void) {
    ListaEncadeada *lista = lista_encadeada_criar();
    assert(lista != NULL);
    for (int valor = 1; valor <= 5; ++valor) {
        assert(lista_encadeada_inserir_fim(lista, valor) == 1);
    }
    assert_estado(lista, 5U, "[1, 2, 3, 4, 5]\n");

    assert(lista_encadeada_remover(lista, 3) == 1);
    assert_estado(lista, 4U, "[1, 2, 4, 5]\n");
    assert(lista_encadeada_buscar(lista, 3) == 0);
    assert(lista_encadeada_buscar(lista, 2) == 1);
    assert(lista_encadeada_buscar(lista, 4) == 1);

    /* Novas remocoes exercitam os dois lados do elo reconstruido. */
    assert(lista_encadeada_remover(lista, 2) == 1);
    assert_estado(lista, 3U, "[1, 4, 5]\n");
    assert(lista_encadeada_remover(lista, 4) == 1);
    assert_estado(lista, 2U, "[1, 5]\n");
    assert(lista_encadeada_inserir_fim(lista, 6) == 1);
    assert_estado(lista, 3U, "[1, 5, 6]\n");

    lista_encadeada_destruir(lista);
    PASS("test_remover_meio");
}

static void test_remover_extremos(void) {
    ListaEncadeada *lista = lista_encadeada_criar();
    assert(lista != NULL);
    assert(lista_encadeada_inserir_fim(lista, 1) == 1);
    assert(lista_encadeada_inserir_fim(lista, 2) == 1);
    assert(lista_encadeada_inserir_fim(lista, 3) == 1);
    assert(lista_encadeada_remover(lista, 1) == 1);
    assert_estado(lista, 2U, "[2, 3]\n");
    assert(lista_encadeada_remover(lista, 3) == 1);
    assert_estado(lista, 1U, "[2]\n");
    assert(lista_encadeada_remover(lista, 2) == 1);
    assert_estado(lista, 0U, "[]\n");

    /* A lista continua utilizavel depois de remover o ultimo no. */
    assert(lista_encadeada_inserir_inicio(lista, 7) == 1);
    assert_estado(lista, 1U, "[7]\n");
    assert(lista_encadeada_remover(lista, 7) == 1);
    assert_estado(lista, 0U, "[]\n");

    lista_encadeada_destruir(lista);
    PASS("test_remover_extremos");
}

static void test_remover_inexistente(void) {
    ListaEncadeada *lista = lista_encadeada_criar();
    assert(lista != NULL);
    assert(lista_encadeada_remover(lista, 99) == 0);
    assert_estado(lista, 0U, "[]\n");

    assert(lista_encadeada_inserir_fim(lista, 1) == 1);
    assert(lista_encadeada_inserir_fim(lista, 2) == 1);
    assert(lista_encadeada_inserir_fim(lista, 3) == 1);
    assert(lista_encadeada_remover(lista, 99) == 0);
    assert_estado(lista, 3U, "[1, 2, 3]\n");

    assert(lista_encadeada_remover(lista, 2) == 1);
    assert_estado(lista, 2U, "[1, 3]\n");
    assert(lista_encadeada_remover(lista, 2) == 0);
    assert_estado(lista, 2U, "[1, 3]\n");

    lista_encadeada_destruir(lista);
    PASS("test_remover_inexistente");
}

static void test_remover_repetidos(void) {
    ListaEncadeada *lista = lista_encadeada_criar();
    assert(lista != NULL);
    assert(lista_encadeada_inserir_fim(lista, 1) == 1);
    assert(lista_encadeada_inserir_fim(lista, 2) == 1);
    assert(lista_encadeada_inserir_fim(lista, 3) == 1);
    assert(lista_encadeada_inserir_fim(lista, 2) == 1);
    assert(lista_encadeada_inserir_fim(lista, 4) == 1);

    /* Remove apenas a primeira ocorrencia, preservando a ordem. */
    assert(lista_encadeada_remover(lista, 2) == 1);
    assert_estado(lista, 4U, "[1, 3, 2, 4]\n");
    assert(lista_encadeada_buscar(lista, 2) == 1);
    assert(lista_encadeada_remover(lista, 2) == 1);
    assert_estado(lista, 3U, "[1, 3, 4]\n");
    assert(lista_encadeada_buscar(lista, 2) == 0);

    lista_encadeada_destruir(lista);
    PASS("test_remover_repetidos");
}

static void test_invalidos(void) {
    ListaEncadeada *lista = lista_encadeada_criar();
    assert(lista != NULL);
    lista_encadeada_destruir(lista);
    assert(lista_encadeada_inserir_inicio(NULL, 1) == 0);
    assert(lista_encadeada_inserir_fim(NULL, 1) == 0);
    assert(lista_encadeada_remover(NULL, 1) == 0);
    assert(lista_encadeada_buscar(NULL, 1) == 0);
    assert(lista_encadeada_tamanho(NULL) == 0U);
    PASS("test_invalidos");
}

static void test_complexidade(void) {
    assert(strcmp(lista_encadeada_complexidade(),
                  "Lista simplesmente encadeada: inserir inicio O(1), inserir fim/buscar/remover O(n).") == 0);
    PASS("test_complexidade");
}

int main(void) {
    printf("=== Testes: Lista Encadeada ===\n");
    test_criar_inserir_buscar();
    test_remover_meio();
    test_remover_extremos();
    test_remover_inexistente();
    test_remover_repetidos();
    test_invalidos();
    test_complexidade();
    printf("Todos os testes passaram.\n");
    return 0;
}
