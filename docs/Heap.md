# Heap — Heap Máximo e Fila de Prioridade

**Português** | [English](./en/Heap.md)

## Objetivos de aprendizagem

- Relacionar índices do vetor a uma árvore binária completa.
- Rastrear subida e descida e validar a propriedade de heap.
- Distinguir ordem de heap de ordenação total e de árvore de busca.

## Visão geral

Implementação de um **heap máximo** em C usando vetor dinâmico. O maior elemento fica sempre na raiz, permitindo consulta em O(1) e remoção/inserção em O(log n).

O heap é uma árvore binária completa representada implicitamente em um array:

- pai de `i`: `(i - 1) / 2`
- filho esquerdo de `i`: `2 * i + 1`
- filho direito de `i`: `2 * i + 2`

---

O vetor [90, 70, 40, 10, 30] corresponde à árvore abaixo; cada rótulo mostra índice e valor. A fórmula do pai só se aplica para i > 0.

```mermaid
flowchart TD
    accTitle: Heap máximo representado por índices do vetor
    A["0: 90"] --> B["1: 70"]
    A --> C["2: 40"]
    B --> D["3: 10"]
    B --> E["4: 30"]
```

## Estrutura de dados

```c
/* include/heap.h */
typedef struct {
    int    *dados;
    size_t  tamanho;
    size_t  capacidade;
} Heap;
```

| Campo | Tipo | Descrição |
|-------|------|-----------|
| `dados` | `int *` | Vetor alocado dinamicamente |
| `tamanho` | `size_t` | Quantidade de elementos armazenados |
| `capacidade` | `size_t` | Capacidade alocada no vetor |

---

## Propriedade e encapsulamento

`Heap` permanece um tipo completo para preservar a compatibilidade e demonstrar a representação por vetor. Inicialize um objeto novo ou previamente destruído com `heap_criar` ou `heap_construir`, verifique o retorno e libere o vetor interno com `heap_destruir`. Evite modificar campos diretamente ou copiar a struct por valor. Consulte os [critérios de TAD](./TAD.md).

## Interface pública

```c
int heap_criar(Heap *heap, size_t capacidade_inicial);
void heap_destruir(Heap *heap);
int heap_vazio(const Heap *heap);
int heap_inserir(Heap *heap, int valor);
int heap_consultar_raiz(const Heap *heap, int *valor);
int heap_remover_raiz(Heap *heap, int *valor_removido);
int heap_construir(Heap *heap, const int *valores, size_t n);
int heap_valido(const Heap *heap);
void heap_sort(int *vetor, size_t n);
void heap_imprimir(const Heap *heap);
const char *heap_complexidade(void);
```

---

## Operações detalhadas

### `heap_inserir`

Insere um valor no fim do vetor e aplica subida (*sift-up*) até restaurar a propriedade de heap máximo.

- **Complexidade**: O(log n) para a subida; redimensionar pode custar O(n), portanto a inserção custa O(log n) amortizado.
- Redimensiona automaticamente quando a capacidade é atingida.

Exemplo: acrescente 80 no índice 5, troque com seu pai 40 no índice 2 e pare porque a raiz 90 é maior.

```mermaid
flowchart LR
    accTitle: Subida após inserção de 80
    A["[90, 70, 40, 10, 30, 80]"] -->|trocar índices 5 e 2| B["[90, 70, 80, 10, 30, 40]"]
    B --> C["Parar: 90 >= 80"]
```

### `heap_consultar_raiz`

Consulta o maior elemento, localizado na posição `0`.

- **Complexidade**: O(1)

### `heap_remover_raiz`

Remove o maior elemento, substitui a raiz pelo último elemento e aplica descida (*sift-down*).

- **Complexidade**: O(log n)

### `heap_construir`

Constrói um heap a partir de um vetor existente usando heapificação de baixo para cima.

- **Complexidade**: O(n)

### `heap_sort`

Ordena um vetor em ordem crescente usando heap máximo.

- **Complexidade**: O(n log n)
- **Espaço extra**: O(1)
- **Estável**: não

---

## Invariantes

- A parte ocupada do vetor é contígua, com 0 ≤ tamanho ≤ capacidade.
- Cada pai é maior ou igual a cada filho existente; irmãos não precisam estar ordenados.
- Heap vazio não possui máximo; verifique o retorno das operações.
- Inserção restaura a ordem subindo; remoção substitui a raiz pelo último elemento e desce.

## Complexidade resumida

| Operação | Complexidade |
|----------|-------------|
| Consultar maior elemento | O(1) |
| Inserir | O(log n) amortizado; O(n) se redimensionar |
| Remover maior elemento | O(log n) |
| Construir heap | O(n) |
| Heapsort | O(n log n) |
| Verificar propriedade de heap | O(n) |

---

## Exemplo de uso

```c
#include "heap.h"
#include <stdio.h>

int main(void) {
    Heap heap;
    int maior = 0;

    if (!heap_criar(&heap, 4U)) {
        return 1;
    }
    if (!heap_inserir(&heap, 40) ||
        !heap_inserir(&heap, 10) ||
        !heap_inserir(&heap, 70)) {
        heap_destruir(&heap);
        return 1;
    }

    heap_consultar_raiz(&heap, &maior);
    printf("Maior: %d\n", maior);

    while (heap_remover_raiz(&heap, &maior)) {
        printf("%d ", maior);
    }

    heap_destruir(&heap);
    return 0;
}
```

---

## Compilar e executar

```bash
cd Heaps/Heap
make
make run
make test
make clean
```

---

## Exercícios e testes

Rastreie a remoção da raiz após inserir 80 e compare o heap resultante com um vetor ordenado. Confira heap_valido após cada operação e resolva os [exercícios de hash e heap](./exercicios/03-hash-heap.md).

Voltar para o [índice da documentação](./README.md).
