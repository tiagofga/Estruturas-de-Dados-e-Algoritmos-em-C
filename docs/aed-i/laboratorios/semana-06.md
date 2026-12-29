# Laboratório 06 - Listas sequenciais

[Percurso AED I](../README.md) · [Aula](../aulas/semana-06.md) · [Notas de aula](../notas-de-aula/semana-06.md) · [Estudo guiado](../estudos-guiados/semana-06.md) · [Laboratório](../laboratorios/semana-06.md) · [Atividades](../atividades/semana-06.md)

Referência: [Lista](../../Lista.md) · [Lista temática](../../exercicios/01-listas.md).

## Objetivo

Manter tamanho e capacidade; distinguir deslocamento de realocação.

## Exemplo reproduzível

Salve como `semana-06.c`. O exemplo é independente dos módulos originais e pressupõe argumentos válidos, salvo as falhas explicitamente testadas.

```c
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

int remover(int *v, size_t *n, size_t pos) {
    if (!v || !n || pos >= *n) return 0;
    for (size_t i = pos; i < *n - 1; ++i)
        v[i] = v[i + 1];
    --*n;
    return 1;
}

int main(void) {
    int v[] = {10, 20, 30, 40};
    size_t n = 4;
    assert(remover(v, &n, 1));
    assert(n == 3 && v[1] == 30 && v[2] == 40);
    assert(!remover(v, &n, 3));
    assert(remover(v, &n, 2));
    assert(remover(v, &n, 0));
    assert(remover(v, &n, 0));
    assert(!remover(v, &n, 0));
    assert(!remover(NULL, &n, 0));
    assert(!remover(v, NULL, 0));
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-06.c -o semana-06
./semana-06
```

Resultado esperado: saída vazia e código zero, com memória suficiente.

## Extensões

1. Implementar inserção posicional com capacidade fixa e testar lista cheia.
2. Instrumentar deslocamentos para posições inicial, central e final.
3. Comparar com lista dinâmica do repositório, incluindo crescimento e falha de alocação.

## Entrega

Código, testes, comandos e análise de complexidade. Não altere os módulos originais.

## Contrato adicional

O comprimento lógico deve ser menor ou igual à capacidade física.

## Roteiro supervisionado (100 minutos)

- 15 min: prever estados e invariantes.
- 25 min: executar o exemplo original.
- 30 min: implementar inserção e remoção posicional.
- 20 min: testar casos-limite com sanitizers.
- 10 min: registrar resultados e justificar custos.
