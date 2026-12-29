# Laboratório 01 — Revisão de complexidade e recursão

[Percurso AED II](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [CustoComputacional](../../CustoComputacional.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Objetivo

Relacionar recorrências, altura e custo.

## Exemplo reproduzível

Salve como `semana-01.c`. Exemplo independente; pressupõe estruturas válidas e acíclicas, argumentos válidos e memória suficiente, salvo falhas testadas.

```c
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

size_t contar(size_t n) {
    if(n<=1) return 1;
    return 1+contar(n/2)+contar(n-n/2);
}

int main(void) {
    assert(contar(1)==1);
    assert(contar(4)==7);
    assert(contar(8)==15);
    assert(contar(0)==1);
    for(size_t k=1;k<32;++k)assert(contar(k)==2*k-1);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-01.c -o semana-01
./semana-01
```

Resultado esperado: saída vazia e código zero.

## Extensões

Instrumentar profundidade máxima; comparar recorrências T(n)=T(n/2)+1 e T(n)=2T(n/2)+n.

## Entrega

Código, testes e análise de complexidade; preserve os módulos originais.

## Contrato adicional

Para n >= 1, a contagem é 2n−1, desde que representável em size_t; n=0 retorna 1.
