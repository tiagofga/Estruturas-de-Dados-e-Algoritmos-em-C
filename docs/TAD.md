# TAD — Tipo Abstrato de Dados

## O que é um TAD?

Um **Tipo Abstrato de Dados (TAD)** é um modelo matemático/conceitual que descreve
**o que** uma estrutura de dados faz — suas operações e regras de uso — sem revelar
**como** ela é implementada internamente.

Em outras palavras, o TAD é um **contrato**: quem usa a estrutura só precisa conhecer
as operações disponíveis e o que elas fazem; os detalhes de implementação ficam ocultos.

---

## Dados e Ações

Todo TAD é formado por dois elementos fundamentais:

### Dados
São os valores armazenados e gerenciados pela estrutura internamente.

- Exemplo na Lista: o array `dados`, o `tamanho` atual e a `capacidade` alocada.
- Exemplo na Fila: o array circular, os índices `inicio` e `fim` e o `tamanho`.
- Exemplo na Árvore: cada nó com `valor`, ponteiro para `esquerda` e para `direita`.

### Ações (operações)
São as funções que compõem a interface pública — o único ponto de contato entre
quem usa o TAD e a estrutura interna.

- Exemplos: `inserir`, `remover`, `buscar`, `esta_vazia`, `destruir`.

Idealmente, o cliente usa apenas as operações. Em C, um cabeçalho pode expor a representação; nesse caso, o encapsulamento depende da disciplina do cliente, não do compilador.

---

## Separação entre interface e implementação em C

Em C, a convenção usada neste repositório é:

| Arquivo | Papel |
|---------|-------|
| `include/<nome>.h` | Interface pública (TAD) — declara tipos e funções |
| `src/<nome>.c` | Implementação interna — define como as funções funcionam |

Quem usa o módulo inclui apenas o `.h`. Uma mudança interna que preserve a interface não exige alterar o código-fonte cliente; é necessário recompilar a implementação e religar o programa. Mudanças em tipos completos no cabeçalho também podem exigir recompilar os clientes.

---

## Inventário e critérios de encapsulamento

A revisão dos cabeçalhos públicos distingue três modelos de TAD, além de registros de dados e algoritmos sem estado próprio.

| Modelo | Tipos atuais | Decisão e justificativa |
|--------|--------------|-------------------------|
| Opaco, alocado pelo módulo | `ListaEncadeada`, `TabelaHash`, `UnionFind` | Manter: protege nós, redimensionamento e invariantes de representação. |
| Opaco, raiz retornada pelas operações | `AVLNo` | Manter: rotações podem alterar a raiz; altura e balanceamento são consultados pela API. |
| Struct dinâmica, inicializada pelo chamador | `Lista`, `Fila`, `Pilha`, `ListaDupla`, `Heap`, `Grafo`, `GrafoLista` | Preservar compatibilidade e comparação didática de vetores, índices circulares, nós, heap e matrizes/listas de adjacência. Preferir operações públicas; não modificar campos diretamente. |
| Nó público, alocado pelo módulo | `No` (BST) | Manter a representação para ensinar filhos e recursão e preservar exercícios existentes; preferir as operações da árvore. |
| Struct com armazenamento embutido | `ListaEstatica`, `FilaEstatica`, `PilhaEstatica` | Manter: o tipo completo permite alocação pelo chamador sem heap e comparação com as versões dinâmicas. |
| Registros e tipos de seleção | `ArestaPeso`, enums de busca/ordenação e status | Campos/valores públicos por definição; não são TADs proprietários de memória. |

`ListaDuplaNo` e `GrafoListaAresta` são detalhes de representação atualmente expostos pelos respectivos cabeçalhos; não devem ser manipulados pelo cliente. Os módulos de busca e ordenação operam sobre vetores fornecidos pelo chamador, sem criar um TAD proprietário.

### Contratos de uso e propriedade

- **Tipos opacos:** verificar se a criação retornou `NULL`; liberar pelo destrutor correspondente uma única vez. O ponteiro não pode ser usado após a destruição. Não é possível declarar um objeto opaco por valor ou acessar seus campos.
- **Structs dinâmicas:** o chamador fornece o objeto (por exemplo, `Heap heap;`). Inicializar antes de usar, verificar o resultado da criação quando houver retorno, e destruir ao terminar. O destrutor libera os recursos internos, não o objeto do chamador. Não reinicializar um objeto que ainda possui recursos nem copiá-lo por atribuição ou `memcpy` (cópia rasa compartilha ponteiros).
- **Structs estáticas:** inicializar pela API, respeitar a capacidade máxima e usar as operações para manter tamanho e índices consistentes; não há alocação dinâmica para os elementos.
- **BST/AVL:** começar com raiz `NULL`, guardar a raiz retornada por inserção e, na AVL, também pela remoção. Destruir pela API e invalidar a variável raiz. Inserções duplicadas são ignoradas; as interfaces atuais não distinguem, por status, uma falha de alocação em uma árvore não vazia de uma inserção que mantém a mesma raiz.
- **Retornos e saídas:** consultar o contrato de cada função; não assumir que `0` sempre significa erro (pode representar ausência, vazio ou um status de sucesso, como em `OrdenacaoStatus`). Usar `const` para consultas que não modificam a estrutura quando suportado. Union-find pode modificar caminhos durante consultas.

