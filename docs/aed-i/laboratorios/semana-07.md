# Laboratório 07 - Listas simplesmente encadeadas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-07.md) · [Notas de aula](../notas-de-aula/semana-07.md) · [Estudo guiado](../estudos-guiados/semana-07.md) · [Laboratório](../laboratorios/semana-07.md) · [Atividades](../atividades/semana-07.md)

Referência: [ListasEncadeadas](../../ListasEncadeadas.md) · [Lista temática](../../exercicios/01-listas.md).

## Objetivo

Atualizar ligações sem perder nós; remover primeira ocorrência com segurança.

## Exemplo reproduzível

Salve como `semana-07.c`. O exemplo é independente dos módulos originais e pressupõe argumentos válidos, salvo as falhas explicitamente testadas.

```c
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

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

int main(void) {
    No *h = NULL;
    assert(inserir(&h, 30));
    assert(inserir(&h, 20));
    assert(inserir(&h, 10));
    assert(remover(&h, 20));
    assert(h->valor == 10 && h->prox->valor == 30);
    assert(!remover(&h, 99));
    assert(remover(&h, 10));
    assert(remover(&h, 30));
    assert(h == NULL);
    assert(!remover(&h, 10));
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-07.c -o semana-07
./semana-07
```

Resultado esperado: saída vazia e código zero, com memória suficiente.

## Extensões

1. Testar duplicatas e confirmar remoção da primeira ocorrência.
2. Implementar destruição completa iterativa.
3. Comparar com a API opaca do repositório e documentar propriedade dos nós.

## Entrega

Código, testes, comandos e análise de complexidade. Não altere os módulos originais.

## Contrato adicional

O endereço da cabeça deve ser válido e a lista acíclica.

## Roteiro supervisionado (100 minutos)

- 15 min: prever estados e invariantes.
- 25 min: executar o exemplo original.
- 30 min: implementar inserção e remoção de duplicatas.
- 20 min: testar casos-limite com sanitizers.
- 10 min: registrar resultados e justificar custos.
