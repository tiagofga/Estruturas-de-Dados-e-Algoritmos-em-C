# Aula 07 - Listas simplesmente encadeadas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-07.md) · [Notas de aula](../notas-de-aula/semana-07.md) · [Estudo guiado](../estudos-guiados/semana-07.md) · [Laboratório](../laboratorios/semana-07.md) · [Atividades](../atividades/semana-07.md)

Referência: [ListasEncadeadas](../../ListasEncadeadas.md) · [Lista temática](../../exercicios/01-listas.md).

## Objetivos

Atualizar ligações sem perder nós; remover primeira ocorrência com segurança.

## Sequência sugerida

1. Diagnóstico: Por que guardar o sucessor antes de free?
2. Exposição: Cada nó guarda valor e sucessor. O último aponta para NULL. O módulo existente é opaco e não guarda ponteiro de fim; inserir no fim exige percurso. O exemplo usa ponteiro para ponteiro para tratar início e meio uniformemente. Todos os nós removidos devem ter sido alocados dinamicamente.
3. Demonstração: 10 → 20 → 30 → NULL. Remover 20 faz 10 apontar para 30 antes de liberar 20.
4. Prática: Testar duplicatas e confirmar remoção da primeira ocorrência.
5. Síntese: Busca e remoção por valor O(n); inserção no início Θ(1); espaço Θ(n).

## Encontros teóricos

| Tempo | Encontro 1: Nós, ponteiros e representação | Encontro 2: Inserção, remoção e invariantes |
| --- | --- | --- |
| 10 min | Diagnóstico | Retomada |
| 30 min | Representação | Contratos e invariantes |
| 25 min | Rastreamento | Demonstração em C |
| 25 min | Exercícios | Análise de custo |
| 10 min | Síntese | Avaliação formativa |

## Diagrama

```mermaid
flowchart LR
 H[inicio] --> A[10]
 A --> B[20]
 B --> C[30]
 C --> N[NULL]
 A -. nova ligação .-> C
```

## Ilustração

![Religação após remoção intermediária](../../assets/images/listas/encadeada.svg)

## Simulação interativa

<div class="aed-simulator" data-simulator="linked"></div>

Explore os controles e registre a previsão do próximo estado antes de executar a operação. O modelo é didático e não representa endereços físicos nem tempos reais de execução.