### Critério para futuras mudanças

Tipos opacos são preferidos para novos TADs dinâmicos com invariantes e posse de memória. Tipos completos são adequados para registros de valor, armazenamento embutido e demonstrações deliberadas de representação. O encapsulamento não implica esconder o código-fonte do estudante: ele continua disponível em `src/`.

Para interfaces já públicas, priorizar consultas não mutáveis e testes pela API (sem dependência do layout); manter testes de caixa branca quando necessários para validar invariantes internas. Mudar um tipo público para opaco pode quebrar clientes que declaram objetos por valor, usam `sizeof` ou acessam campos. Uma migração desse tipo exige justificativa, plano de compatibilidade, exemplos, testes e PR próprio; não é necessária apenas para uniformizar a sintaxe.

Exemplo concreto: [lista duplamente encadeada](./ListasEncadeadas.md) mantém o tipo completo, mas permite consultar primeiro e último valor sem acessar os nós. O [heap](./Heap.md) e a [BST](./Arvore.md) permanecem expostos por compatibilidade; as operações públicas devem ser preferidas. A conversão desses módulos para tipos opacos não é requisito desta revisão.

### Exemplo de tipo realmente opaco

A declaração pública da lista simplesmente encadeada é `typedef struct ListaEncadeada ListaEncadeada;`. A definição completa está no arquivo de implementação. Um cliente pode escrever:

```c
#include "lista_encadeada.h"

int main(void) {
    ListaEncadeada *lista = lista_encadeada_criar();
    if (lista == NULL) {
        return 1;
    }
    if (!lista_encadeada_inserir_fim(lista, 42)) {
        lista_encadeada_destruir(lista);
        return 1;
    }
    lista_encadeada_imprimir(lista);
    lista_encadeada_destruir(lista);
    return 0;
}
```

## Exemplo de tipo completo em C — `Ponto 2D`

Este registro de valor é propositalmente público para demonstrar a diferença entre `.` e `->`; não é um exemplo de encapsulamento imposto pelo compilador.

### `ponto.h` — interface pública (TAD)

```c
typedef struct {
    float x;
    float y;
} Ponto;

/* cria um ponto no heap e retorna ponteiro */
Ponto *ponto_criar(float x, float y);

/* libera a memória */
void ponto_destruir(Ponto *p);

/* calcula a distância até a origem */
float ponto_distancia_origem(const Ponto *p);
```

### `main.c` — implementação e uso do registro no mesmo exemplo

```c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "ponto.h"

Ponto *ponto_criar(float x, float y) {
    Ponto *p = malloc(sizeof(Ponto));
    if (p == NULL) {
        return NULL;
    }
    p->x = x;   /* acesso via ponteiro: usa -> */
    p->y = y;
    return p;
}

void ponto_destruir(Ponto *p) { free(p); }

float ponto_distancia_origem(const Ponto *p) {
    return sqrtf(p->x * p->x + p->y * p->y);
}

int main(void) {
    /* 1. Acesso por PONTEIRO — operador -> */
    Ponto *dinamico = ponto_criar(3.0f, 4.0f);
    if (dinamico == NULL) {
        return 1;
    }
    printf("Ponteiro  -> x=%.1f, y=%.1f, dist=%.1f\n",
           dinamico->x, dinamico->y,
           ponto_distancia_origem(dinamico));
    ponto_destruir(dinamico);

    /* 2. Acesso por VALOR (struct na pilha) — operador . */
    Ponto estatico = {6.0f, 8.0f};
    printf("Por valor  . x=%.1f, y=%.1f, dist=%.1f\n",
           estatico.x, estatico.y,
           ponto_distancia_origem(&estatico));

    return 0;
}
```

### Diferença entre `.` e `->`

| Situação | Operador | Exemplo |
|----------|----------|---------|
| Variável local do tipo struct (duração automática) | `.` | `estatico.x` |
| Ponteiro para struct (aqui alocada dinamicamente) | `->` | `dinamico->x` |

`p->x` é equivalente a `(*p).x` — o `->` desreferencia o ponteiro e acessa o campo em uma etapa.

---

## Por que usar TAD?

| Motivo | Benefício prático |
|--------|-------------------|
| **Encapsulamento** | A implementação pode mudar sem afetar quem usa o TAD |
| **Manutenção** | Bugs ficam isolados dentro do módulo |
| **Reutilização** | O mesmo TAD pode ser usado em projetos diferentes |
| **Legibilidade** | O código cliente fica mais expressivo e de alto nível |
| **Testabilidade** | É possível testar cada operação de forma independente |

---

Voltar para o [índice da documentação](./README.md).
