#include "tabela_hash.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

/* Injeção de falha no executável de teste, via GNU ld --wrap.
 * A biblioteca e a API de produção não precisam de hooks de teste.
 */
static int falhar_malloc;
static int falhar_calloc;

void *__real_malloc(size_t tamanho);
void *__real_calloc(size_t quantidade, size_t tamanho);

void *__wrap_malloc(size_t tamanho) {
    if (falhar_malloc) {
        return NULL;
    }
    return __real_malloc(tamanho);
}

void *__wrap_calloc(size_t quantidade, size_t tamanho) {
    if (falhar_calloc) {
        return NULL;
    }
    return __real_calloc(quantidade, tamanho);
}

static void verificar_estado(TabelaHash *tabela) {
    int valor = 0;
    assert(tabela_hash_capacidade(tabela) == 4U);
    assert(tabela_hash_tamanho(tabela) == 3U);
    assert(tabela_hash_fator_carga(tabela) == 0.75);
    assert(tabela_hash_buscar(tabela, 0, &valor) && valor == 10);
    assert(tabela_hash_buscar(tabela, 2, &valor) && valor == 21);
    assert(tabela_hash_buscar(tabela, 6, &valor) && valor == 30);
    assert(!tabela_hash_contem(tabela, 8));
}

int main(void) {
    falhar_malloc = 1;
    assert(tabela_hash_criar(4U) == NULL);
    falhar_malloc = 0;
    falhar_calloc = 1;
    assert(tabela_hash_criar(4U) == NULL);
    falhar_calloc = 0;

    TabelaHash *tabela = tabela_hash_criar(4U);
    int valor = 0;
    assert(tabela != NULL);
    falhar_malloc = 1;
    assert(!tabela_hash_inserir(tabela, 0, 10));
    assert(tabela_hash_tamanho(tabela) == 0U);
    assert(tabela_hash_capacidade(tabela) == 4U);
    falhar_malloc = 0;
    assert(tabela_hash_inserir(tabela, 0, 10));
    assert(tabela_hash_inserir(tabela, 2, 20));
    assert(tabela_hash_inserir(tabela, 6, 30));

    /* Atualizar no limite não deve alocar nem aumentar capacidade. */
    falhar_malloc = 1;
    falhar_calloc = 1;
    assert(tabela_hash_inserir(tabela, 2, 21));
    verificar_estado(tabela);

    /* Falha na alocação do nó e, separadamente, dos novos baldes. */
    assert(!tabela_hash_inserir(tabela, 8, 40));
    verificar_estado(tabela);
    falhar_malloc = 0;
    assert(!tabela_hash_inserir(tabela, 8, 40));
    verificar_estado(tabela);
    falhar_calloc = 0;

    /* A tabela continua utilizável e o rehash pode ser tentado novamente. */
    assert(tabela_hash_inserir(tabela, 8, 40));
    assert(tabela_hash_capacidade(tabela) == 8U);
    assert(tabela_hash_tamanho(tabela) == 4U);
    assert(tabela_hash_buscar(tabela, 0, &valor) && valor == 10);
    assert(tabela_hash_buscar(tabela, 2, &valor) && valor == 21);
    assert(tabela_hash_buscar(tabela, 6, &valor) && valor == 30);
    assert(tabela_hash_buscar(tabela, 8, &valor) && valor == 40);
    tabela_hash_destruir(tabela);
    puts("  [OK] test_falhas_alocacao");
    return 0;
}
