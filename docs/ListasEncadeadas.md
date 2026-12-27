# Listas Encadeadas

**Português** | [English](./en/LinkedLists.md)

## Objetivos de aprendizagem

- Explicar como nós e ponteiros formam uma lista.
- Rastrear inserções e remoções sem perder encadeamentos.
- Comparar espaço, acesso e percurso nas listas simples e duplas.

## Lista simplesmente encadeada

Ao contrário de um vetor sequencial, os nós não precisam ocupar posições contíguas na memória. Cada nó contém um inteiro e um ponteiro para o sucessor. A lista armazena o início e o tamanho; o último nó aponta para NULL. O tipo público é opaco: crie e destrua pela API.

```mermaid
flowchart LR
    accTitle: Lista simples do início até nulo
    H["inicio"] --> A["10"]
    A -->|proximo| B["20"]
    B -->|proximo| C["30"]
    C --> N["NULL"]
```

### Operações principais

```c
ListaEncadeada *lista_encadeada_criar(void);
void lista_encadeada_destruir(ListaEncadeada *lista);
int lista_encadeada_inserir_inicio(ListaEncadeada *lista, int valor);
int lista_encadeada_inserir_fim(ListaEncadeada *lista, int valor);
int lista_encadeada_remover(ListaEncadeada *lista, int valor);
int lista_encadeada_buscar(const ListaEncadeada *lista, int valor);
size_t lista_encadeada_tamanho(const ListaEncadeada *lista);
void lista_encadeada_imprimir(const ListaEncadeada *lista);
const char *lista_encadeada_complexidade(void);
```

Inserir no início altera o ponteiro de início; inserir no fim percorre a lista porque esta implementação não guarda o fim. Buscar informa se o valor está presente; remover elimina somente a primeira ocorrência. Inserção retorna 0 para entrada inválida ou falha de alocação.

### Remoção intermediária

Para remover 20, mantenha o predecessor (10), faça seu ponteiro próximo apontar para 30, libere o nó removido e decremente o tamanho. Para remover o primeiro nó, atualize o ponteiro de início. Um valor inexistente deixa a lista inalterada.

```mermaid
flowchart TB
    accTitle: Remoção do nó intermediário, antes e depois
    subgraph old["Antes"]
        direction LR
        A["10"] --> B["20"] --> C["30"] --> N["NULL"]
    end
    subgraph next["Após remover 20"]
        direction LR
        D["10"] --> E["30"] --> F["NULL"]
    end
    old -->|remover 20| next
```

## Lista duplamente encadeada

Cada nó possui também um ponteiro para o predecessor, e a lista guarda o primeiro e o último nó. Isso permite percursos nos dois sentidos e inserção nas extremidades em tempo constante. O tipo pertencente ao chamador permanece completo por razões didáticas; não altere os nós diretamente nem copie a struct por valor. Consulte os [critérios de TAD](./TAD.md).

```mermaid
flowchart LR
    accTitle: Lista dupla com início, fim e elos nos dois sentidos
    H["inicio"] --> A["10"]
    A -->|proximo| B["20"]
    B -->|proximo| C["30"]
    C -->|anterior| B
    B -->|anterior| A
    A -->|anterior| N["NULL"]
    C -->|proximo| M["NULL"]
    T["fim"] --> C
```

### Operações principais

```c
void lista_dupla_criar(ListaDupla *lista);
void lista_dupla_destruir(ListaDupla *lista);
int lista_dupla_inserir_inicio(ListaDupla *lista, int valor);
int lista_dupla_inserir_fim(ListaDupla *lista, int valor);
int lista_dupla_remover(ListaDupla *lista, int valor);
int lista_dupla_buscar(const ListaDupla *lista, int valor);
size_t lista_dupla_tamanho(const ListaDupla *lista);
int lista_dupla_primeiro(const ListaDupla *lista, int *valor);
int lista_dupla_ultimo(const ListaDupla *lista, int *valor);
void lista_dupla_imprimir_inicio_fim(const ListaDupla *lista);
void lista_dupla_imprimir_fim_inicio(const ListaDupla *lista);
const char *lista_dupla_complexidade(void);
```

As consultas ao primeiro/último elemento são O(1), retornam 1 em sucesso e 0 para lista vazia/nula ou saída nula; em falha, a saída não é alterada. A remoção por valor busca a partir do início e religa os dois elos.

## Invariantes

- O tamanho corresponde à quantidade de nós alcançáveis a partir do início, sem ciclos.
- Lista vazia tem tamanho zero e início nulo (e fim nulo na dupla).
- Na dupla, o anterior do primeiro e o próximo do último são nulos; se A aponta para B como próximo, B aponta para A como anterior.
- Cada nó alocado tem um único proprietário e é liberado uma única vez.

## Complexidade

| Operação | Simples | Dupla |
|---|---|---|
| Inserir no início | O(1) | O(1) |
| Inserir no fim | O(n) | O(1) |
| Buscar ou remover por valor | O(n) | O(n) |
| Acesso a posição arbitrária (conceitual) | O(n) | O(n) |
| Espaço | O(n) | O(n) |

Religar um nó conhecido pode custar O(1) quando os vizinhos necessários são conhecidos, mas as funções públicas de remoção por valor ainda precisam buscar. A lista dupla usa um ponteiro adicional por nó; listas em vetor tendem a ter melhor localidade de memória.

## Exemplo C

Use os dois cabeçalhos públicos e vincule as duas implementações. A saída é [10, 30] seguida de [30, 10], mostrando remoção e percurso reverso.

```c
#include "lista_encadeada.h"
#include "lista_dupla.h"
#include <stdio.h>

int main(void) {
    ListaEncadeada *simples = lista_encadeada_criar();
    ListaDupla dupla;
    lista_dupla_criar(&dupla);
    if (simples == NULL) {
        return 1;
    }
    int ok = lista_encadeada_inserir_fim(simples, 10) &&
             lista_encadeada_inserir_fim(simples, 20) &&
             lista_encadeada_inserir_fim(simples, 30) &&
             lista_encadeada_remover(simples, 20) &&
             lista_dupla_inserir_inicio(&dupla, 10) &&
             lista_dupla_inserir_fim(&dupla, 30);
    if (ok) {
        lista_encadeada_imprimir(simples);
        lista_dupla_imprimir_fim_inicio(&dupla);
    }
    lista_encadeada_destruir(simples);
    lista_dupla_destruir(&dupla);
    return ok ? 0 : 1;
}
```


```bash
make -C Lineares/ListaEncadeada test
make -C Lineares/ListaDuplamenteEncadeada test
```

## Exercícios e testes

Rastreie a remoção do início, meio e fim; verifique tamanho e vizinhos após cada operação. Compare remoção por posição com remoção por valor. Resolva os [exercícios de listas](./exercicios/01-listas.md) e compare com a [lista sequencial](./Lista.md).
