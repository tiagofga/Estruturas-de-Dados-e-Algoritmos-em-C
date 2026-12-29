# Aula 02 - Ponteiros e alocação dinâmica

[Percurso AED I](../README.md) · [Aula](../aulas/semana-02.md) · [Notas de aula](../notas-de-aula/semana-02.md) · [Estudo guiado](../estudos-guiados/semana-02.md) · [Laboratório](../laboratorios/semana-02.md) · [Atividades](../atividades/semana-02.md)

Referência: [SegurancaMemoria](../../SegurancaMemoria.md).


## Objetivos

- Interpretar endereços e aliases.
- Aplicar aritmética de ponteiros dentro dos limites.
- Distinguir escopo, duração e propriedade.
- Validar tamanhos e retornos de alocação.
- Redimensionar sem perder o proprietário.
- Analisar custos e erros de memória.

## Encontro 1 - Ponteiros e memória

| Tempo | Atividade |
| --- | --- |
| 10 min | Diagnóstico de conhecimentos prévios |
| 30 min | Endereços, tipos, aliases e vetores |
| 30 min | Rastreamento de troca por endereço |
| 20 min | Exercícios de previsão de estados |
| 10 min | Síntese e avaliação formativa |

## Encontro 2 - Alocação dinâmica e segurança

| Tempo | Atividade |
| --- | --- |
| 10 min | Retomada |
| 30 min | Propriedade, malloc, calloc, realloc e free |
| 25 min | Demonstração em C |
| 25 min | Simulação e análise de casos-limite |
| 10 min | Avaliação formativa |

## Simulação interativa

<div class="aed-simulator" data-simulator="memory"></div>

A representação é conceitual; não reproduz endereços reais nem a organização física da pilha. Use os controles para prever e conferir cada estado.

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
