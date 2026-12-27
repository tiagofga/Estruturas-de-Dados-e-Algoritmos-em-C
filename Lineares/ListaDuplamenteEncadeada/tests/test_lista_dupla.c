#include "lista_dupla.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

#define PASS(nome) printf("  [OK] %s\n", nome)

static void assert_extremos(const ListaDupla *lista, int primeiro, int ultimo) {
    int valor = 0;
    assert(lista_dupla_primeiro(lista, &valor) == 1);
    assert(valor == primeiro);
    assert(lista_dupla_ultimo(lista, &valor) == 1);
    assert(valor == ultimo);
}

static void test_inserir_buscar(void) {
    ListaDupla lista;
    lista_dupla_criar(&lista);
    assert(lista_dupla_inserir_inicio(&lista, 2) == 1);
    assert(lista_dupla_inserir_inicio(&lista, 1) == 1);
    assert(lista_dupla_inserir_fim(&lista, 3) == 1);
    assert(lista_dupla_tamanho(&lista) == 3U);
    assert_extremos(&lista, 1, 3);
    assert(lista_dupla_buscar(&lista, 2) == 1);
    assert(lista_dupla_buscar(&lista, 99) == 0);
    lista_dupla_destruir(&lista);
    PASS("test_inserir_buscar");
}

static void test_remover_inicio_meio_fim(void) {
    ListaDupla lista;
    lista_dupla_criar(&lista);
    assert(lista_dupla_inserir_fim(&lista, 1) == 1);
    assert(lista_dupla_inserir_fim(&lista, 2) == 1);
    assert(lista_dupla_inserir_fim(&lista, 3) == 1);
    assert(lista_dupla_inserir_fim(&lista, 4) == 1);
    assert(lista_dupla_remover(&lista, 2) == 1); /* no intermediario */
    assert_extremos(&lista, 1, 4);
    assert(lista_dupla_buscar(&lista, 2) == 0);
    assert(lista_dupla_tamanho(&lista) == 3U);
    assert(lista_dupla_remover(&lista, 1) == 1);
    assert_extremos(&lista, 3, 4);
    assert(lista_dupla_remover(&lista, 4) == 1);
    assert_extremos(&lista, 3, 3);
    assert(lista_dupla_remover(&lista, 3) == 1);
    int valor = 99;
    assert(lista_dupla_primeiro(&lista, &valor) == 0);
    assert(lista_dupla_ultimo(&lista, &valor) == 0);
    assert(valor == 99);
    assert(lista_dupla_tamanho(&lista) == 0U);
    lista_dupla_destruir(&lista);
    PASS("test_remover_inicio_meio_fim");
}

static void test_consultar_extremos(void) {
    ListaDupla lista;
    int valor = 99;
    lista_dupla_criar(&lista);
    assert(lista_dupla_primeiro(&lista, &valor) == 0);
    assert(lista_dupla_ultimo(&lista, &valor) == 0);
    assert(valor == 99);

    assert(lista_dupla_inserir_inicio(&lista, -5) == 1);
    assert_extremos(&lista, -5, -5);
    assert(lista_dupla_inserir_fim(&lista, 0) == 1);
    assert_extremos(&lista, -5, 0);
    assert(lista_dupla_primeiro(&lista, NULL) == 0);
    assert(lista_dupla_ultimo(&lista, NULL) == 0);
    assert(lista_dupla_primeiro(NULL, &valor) == 0);
    assert(lista_dupla_ultimo(NULL, &valor) == 0);
    assert(valor == 99);
    assert(lista_dupla_tamanho(&lista) == 2U);
    assert_extremos(&lista, -5, 0);

    lista_dupla_destruir(&lista);
    assert(lista_dupla_primeiro(&lista, &valor) == 0);
    assert(lista_dupla_ultimo(&lista, &valor) == 0);
    assert(valor == 99);
    PASS("test_consultar_extremos");
}

static void test_invalidos(void) {
    assert(lista_dupla_inserir_inicio(NULL, 1) == 0);
    assert(lista_dupla_inserir_fim(NULL, 1) == 0);
    assert(lista_dupla_remover(NULL, 1) == 0);
    assert(lista_dupla_buscar(NULL, 1) == 0);
    assert(lista_dupla_tamanho(NULL) == 0U);
    PASS("test_invalidos");
}

static void test_complexidade(void) {
    assert(strcmp(lista_dupla_complexidade(),
                  "Lista duplamente encadeada: inserir inicio/fim O(1), buscar/remover por valor O(n).") == 0);
    PASS("test_complexidade");
}

int main(void) {
    printf("=== Testes: Lista Duplamente Encadeada ===\n");
    test_inserir_buscar();
    test_remover_inicio_meio_fim();
    test_consultar_extremos();
    test_invalidos();
    test_complexidade();
    printf("Todos os testes passaram.\n");
    return 0;
}
