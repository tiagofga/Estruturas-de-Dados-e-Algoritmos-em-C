# AVL — Árvore Binária de Busca Balanceada

**Português** | [English](./en/AVL.md)

## Objetivos de aprendizagem

- Calcular altura e fator de balanceamento.
- Identificar os quatro casos de rotação e verificar a ordenação BST depois deles.
- Usar a API pública preservando a raiz retornada por cada operação.

## Representação

Uma AVL é uma árvore binária de busca que registra a altura de cada nó. A subárvore nula tem altura zero e a folha tem altura um. O fator de balanceamento é altura esquerda menos altura direita. Cada nó deve ter fator -1, 0 ou +1, mantendo altura logarítmica no número de nós. O tipo AVLNo é opaco.

## Operações principais

```c
AVLNo *avl_inserir(AVLNo *raiz, int valor);
AVLNo *avl_remover(AVLNo *raiz, int valor);
int avl_buscar(const AVLNo *raiz, int valor);
int avl_altura(const AVLNo *raiz);
int avl_fator_balanceamento(const AVLNo *raiz);
int avl_esta_balanceada(const AVLNo *raiz);
void avl_em_ordem(const AVLNo *raiz, int *vetor, size_t capacidade, size_t *tamanho);
void avl_destruir(AVLNo *raiz);
```

A raiz retornada pode mudar após inserção ou remoção. Guarde-a no chamador. Duplicatas são ignoradas; a inserção não informa status separado de falha de alocação em árvore não vazia. Para confirmar a presença, busque o valor solicitado. Para percurso em ordem, inicialize o tamanho fornecido com zero e informe a capacidade do vetor; a função nunca escreve além dela.

## Rotações

Após inserção ou remoção, atualize alturas no caminho até a raiz e faça rotações se o fator exceder o intervalo permitido. L e R representam os filhos esquerdo e direito. Uma rotação simples também religa a subárvore intermediária, caso exista; os exemplos usam três nós para isolar cada caso.

| Caso | Correção |
|---|---|
| LL | Rotação à direita |
| RR | Rotação à esquerda |
| LR | Esquerda, depois direita |
| RL | Direita, depois esquerda |

### LL — Direita em 30

Insira: 30, 20, 10.

```mermaid
flowchart LR
    accTitle: AVL LL — antes e depois da rotação
    subgraph old["Antes"]
        direction TB
        A["30"] -->|L| B["20"]
        B -->|L| C["10"]
    end
    subgraph balanced["Depois"]
        direction TB
        D["20"] -->|L| E["10"]
        D -->|R| F["30"]
    end
    old -->|rotacionar| balanced
```

### RR — Esquerda em 10

Insira: 10, 20, 30.

```mermaid
flowchart LR
    accTitle: AVL RR — antes e depois da rotação
    subgraph old["Antes"]
        direction TB
        A["10"] -->|R| B["20"]
        B -->|R| C["30"]
    end
    subgraph balanced["Depois"]
        direction TB
        D["20"] -->|L| E["10"]
        D -->|R| F["30"]
    end
    old -->|rotacionar| balanced
```

### LR — Esquerda em 10, direita em 30

Insira: 30, 10, 20.

```mermaid
flowchart LR
    accTitle: AVL LR — antes e depois da rotação
    subgraph old["Antes"]
        direction TB
        A["30"] -->|L| B["10"]
        B -->|R| C["20"]
    end
    subgraph balanced["Depois"]
        direction TB
        D["20"] -->|L| E["10"]
        D -->|R| F["30"]
    end
    old -->|rotacionar| balanced
```

### RL — Direita em 30, esquerda em 10

Insira: 10, 30, 20.

```mermaid
flowchart LR
    accTitle: AVL RL — antes e depois da rotação
    subgraph old["Antes"]
        direction TB
        A["10"] -->|R| B["30"]
        B -->|L| C["20"]
    end
    subgraph balanced["Depois"]
        direction TB
        D["20"] -->|L| E["10"]
        D -->|R| F["30"]
    end
    old -->|rotacionar| balanced
```


## Remoção

Remova uma folha, substitua um nó com um filho pelo filho ou substitua um nó com dois filhos por seu sucessor em ordem. Rebalanceie todos os ancestrais afetados no caminho de retorno; a remoção pode exigir mais de um rebalanceamento.

## Invariantes

- Toda subárvore esquerda contém chaves menores e toda direita, maiores.
- A altura armazenada é 1 + máximo(altura esquerda, altura direita).
- O módulo do fator de balanceamento é no máximo um em todo nó, não apenas na raiz.
- Rotações preservam o conjunto de chaves e o percurso em ordem.

## Complexidade

| Operação | Custo |
|---|---|
| Buscar / inserir / remover | O(log n) |
| Uma rotação | O(1) |
| Percurso / destruição | O(n) |
| Armazenamento | O(n) |
| Pilha recursiva (árvore balanceada) | O(log n) |

## Exemplo C


```c
#include "avl.h"
#include <stdio.h>

int main(void) {
    AVLNo *raiz = NULL;
    const int valores[] = {30, 10, 20};
    for (size_t i = 0; i < 3U; ++i) {
        raiz = avl_inserir(raiz, valores[i]);
        if (!avl_buscar(raiz, valores[i])) {
            avl_destruir(raiz);
            return 1;
        }
    }
    int ordem[3];
    size_t n = 0U;
    avl_em_ordem(raiz, ordem, 3U, &n);
    for (size_t i = 0; i < n; ++i) {
        printf("%d ", ordem[i]);
    }
    printf("\n");
    int ok = avl_esta_balanceada(raiz);
    avl_destruir(raiz);
    return ok ? 0 : 1;
}
```


Saída: `10 20 30`. A sequência LR preserva o percurso ordenado e produz uma árvore balanceada.

## Exercícios e testes

Desenhe as quatro sequências de inserção, compare as alturas antes e depois e remova uma chave. Confira com avl_esta_balanceada e avl_em_ordem. Execute os testes AVL e resolva a [lista de árvores](./exercicios/04-arvores.md).
