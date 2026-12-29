# Laboratório 01 — C e ambiente de desenvolvimento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [Makefiles](../../Makefiles.md).

Encontro supervisionado adicional aos dois encontros teóricos (dois horários). Sugestão: 20 minutos para o exemplo original, 30 para tradução separada, 25 para testes, 15 para contagem e 10 para síntese, ajustáveis à duração real.

## Objetivo

Distinguir compilação, ligação e execução; utilizar funções, vetores e testes.

## Exemplo reproduzível

Salve como `semana-01.c`.

```c
#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <limits.h>

int soma(const int *v, size_t n) {
    int s = 0;
    for (size_t i = 0; i < n; ++i) s += v[i];
    return s;
}

int main(void) {
    int v[] = {2, 3, 4};
    assert(soma(v, 3) == 9);
    assert(soma(NULL, 0) == 0);
    int negativos[] = {-4, 0, 2};
    assert(soma(negativos, 3) == -2);
    assert(soma(negativos, 1) == -4);
    return 0;
}
```

O exemplo pressupõe que as somas parciais cabem em int e que v aponta para n elementos quando n > 0.

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-01.c -o semana-01
./semana-01
```

Resultado esperado: saída vazia e código de retorno zero.

## Extensões

1. Separar a função em arquivo .c e declaração em .h.
2. Criar Makefile com alvos all, test e clean.
3. Adicionar testes para vetor unitário e valores negativos.

## Entrega

Código, testes, comandos executados e breve análise de complexidade. Não altere os módulos de referência.


## Experimento 1 — Tradução separada

Após executar o exemplo original, mova a definição de soma para soma.c, declare-a em soma.h com guarda de inclusão e mantenha main e os testes em main.c. Inclua o cabeçalho em ambos os arquivos.

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -c soma.c -o soma.o
gcc -std=c11 -Wall -Wextra -Werror -g -c main.c -o main.o
gcc main.o soma.o -o semana-01
./semana-01
```

Em seguida, tente ligar apenas main.o e registre o diagnóstico esperado. Restaure a ligação correta. Para a versão instrumentada, utilize as opções de sanitizer tanto na compilação dos objetos quanto na ligação.

## Experimento 2 — Matriz de testes

| Entrada | Resultado esperado |
|---|---:|
| Vazia | 0 |
| [7] | 7 |
| [0,0] | 0 |
| [-4,0,2] | -2 |
| [INT_MAX,0] | INT_MAX |

Adicione os casos ainda não cobertos. Não introduza overflow na função original. Em uma extensão opcional, implemente uma variante que verifica os limites antes da adição e retorna sucesso ou erro.

## Experimento 3 — Contagem de operações

Instrumente uma cópia do algoritmo com contador de adições. Execute para tamanhos 0, 1, 8 e 16. Compare com a previsão n. Não confunda a contagem com tempo de relógio.

## Critérios de entrega

Inclua fontes, cabeçalho, Makefile, matriz de testes, registro do erro de ligação e análise do invariante. A CI verifica o programa original; as extensões devem ser executadas e documentadas pelo estudante.
