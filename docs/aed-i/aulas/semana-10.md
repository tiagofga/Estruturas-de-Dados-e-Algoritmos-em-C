# Aula 10 - Filas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-10.md) · [Notas de aula](../notas-de-aula/semana-10.md) · [Estudo guiado](../estudos-guiados/semana-10.md) · [Laboratório](../laboratorios/semana-10.md) · [Atividades](../atividades/semana-10.md)

Referência: [Fila](../../Fila.md) · [Lista temática](../../exercicios/02-pilhas-filas.md).

## Objetivos

Manter índices circulares e distinguir fila cheia de vazia.

## Sequência sugerida

1. Diagnóstico: Como distinguir cheio de vazio quando inicio=fim?
2. Exposição: FIFO preserva a ordem de chegada. O módulo usa array circular de capacidade fixa. inicio indica a próxima remoção; fim a próxima inserção; tamanho distingue cheio e vazio mesmo quando os índices coincidem. O exemplo usa capacidade três e armazenamento embutido.
3. Demonstração: Enfileirar 10,20,30; remover 10; inserir 40 na posição física 0. Ordem lógica: 20,30,40.
4. Prática: Simular atendimento com chegadas e saídas intercaladas.
5. Síntese: Enfileirar e desenfileirar Θ(1); armazenamento Θ(capacidade).

## Diagrama

```mermaid
flowchart LR
 A[0] --> B[1]
 B --> C[2]
 C --> A
```

## Ilustração

![Ordem física e lógica do buffer circular](../../assets/images/filas/fifo.svg)

## Organização dos encontros teóricos

| Tempo | Encontro 1: Semântica FIFO e representações | Encontro 2: Buffer circular e escalonamento |
| --- | --- | --- |
| 10 min | Diagnóstico | Retomada |
| 30 min | Representações e operações | Invariantes e corretude |
| 25 min | Rastreamento | Demonstração em C |
| 25 min | Exercícios | Simulação e casos-limite |
| 10 min | Síntese | Avaliação formativa |

## Simulação interativa

<div class="aed-simulator" data-simulator="queue"></div>

Capacidade didática de quatro elementos. Observe a ordem lógica e os estados de falha.
