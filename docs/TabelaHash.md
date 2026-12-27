# Tabela Hash — Encadeamento Separado

**Português** | [English](./en/HashTable.md)

## Objetivos de aprendizagem

- Explicar hash, colisões e encadeamento separado.
- Calcular o fator de carga e prever quando ocorre o redimensionamento.
- Distinguir custo esperado, amortizado e pior caso.

## Representação

Uma tabela hash associa chaves inteiras a valores inteiros. Armazena um vetor de ponteiros para baldes; a função hash calcula um índice a partir da chave e da capacidade atual. Nesta implementação, o inteiro é convertido para unsigned, misturado com deslocamentos e multiplicações e reduzido módulo o número de baldes. Chaves e valores negativos são aceitos. O tipo público é opaco.

Chaves diferentes podem cair no mesmo balde. O diagrama usa chaves hipotéticas k1 e k2 para mostrar uma colisão; não afirma saídas específicas da função hash real. Uma busca calcula o balde e compara as chaves reais na cadeia.

```mermaid
flowchart LR
    accTitle: Encadeamento separado com duas chaves no mesmo balde
    B0["Balde 0"] --> N0["NULL"]
    B1["Balde 1"] --> K1["(k1, 10)"] --> K2["(k2, 20)"] --> N1["NULL"]
    B2["Balde 2"] --> K3["(k3, 30)"] --> N2["NULL"]
    B3["Balde 3"] --> N3["NULL"]
```

## Operações principais

```c
TabelaHash *tabela_hash_criar(size_t capacidade);
void tabela_hash_destruir(TabelaHash *tabela);
int tabela_hash_inserir(TabelaHash *tabela, int chave, int valor);
int tabela_hash_buscar(const TabelaHash *tabela, int chave, int *valor);
int tabela_hash_remover(TabelaHash *tabela, int chave);
int tabela_hash_contem(const TabelaHash *tabela, int chave);
size_t tabela_hash_tamanho(const TabelaHash *tabela);
size_t tabela_hash_capacidade(const TabelaHash *tabela);
double tabela_hash_fator_carga(const TabelaHash *tabela);
void tabela_hash_imprimir(const TabelaHash *tabela);
const char *tabela_hash_complexidade(void);
```

- Criação recebe capacidade inicial positiva; falha retorna NULL.
- Inserção retorna 1 para nova chave ou atualização e 0 para argumento inválido ou falha de alocação/tamanho. Atualizar não aumenta o tamanho.
- Busca retorna 1 e escreve o valor apenas se encontrado; saída nula falha. Remoção retorna 1 se a chave for removida.
- A capacidade não diminui automaticamente. Destruição libera todos os nós e baldes pertencentes à tabela.

## Fator de carga e redimensionamento

O fator de carga é α = n / m, em que n é a quantidade de chaves distintas e m a quantidade de baldes. Colisões podem ocorrer mesmo com α inferior a 1. Antes de inserir uma nova chave que faria ultrapassar 0,75, a capacidade dobra. O limite é calculado como ⌊3m/4⌋ com aritmética inteira que evita overflow.

| Chaves | Baldes | Fator de carga |
|---:|---:|---:|
| 2 | 4 | 0.50 |
| 3 | 4 | 0.75 |
| 4 | 8 | 0.50 |
| 6 | 8 | 0.75 |
| 7 | 16 | 0.4375 |

### Como ocorre o rehash


```mermaid
flowchart TD
    accTitle: Inserção de chave e rehash condicional
    A["Calcular balde e buscar cadeia"] --> B{"Chave existente?"}
    B -->|Sim| C["Atualizar valor; retornar 1"]
    B -->|Não| D["Alocar novo nó"]
    D --> E{"Alocação deu certo?"}
    E -->|Não| X["Retornar 0; sem alteração"]
    E -->|Sim| F{"Ultrapassaria carga 0,75?"}
    F -->|Não| I["Religar nó; incrementar tamanho"]
    F -->|Sim| G["Alocar vetor com dobro de baldes"]
    G --> H{"Sucesso?"}
    H -->|Não| Y["Liberar novo nó; retornar 0"]
    H -->|Sim| J["Recalcular índices e religar nós existentes"] --> I
    I --> R["Retornar 1"]
```


O novo nó é alocado primeiro; o novo vetor de baldes é alocado antes de modificar os elos existentes. A implementação recalcula cada índice, religa os nós sem copiá-los, libera o vetor anterior e insere o novo nó. Falha de alocação ou overflow deixa as chaves, valores, capacidade e tamanho anteriores inalterados.

## Invariantes

- Cada chave distinta ocorre em exatamente um balde, no índice determinado pela capacidade atual.
- Cada cadeia termina em NULL e não tem ciclos; o tamanho conta as chaves distintas alcançáveis.
- Inserir nova chave incrementa o tamanho, atualizar não o altera e remover com sucesso o decrementa.
- Inserção bem-sucedida mantém a carga menor ou igual a 0,75; a capacidade permanece positiva.

## Complexidade

| Operação | Esperado | Pior caso |
|---|---|---|
| Inserir | O(1) amortizado | O(n) |
| Buscar / remover | O(1) | O(n) |
| Rehash | O(n + m) | O(n + m) |
| Espaço | O(n + m) | O(n + m) |

Busca/remoção esperadas custam O(1 + α) sob distribuição adequada das chaves. Uma distribuição patológica pode concentrar todas em uma cadeia. Um rehash percorre os baldes e nós; no limiar de crescimento m = O(n + 1), e a série geométrica dos custos de duplicação fornece inserção esperada amortizada O(1). Uma inserção individual ainda pode ser cara.

## Exemplo C


```c
#include "tabela_hash.h"
#include <stdio.h>

int main(void) {
    TabelaHash *tabela = tabela_hash_criar(4U);
    if (tabela == NULL) {
        return 1;
    }
    for (int i = 0; i < 4; ++i) {
        if (!tabela_hash_inserir(tabela, i, i * 10)) {
            tabela_hash_destruir(tabela);
            return 1;
        }
    }
    int valor = 0;
    if (!tabela_hash_inserir(tabela, 2, 99) ||
        !tabela_hash_buscar(tabela, 2, &valor)) {
        tabela_hash_destruir(tabela);
        return 1;
    }
    printf("n=%zu m=%zu alpha=%.2f valor=%d\n",
           tabela_hash_tamanho(tabela), tabela_hash_capacidade(tabela),
           tabela_hash_fator_carga(tabela), valor);
    tabela_hash_destruir(tabela);
    return 0;
}
```


Saída esperada: `n=4 m=8 alpha=0.50 valor=99`.

## Exercícios e testes

Preveja a capacidade antes e depois da quarta inserção distinta e verifique se atualizar uma chave existente não a altera. Compare crescimento automático com uma variante fixa usando as mesmas chaves, função hash e ordem de entrada. Registre carga, comprimento máximo de cadeia e tempo. Os testes incluem colisões, expansões, chaves extremas e falhas controladas de alocação via GNU ld. Consulte a [lista de exercícios](./exercicios/03-hash-heap.md) e os [benchmarks](./Benchmarks.md).
