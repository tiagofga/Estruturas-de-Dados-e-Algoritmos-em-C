#include "ordenacao.h"
#include "comum/memoria_segura.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ------------------------------------------------------------------ */
/* Utilitário interno                                                  */
/* ------------------------------------------------------------------ */

static void trocar(int *a, int *b) {
    const int temp = *a;
    *a = *b;
    *b = temp;
}

/* ------------------------------------------------------------------ */
/* Bubble Sort                                                         */
/* ------------------------------------------------------------------ */

static void bubble_sort(int *v, size_t n) {
    if (n <= 1U) {
        return;
    }

    for (size_t i = 0U; i + 1U < n; ++i) {
        int trocou = 0;

        for (size_t j = 0U; j + 1U < n - i; ++j) {
            if (v[j] > v[j + 1U]) {
                trocar(&v[j], &v[j + 1U]);
                trocou = 1;
            }
        }

        if (!trocou) {
            break;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Insertion Sort                                                      */
/* ------------------------------------------------------------------ */

static void insertion_sort(int *v, size_t n) {
    if (n <= 1U) {
        return;
    }

    for (size_t i = 1U; i < n; ++i) {
        const int chave = v[i];
        size_t j = i;

        while (j > 0U && v[j - 1U] > chave) {
            v[j] = v[j - 1U];
            --j;
        }

        v[j] = chave;
    }
}

/* ------------------------------------------------------------------ */
/* Selection Sort                                                      */
/* ------------------------------------------------------------------ */

static void selection_sort(int *v, size_t n) {
    if (n <= 1U) {
        return;
    }

    for (size_t i = 0U; i + 1U < n; ++i) {
        size_t menor = i;

        for (size_t j = i + 1U; j < n; ++j) {
            if (v[j] < v[menor]) {
                menor = j;
            }
        }

        if (menor != i) {
            trocar(&v[i], &v[menor]);
        }
    }
}

/* ------------------------------------------------------------------ */
/* Merge Sort                                                          */
/* ------------------------------------------------------------------ */

/* Reutiliza a mesma área auxiliar em todas as intercalações.
 * Os intervalos são semiabertos: [esq, meio) e [meio, dir).
 */
static void merge(int *v, int *aux, size_t esq, size_t meio, size_t dir) {
    memcpy(aux + esq, v + esq, (dir - esq) * sizeof(*aux));
    size_t i = esq, j = meio, k = esq;

    while (i < meio && j < dir) {
        /* Em caso de empate, a metade esquerda vem primeiro: estabilidade. */
        if (aux[i] <= aux[j]) {
            v[k++] = aux[i++];
        } else {
            v[k++] = aux[j++];
        }
    }

    while (i < meio) {
        v[k++] = aux[i++];
    }

    while (j < dir) {
        v[k++] = aux[j++];
    }
}

static void merge_sort_rec(int *v, int *aux, size_t esq, size_t dir) {
    if (dir - esq <= 1U) {
        return;
    }

    const size_t meio = esq + (dir - esq) / 2U;
    merge_sort_rec(v, aux, esq, meio);
    merge_sort_rec(v, aux, meio, dir);
    merge(v, aux, esq, meio, dir);
}

static OrdenacaoStatus merge_sort(int *v, size_t n) {
    if (n <= 1U) {
        return ORDENACAO_SUCESSO;
    }

    /* A única alocação ocorre antes de qualquer escrita no vetor. */
    int *aux = memoria_alocar_vetor(n, sizeof(*aux));
    if (aux == NULL) {
        return ORDENACAO_ERRO_MEMORIA;
    }

    merge_sort_rec(v, aux, 0U, n);
    free(aux);
    return ORDENACAO_SUCESSO;
}

/* ------------------------------------------------------------------ */
/* Quick Sort                                                          */
/* ------------------------------------------------------------------ */

/* Retorna a mediana dos três valores sem alterar o vetor. */
static int mediana_de_tres(int a, int b, int c) {
    if (a < b) {
        return b < c ? b : (a < c ? c : a);
    }
    return a < c ? a : (b < c ? c : b);
}

/* Intervalos semiabertos: [esq, dir).
 * Ao terminar: [esq, lt) < pivô, [lt, gt) == pivô, [gt, dir) > pivô.
 */
static void particionar(int *v, size_t esq, size_t dir,
                        size_t *inicio_iguais, size_t *fim_iguais) {
    const size_t meio = esq + (dir - esq) / 2U;
    const int pivo = mediana_de_tres(v[esq], v[meio], v[dir - 1U]);
    size_t lt = esq, i = esq, gt = dir;

    /* [lt, i) contém iguais; [i, gt) ainda não foi examinado. */
    while (i < gt) {
        if (v[i] < pivo) {
            trocar(&v[lt], &v[i]);
            ++lt;
            ++i;
        } else if (v[i] > pivo) {
            --gt;
            trocar(&v[i], &v[gt]);
        } else {
            ++i;
        }
    }

    *inicio_iguais = lt;
    *fim_iguais = gt;
}

static void quick_sort_rec(int *v, size_t esq, size_t dir) {
    while (dir - esq > 1U) {
        size_t lt, gt;
        particionar(v, esq, dir, &lt, &gt);

        /* Recursão apenas no menor lado; o maior é tratado pelo laço.
         * Assim, cada chamada reduz o tamanho pelo menos pela metade.
         */
        if (lt - esq < dir - gt) {
            quick_sort_rec(v, esq, lt);
            esq = gt;
        } else {
            quick_sort_rec(v, gt, dir);
            dir = lt;
        }
    }
}

static void quick_sort(int *v, size_t n) {
    if (n <= 1U) {
        return;
    }

    quick_sort_rec(v, 0U, n);
}

/* ------------------------------------------------------------------ */
/* Heap Sort                                                           */
/* ------------------------------------------------------------------ */

static void heap_descer(int *v, size_t n, size_t raiz) {
    while (1) {
        size_t maior = raiz;
        const size_t esq = 2U * raiz + 1U;
        const size_t dir = 2U * raiz + 2U;

        if (esq < n && v[esq] > v[maior]) {
            maior = esq;
        }

        if (dir < n && v[dir] > v[maior]) {
            maior = dir;
        }

        if (maior == raiz) {
            break;
        }

        trocar(&v[raiz], &v[maior]);
        raiz = maior;
    }
}

static void heap_sort(int *v, size_t n) {
    if (n <= 1U) {
        return;
    }

    for (size_t i = n / 2U; i-- > 0U;) {
        heap_descer(v, n, i);
    }

    for (size_t i = n - 1U; i > 0U; --i) {
        trocar(&v[0], &v[i]);
        heap_descer(v, i, 0U);
    }
}

/* ------------------------------------------------------------------ */
/* API pública                                                         */
/* ------------------------------------------------------------------ */

OrdenacaoStatus ordenacao_ordenar_seguro(int *vetor, size_t n, OrdenacaoMetodo metodo) {
    if ((vetor == NULL && n != 0U) ||
        !memoria_multiplicacao_valida(n, sizeof(*vetor))) {
        return ORDENACAO_ERRO_ARGUMENTO;
    }

    switch (metodo) {
        case ORDENACAO_BUBBLE:    bubble_sort(vetor, n);    break;
        case ORDENACAO_INSERTION: insertion_sort(vetor, n); break;
        case ORDENACAO_SELECTION: selection_sort(vetor, n); break;
        case ORDENACAO_MERGE:     return merge_sort(vetor, n);
        case ORDENACAO_QUICK:     quick_sort(vetor, n);     break;
        case ORDENACAO_HEAP:      heap_sort(vetor, n);      break;
        default:                 return ORDENACAO_ERRO_ARGUMENTO;
    }
    return ORDENACAO_SUCESSO;
}

void ordenacao_ordenar(int *vetor, size_t n, OrdenacaoMetodo metodo) {
    /* API legada: mantém a assinatura e descarta o status. */
    (void)ordenacao_ordenar_seguro(vetor, n, metodo);
}

const char *ordenacao_complexidade(OrdenacaoMetodo metodo) {
    switch (metodo) {
        case ORDENACAO_BUBBLE:
            return "Bubble: O(n) melhor, O(n^2) medio/pior, O(1) espaco, estavel.";
        case ORDENACAO_INSERTION:
            return "Insertion: O(n) melhor, O(n^2) medio/pior, O(1) espaco, estavel.";
        case ORDENACAO_SELECTION:
            return "Selection: O(n^2) todos os casos, O(1) espaco, nao estavel.";
        case ORDENACAO_MERGE:
            return "Merge: O(n log n) todos os casos, O(n) espaco extra, estavel.";
        case ORDENACAO_QUICK:
            return "Quick: O(n) melhor, O(n log n) medio, O(n^2) pior, O(log n) espaco extra no pior caso, nao estavel.";
        case ORDENACAO_HEAP:
            return "Heap: O(n log n) todos os casos, O(1) espaco extra, nao estavel.";
        default:
            return "Metodo de ordenacao invalido.";
    }
}

const char *ordenacao_nome(OrdenacaoMetodo metodo) {
    switch (metodo) {
        case ORDENACAO_BUBBLE:    return "Bubble Sort";
        case ORDENACAO_INSERTION: return "Insertion Sort";
        case ORDENACAO_SELECTION: return "Selection Sort";
        case ORDENACAO_MERGE:     return "Merge Sort";
        case ORDENACAO_QUICK:     return "Quick Sort";
        case ORDENACAO_HEAP:      return "Heap Sort";
        default:                  return "Desconhecido";
    }
}

void ordenacao_imprimir(const int *vetor, size_t n) {
    if (vetor == NULL) {
        return;
    }

    printf("[ ");
    for (size_t i = 0U; i < n; ++i) {
        printf("%d", vetor[i]);
        if (i + 1U < n) {
            printf(", ");
        }
    }
    printf(" ]\n");
}
