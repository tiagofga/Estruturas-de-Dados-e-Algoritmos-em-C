# Notas de aula 07 - Listas simplesmente encadeadas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-07.md) · [Notas de aula](../notas-de-aula/semana-07.md) · [Estudo guiado](../estudos-guiados/semana-07.md) · [Laboratório](../laboratorios/semana-07.md) · [Atividades](../atividades/semana-07.md)

Referência: [ListasEncadeadas](../../ListasEncadeadas.md) · [Lista temática](../../exercicios/01-listas.md).

## Conceitos

Cada nó guarda valor e sucessor. O último aponta para NULL. O módulo existente é opaco e não guarda ponteiro de fim; inserir no fim exige percurso. O exemplo usa ponteiro para ponteiro para tratar início e meio uniformemente. Todos os nós removidos devem ter sido alocados dinamicamente.

## Ilustração

![Religação após remoção intermediária](../../assets/images/listas/encadeada.svg)

## Pseudocódigo

```text
ligação ← endereço do início
enquanto nó existe e valor difere: ligação ← endereço do próximo
se nó inexistente: falha
alvo ← nó; ligação ← sucessor; libere alvo
```

## Exemplo em C

```c
typedef struct No { int valor; struct No *prox; } No;
int inserir(No **h, int x) {
    No *p = malloc(sizeof *p);
    if (!p) return 0;
    p->valor = x; p->prox = *h; *h = p;
    return 1;
}
int remover(No **h, int x) {
    while (*h && (*h)->valor != x) h = &(*h)->prox;
    if (!*h) return 0;
    No *p = *h; *h = p->prox; free(p);
    return 1;
}
```

## Rastreamento

10 → 20 → 30 → NULL. Remover 20 faz 10 apontar para 30 antes de liberar 20.

## Complexidade

Busca e remoção por valor O(n); inserção no início Θ(1); espaço Θ(n).

## Representação e propriedade

Uma lista simplesmente encadeada contém nós com valor e sucessor. A cabeça identifica o primeiro; NULL encerra a lista linear. Os nós alcançáveis devem ser válidos, distintos e terminar em NULL. Se houver contador, ele deve coincidir com o número de nós alcançáveis.

```c
typedef struct No {
    int valor;
    struct No *prox;
} No;
```

Inserir no início requer alocar, verificar sucesso, ligar o sucessor à cabeça anterior e atualizar a cabeça. A religação custa Θ(1), excluindo custo do alocador. Localizar uma posição custa O(n).

## Remoção por ponteiro para ponteiro

```c
#include <stdlib.h>
int remover(No **cabeca, int x) {
    if (!cabeca) return 0;
    No **elo = cabeca;
    while (*elo && (*elo)->valor != x)
        elo = &(*elo)->prox;
    if (!*elo) return 0;
    No *vitima = *elo;
    *elo = vitima->prox;
    free(vitima);
    return 1;
}
```

O contrato exige lista linear válida e propriedade dos nós. Elo designa a cabeça ou o campo prox do predecessor. Para 10,20,30, remover 20 atualiza prox de 10 para apontar a 30 antes de liberar 20.

## Corretude

Antes de cada iteração, os nós anteriores ao elo não contêm a chave. Avançar preserva essa propriedade. Ao terminar, ou não existe nó restante ou a primeira ocorrência foi encontrada. A religação preserva a ordem dos demais nós. O custo de busca é O(n), a religação é Θ(1) e o espaço auxiliar é Θ(1).

Para destruir a lista, guarde o sucessor antes de liberar o nó atual. Ler prox após free é comportamento indefinido. Teste lista vazia, unitária, duplicatas, chave ausente e remoção nas extremidades. Se houver cauda, atualize-a ao remover o último nó.

## Referências complementares

- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.
- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
