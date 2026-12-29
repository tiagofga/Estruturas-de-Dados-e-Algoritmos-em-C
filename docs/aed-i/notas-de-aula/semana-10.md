# Notas de aula 10 - Filas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-10.md) · [Notas de aula](../notas-de-aula/semana-10.md) · [Estudo guiado](../estudos-guiados/semana-10.md) · [Laboratório](../laboratorios/semana-10.md) · [Atividades](../atividades/semana-10.md)

Referência: [Fila](../../Fila.md) · [Lista temática](../../exercicios/02-pilhas-filas.md).

## Conceitos

FIFO preserva a ordem de chegada. O módulo usa array circular de capacidade fixa. inicio indica a próxima remoção; fim a próxima inserção; tamanho distingue cheio e vazio mesmo quando os índices coincidem. O exemplo usa capacidade três e armazenamento embutido.

## Ilustração

![Ordem física e lógica do buffer circular](../../assets/images/filas/fifo.svg)

## Pseudocódigo

```text
enfileirar: se cheio, falha; escreva em fim; fim ← (fim+1) mod capacidade; tamanho++
desenfileirar: se vazio, falha; leia inicio; avance inicio circularmente; tamanho--
```

## Exemplo em C

```c
enum { CAP = 3 };
typedef struct { int v[CAP]; size_t ini, fim, n; } Fila;
int entrar(Fila *f, int x) {
    if (f->n == CAP) return 0;
    f->v[f->fim] = x;
    f->fim = (f->fim + 1) % CAP; ++f->n;
    return 1;
}
int sair(Fila *f, int *x) {
    if (!f->n || !x) return 0;
    *x = f->v[f->ini];
    f->ini = (f->ini + 1) % CAP; --f->n;
    return 1;
}
```

## Rastreamento

Enfileirar 10,20,30; remover 10; inserir 40 na posição física 0. Ordem lógica: 20,30,40.

## Complexidade

Enfileirar e desenfileirar Θ(1); armazenamento Θ(capacidade).

## Semântica FIFO

Uma fila remove o elemento inserido há mais tempo entre os ainda presentes. Enqueue insere no fim, dequeue remove do início e front consulta o primeiro. A ordem de chegada é preservada. Uma fila encadeada com cabeça e cauda permite religação constante nas duas extremidades; ao remover o último nó, ambas devem tornar-se NULL.

Uma fila sequencial ingênua pode deslocar todos os elementos após dequeue, custando Θ(n). Manter índices circulares evita deslocamentos e reaproveita posições físicas liberadas.

## Buffer circular

Considere capacidade C positiva, índice ini e quantidade n. O invariante é 0 <= n <= C e 0 <= ini < C. O elemento lógico k ocupa (ini+k) mod C. O próximo índice de inserção é (ini+n) mod C. O contador distingue cheio e vazio mesmo quando os índices de início e fim coincidem.

```c
#include <stddef.h>
enum { CAP = 4 };
typedef struct { int v[CAP]; size_t ini, n; } Fila;

int enqueue(Fila *f, int x) {
    if (f->n == CAP) return 0;
    size_t fim = (f->ini + f->n) % CAP;
    f->v[fim] = x;
    ++f->n;
    return 1;
}
int dequeue(Fila *f, int *saida) {
    if (f->n == 0) return 0;
    *saida = f->v[f->ini];
    f->ini = (f->ini + 1) % CAP;
    --f->n;
    return 1;
}
```

Contrato: f aponta para fila inicializada, saida é válida e independente da representação. A capacidade fixa pequena garante que a soma dos índices seja representável. Para capacidades arbitrárias, trate também overflow na aritmética dos índices.

## Rastreamento resolvido

| Operação | ini | n | Ordem lógica |
| --- | --- | --- | --- |
| Inicializar | 0 | 0 | [] |
| enqueue(10), enqueue(20), enqueue(30) | 0 | 3 | [10,20,30] |
| dequeue | 1 | 2 | [20,30] |
| enqueue(40) | 1 | 3 | [20,30,40] |
| enqueue(50) | 1 | 4 | [20,30,40,50] |

O último estado possui vetor físico [50,20,30,40]. A ordem física difere da lógica. Uma tentativa adicional de enqueue deve falhar sem sobrescrever o primeiro elemento.

## Corretude e custo

Enqueue escreve na posição imediatamente posterior aos n elementos lógicos e incrementa n. Dequeue devolve o elemento lógico zero e avança ini, fazendo o antigo elemento lógico um tornar-se o primeiro. Ambos preservam os limites do contador e a ordem dos elementos restantes. As operações custam Θ(1) no modelo RAM, com espaço auxiliar Θ(1) e armazenamento Θ(C).

Uma fila circular redimensionável precisa copiar elementos em ordem lógica para o novo vetor, reiniciar ini em zero e atualizar capacidade somente após sucesso. Copiar diretamente a ordem física pode alterar a semântica FIFO.

## Aplicações e distinções

Filas aparecem em BFS, processamento de tarefas e buffers de comunicação. Uma fila de prioridade não é FIFO em geral: a remoção depende de prioridade. Em escalonamento round-robin, uma tarefa não concluída retorna ao fim da fila. Em sistemas concorrentes, a implementação apresentada não é thread-safe; sincronização e políticas de bloqueio exigem contratos adicionais.

## Referências complementares

- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.
- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
