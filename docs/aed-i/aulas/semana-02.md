# Aula 02 — Ponteiros e alocação dinâmica

[Percurso AED I](../README.md) · [Aula](../aulas/semana-02.md) · [Notas de aula](../notas-de-aula/semana-02.md) · [Estudo guiado](../estudos-guiados/semana-02.md) · [Laboratório](../laboratorios/semana-02.md) · [Atividades](../atividades/semana-02.md)

Referência: [SegurancaMemoria](../../SegurancaMemoria.md).

## Objetivos

Distinguir endereço, valor, propriedade e tempo de vida; validar alocação.

## Sequência sugerida

1. Diagnóstico: Por que testar overflow antes de multiplicar?
2. Exposição: Um ponteiro armazena um endereço. Objetos alocados por malloc permanecem vivos até free. Copiar um ponteiro não duplica o objeto. A multiplicação do tamanho deve ser validada antes de alocar; falha de realloc não libera o bloco original.
3. Demonstração: O chamador recebe um bloco, escreve no índice 2 e libera o bloco uma única vez.
4. Prática: Implementar redimensionamento com ponteiro temporário.
5. Síntese: Inicialização de n elementos: Θ(n) no modelo usual; armazenamento Θ(n).

## Fluxo de aprendizagem

```mermaid
flowchart TD
 A["Solicitar n elementos"] --> B{"Tamanho válido?"}
 B -->|Não| F["Retornar falha"]
 B -->|Sim| C["calloc"]
 C --> D{"Ponteiro não nulo?"}
 D -->|Não| F
 D -->|Sim| E["Usar bloco dentro dos limites"]
 E --> G["free"]
```

## Ilustração

![Ponteiro e memória alocada](../../assets/images/fundamentos/ponteiros.svg)
