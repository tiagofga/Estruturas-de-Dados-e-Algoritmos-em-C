# Tipo Abstrato de Dados (TAD)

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
São os valores armazenados e gerenciados pela estrutura.  
Exemplos: a lista de elementos de uma fila, o nó raiz de uma árvore, o saldo de uma conta bancária.

### Ações (operações)
São as funções que operam sobre os dados, formando a interface pública do TAD.  
Exemplos: `inserir`, `remover`, `buscar`, `esta_vazia`, `destruir`.

Em um TAD opaco, o cliente só acessa as operações. Em C, structs públicas também podem implementar TADs, mas o encapsulamento depende da disciplina de uso.

---

## Exemplo básico em C

Abaixo um registro de valor **Ponto 2D**, propositalmente exposto para demonstrar as duas formas de acesso em C. Não é um exemplo de tipo opaco.

```c
/* ── ponto.h ── interface pública (TAD) ── */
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

```c
/* ── main.c ── uso do TAD ── */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "ponto.h"

/* implementação inline para o exemplo */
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
|---|---|---|
| Variável do tipo struct (valor na pilha) | `.` | `estatico.x` |
| Ponteiro para struct (alocado no heap) | `->` | `dinamico->x` |

`p->x` é equivalente a `(*p).x` — o `->` desreferencia o ponteiro e acessa o campo em uma etapa.

---

## Por que usar TAD?

| Motivo | Benefício prático |
|---|---|
| **Encapsulamento** | A implementação pode mudar sem afetar quem usa o TAD |
| **Manutenção** | Bugs ficam isolados dentro do módulo |
| **Reutilização** | O mesmo TAD pode ser usado em projetos diferentes |
| **Legibilidade** | O código que usa o TAD fica mais expressivo e de alto nível |
| **Testabilidade** | É possível testar cada operação de forma independente |

---

## Neste repositório

- Os arquivos em `include/` definem a **interface pública** (TAD)
- Os arquivos em `src/` contêm a **implementação interna**

Essa separação facilita manutenção, testes e reutilização, mas não torna automaticamente uma struct opaca. O [inventário de interfaces e contratos de propriedade](../../docs/TAD.md#inventario-e-criterios-de-encapsulamento) apresenta as decisões por módulo e um exemplo realmente opaco.

## Documentação

- [Referência completa em português](../../docs/TAD.md)
- [English reference](../../docs/en/TAD.md)
- [Segurança de memória](../../docs/SegurancaMemoria.md)
