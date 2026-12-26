#ifndef TABELA_HASH_H
#define TABELA_HASH_H

#include <stddef.h>

typedef struct TabelaHash TabelaHash;

/* capacidade inicial de baldes (> 0); cresce automaticamente. */
TabelaHash *tabela_hash_criar(size_t capacidade);
void tabela_hash_destruir(TabelaHash *tabela);
/* Atualiza ou insere; retorna 0 sem alterar a tabela em falha de alocação. */
int tabela_hash_inserir(TabelaHash *tabela, int chave, int valor);
int tabela_hash_buscar(const TabelaHash *tabela, int chave, int *valor);
int tabela_hash_remover(TabelaHash *tabela, int chave);
int tabela_hash_contem(const TabelaHash *tabela, int chave);
size_t tabela_hash_tamanho(const TabelaHash *tabela);
/* Número atual de baldes; 0 para NULL. */
size_t tabela_hash_capacidade(const TabelaHash *tabela);
double tabela_hash_fator_carga(const TabelaHash *tabela);
void tabela_hash_imprimir(const TabelaHash *tabela);
const char *tabela_hash_complexidade(void);

#endif
