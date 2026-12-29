# Laboratório 02 - Ponteiros e alocação dinâmica

[Percurso AED I](../README.md) · [Aula](../aulas/semana-02.md) · [Notas de aula](../notas-de-aula/semana-02.md) · [Estudo guiado](../estudos-guiados/semana-02.md) · [Laboratório](../laboratorios/semana-02.md) · [Atividades](../atividades/semana-02.md)

Referência: [SegurancaMemoria](../../SegurancaMemoria.md).

## Objetivo

Distinguir endereço, valor, propriedade e tempo de vida; validar alocação.

## Exemplo reproduzível

Salve como `semana-02.c`.

```c
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>

int *criar(size_t n) {
    if (n == 0 || n > SIZE_MAX / sizeof(int)) return NULL;
    return calloc(n, sizeof(int));
}

int main(void) {
    int *v = criar(3);
    assert(v != NULL);
    assert(v[0] == 0);
    v[2] = 7;
    assert(v[2] == 7);
    free(v);
    v = NULL;
    assert(criar(0) == NULL);
    assert(criar(SIZE_MAX) == NULL);
    int *unit = criar(1);
    assert(unit && *unit == 0);
    free(unit);
    return 0;
}
```

A asserção de sucesso pressupõe memória suficiente para três inteiros. O teste SIZE_MAX verifica a rejeição de tamanho, não simula falha real do alocador.

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-02.c -o semana-02
./semana-02
```

Resultado esperado: saída vazia e código de retorno zero.

## Extensões

1. Implementar redimensionamento com ponteiro temporário.
2. Testar preservação de valores após crescimento.
3. Executar sanitizers e explicar como evitar uso após free.

## Entrega

Código, testes, comandos executados e breve análise de complexidade. Não altere os módulos de referência.

## Roteiro supervisionado (100 minutos)

- 15 min: prever resultados e contratos.
- 25 min: compilar e executar o exemplo.
- 30 min: implementar crescimento seguro com realloc e inicialização da área nova .
- 20 min: testar casos-limite com sanitizers e registrar contagens.
- 10 min: discutir resultados e entregar evidências.

## Matriz de testes

| Caso | Resultado esperado |
| --- | --- |
| Tamanho zero | Rejeição |
| SIZE_MAX | Rejeição antes de alocar |
| Crescimento de 3 para 5 | Preservação dos três elementos |
| Falha de alocação simulada por função substituta | Proprietário preservado |
