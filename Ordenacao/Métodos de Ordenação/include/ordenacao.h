#ifndef ORDENACAO_H
#define ORDENACAO_H

#include <stddef.h>

typedef enum {
    ORDENACAO_BUBBLE    = 0,
    ORDENACAO_INSERTION = 1,
    ORDENACAO_SELECTION = 2,
    ORDENACAO_MERGE     = 3,
    ORDENACAO_QUICK     = 4,
    ORDENACAO_HEAP      = 5
} OrdenacaoMetodo;

typedef enum {
    ORDENACAO_SUCESSO = 0,
    ORDENACAO_ERRO_ARGUMENTO,
    ORDENACAO_ERRO_MEMORIA
} OrdenacaoStatus;

/* Ordena e informa o resultado. Em erro, o vetor permanece inalterado.
 * NULL é aceito somente para n == 0; o método deve ser válido.
 * O chamador deve fornecer um vetor com pelo menos n inteiros acessíveis.
 */
OrdenacaoStatus ordenacao_ordenar_seguro(int *vetor, size_t n, OrdenacaoMetodo metodo);

/* API legada: descarta o status. Prefira ordenacao_ordenar_seguro. */
void        ordenacao_ordenar(int *vetor, size_t n, OrdenacaoMetodo metodo);
const char *ordenacao_complexidade(OrdenacaoMetodo metodo);
const char *ordenacao_nome(OrdenacaoMetodo metodo);
void        ordenacao_imprimir(const int *vetor, size_t n);

#endif
