# Notas de aula 02 — Ponteiros e alocação dinâmica

[Percurso AED I](../README.md) · [Aula](../aulas/semana-02.md) · [Notas de aula](../notas-de-aula/semana-02.md) · [Estudo guiado](../estudos-guiados/semana-02.md) · [Laboratório](../laboratorios/semana-02.md) · [Atividades](../atividades/semana-02.md)

Referência: [SegurancaMemoria](../../SegurancaMemoria.md).

## Conceitos

Um ponteiro armazena um endereço. Objetos alocados por malloc permanecem vivos até free. Copiar um ponteiro não duplica o objeto. A multiplicação do tamanho deve ser validada antes de alocar; falha de realloc não libera o bloco original.

## Ilustração

![Ponteiro e memória alocada](../../assets/images/fundamentos/ponteiros.svg)

## Pseudocódigo

```text
se n inválido ou multiplicação excede SIZE_MAX: retorne NULL
aloque n inteiros inicializados
retorne ponteiro
```

## Exemplo em C

```c
int *criar(size_t n) {
    if (n == 0 || n > SIZE_MAX / sizeof(int)) return NULL;
    return calloc(n, sizeof(int));
}
```

A asserção de sucesso pressupõe memória suficiente para três inteiros. O teste SIZE_MAX verifica a rejeição de tamanho, não simula falha real do alocador.

## Rastreamento

O chamador recebe um bloco, escreve no índice 2 e libera o bloco uma única vez.

## Complexidade

Inicialização de n elementos: Θ(n) no modelo usual; armazenamento Θ(n).
