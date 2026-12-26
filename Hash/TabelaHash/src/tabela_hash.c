#include "tabela_hash.h"
#include "comum/memoria_segura.h"

#include <stdio.h>
#include <stdlib.h>

typedef struct TabelaHashItem {
    int chave;
    int valor;
    struct TabelaHashItem *proximo;
} TabelaHashItem;

struct TabelaHash {
    TabelaHashItem **baldes;
    size_t capacidade;
    size_t tamanho;
};

static size_t hash_int(int chave, size_t capacidade) {
    unsigned int x = (unsigned int)chave;
    x = ((x >> 16U) ^ x) * 0x45d9f3bU;
    x = ((x >> 16U) ^ x) * 0x45d9f3bU;
    x = (x >> 16U) ^ x;
    return (size_t)(x % capacidade);
}

/* floor(3 * capacidade / 4), sem multiplicar a capacidade inteira. */
static size_t limite_carga(size_t capacidade) {
    return (capacidade / 4U) * 3U + ((capacidade % 4U) * 3U) / 4U;
}

/* Aloca os novos baldes antes de modificar qualquer encadeamento.
 * Reutiliza os nós existentes: não há alocações durante a redistribuição.
 */
static int tabela_hash_redimensionar(TabelaHash *tabela) {
    size_t nova_capacidade = 0U;
    if (!memoria_dobro_valido(tabela->capacidade, &nova_capacidade)) {
        return 0;
    }

    TabelaHashItem **novos_baldes =
        memoria_alocar_vetor_zero(nova_capacidade, sizeof(*novos_baldes));
    if (novos_baldes == NULL) {
        return 0;
    }

    for (size_t i = 0U; i < tabela->capacidade; ++i) {
        TabelaHashItem *atual = tabela->baldes[i];
        while (atual != NULL) {
            TabelaHashItem *proximo = atual->proximo;
            const size_t indice = hash_int(atual->chave, nova_capacidade);
            atual->proximo = novos_baldes[indice];
            novos_baldes[indice] = atual;
            atual = proximo;
        }
    }

    free(tabela->baldes);
    tabela->baldes = novos_baldes;
    tabela->capacidade = nova_capacidade;
    return 1;
}

TabelaHash *tabela_hash_criar(size_t capacidade) {
    if (capacidade == 0U) {
        return NULL;
    }
    TabelaHash *tabela = malloc(sizeof(*tabela));
    if (tabela == NULL) {
        return NULL;
    }
    tabela->baldes = memoria_alocar_vetor_zero(capacidade, sizeof(*tabela->baldes));
    if (tabela->baldes == NULL) {
        free(tabela);
        return NULL;
    }
    tabela->capacidade = capacidade;
    tabela->tamanho = 0U;
    return tabela;
}

void tabela_hash_destruir(TabelaHash *tabela) {
    if (tabela == NULL) {
        return;
    }
    if (tabela->baldes != NULL) {
        for (size_t i = 0U; i < tabela->capacidade; ++i) {
            TabelaHashItem *atual = tabela->baldes[i];
            while (atual != NULL) {
                TabelaHashItem *proximo = atual->proximo;
                free(atual);
                atual = proximo;
            }
        }
    }
    free(tabela->baldes);
    free(tabela);
}

int tabela_hash_inserir(TabelaHash *tabela, int chave, int valor) {
    if (tabela == NULL || tabela->baldes == NULL || tabela->capacidade == 0U) {
        return 0;
    }
    size_t indice = hash_int(chave, tabela->capacidade);
    TabelaHashItem *atual = tabela->baldes[indice];
    while (atual != NULL) {
        if (atual->chave == chave) {
            atual->valor = valor;
            return 1;
        }
        atual = atual->proximo;
    }
    TabelaHashItem *novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        return 0;
    }
    /* A atualização de uma chave existente já retornou acima. Como
     * tamanho <= limite, testa-se sem somar 1 e arriscar overflow.
     * Aloca o nó primeiro: se o rehash falhar, tudo permanece inalterado.
     */
    if (tabela->tamanho >= limite_carga(tabela->capacidade)) {
        if (!tabela_hash_redimensionar(tabela)) {
            free(novo);
            return 0;
        }
        indice = hash_int(chave, tabela->capacidade);
    }

    novo->chave = chave;
    novo->valor = valor;
    novo->proximo = tabela->baldes[indice];
    tabela->baldes[indice] = novo;
    ++tabela->tamanho;
    return 1;
}

int tabela_hash_buscar(const TabelaHash *tabela, int chave, int *valor) {
    if (tabela == NULL || tabela->baldes == NULL || valor == NULL || tabela->capacidade == 0U) {
        return 0;
    }
    size_t indice = hash_int(chave, tabela->capacidade);
    for (TabelaHashItem *atual = tabela->baldes[indice]; atual != NULL; atual = atual->proximo) {
        if (atual->chave == chave) {
            *valor = atual->valor;
            return 1;
        }
    }
    return 0;
}

int tabela_hash_remover(TabelaHash *tabela, int chave) {
    if (tabela == NULL || tabela->baldes == NULL || tabela->capacidade == 0U) {
        return 0;
    }
    size_t indice = hash_int(chave, tabela->capacidade);
    TabelaHashItem *atual = tabela->baldes[indice];
    TabelaHashItem *anterior = NULL;
    while (atual != NULL) {
        if (atual->chave == chave) {
            if (anterior == NULL) {
                tabela->baldes[indice] = atual->proximo;
            } else {
                anterior->proximo = atual->proximo;
            }
            free(atual);
            --tabela->tamanho;
            return 1;
        }
        anterior = atual;
        atual = atual->proximo;
    }
    return 0;
}

int tabela_hash_contem(const TabelaHash *tabela, int chave) {
    int valor = 0;
    return tabela_hash_buscar(tabela, chave, &valor);
}

size_t tabela_hash_tamanho(const TabelaHash *tabela) {
    return tabela != NULL ? tabela->tamanho : 0U;
}

size_t tabela_hash_capacidade(const TabelaHash *tabela) {
    return tabela != NULL ? tabela->capacidade : 0U;
}

double tabela_hash_fator_carga(const TabelaHash *tabela) {
    if (tabela == NULL || tabela->capacidade == 0U) {
        return 0.0;
    }
    return (double)tabela->tamanho / (double)tabela->capacidade;
}

void tabela_hash_imprimir(const TabelaHash *tabela) {
    if (tabela == NULL || tabela->baldes == NULL) {
        printf("Tabela hash invalida.\n");
        return;
    }
    for (size_t i = 0U; i < tabela->capacidade; ++i) {
        printf("[%zu]", i);
        for (TabelaHashItem *atual = tabela->baldes[i]; atual != NULL; atual = atual->proximo) {
            printf(" -> (%d, %d)", atual->chave, atual->valor);
        }
        printf("\n");
    }
}

const char *tabela_hash_complexidade(void) {
    return "Tabela hash com encadeamento separado: inserir O(1) esperado amortizado, buscar/remover O(1) esperado, O(n) pior caso.";
}
