# Aula 08 - Listas duplas e circulares

[Percurso AED I](../README.md) · [Aula](../aulas/semana-08.md) · [Notas de aula](../notas-de-aula/semana-08.md) · [Estudo guiado](../estudos-guiados/semana-08.md) · [Laboratório](../laboratorios/semana-08.md) · [Atividades](../atividades/semana-08.md)

Referência: [ListasEncadeadas](../../ListasEncadeadas.md) · [Lista temática](../../exercicios/01-listas.md).

## Objetivos

Verificar reciprocidade de ligações e condição de término circular.

## Sequência sugerida

1. Diagnóstico: Qual a invariante entre ant e prox?
2. Exposição: Em lista dupla, se a.prox=b então b.ant=a. Em lista circular não vazia, o último aponta para o primeiro; percorrer até NULL não termina. O laboratório usa três nós automáticos para estudar ligações sem alocação. É um exemplo didático, não um novo módulo de lista circular.
3. Demonstração: 10 ↔ 20 ↔ 30 ↔ 10; retirar 20 exige atualizar os dois sentidos entre 10 e 30.
4. Prática: Testar ciclo unitário com ambos os ponteiros para o próprio nó.
5. Síntese: Religar nós conhecidos Θ(1); localizar nó ou percorrer ciclo Θ(n). contar_ciclo pressupõe ciclo válido contendo h.

## Encontros teóricos

| Tempo | Encontro 1: Listas duplamente encadeadas | Encontro 2: Circularidade e sentinelas |
| --- | --- | --- |
| 10 min | Diagnóstico | Retomada |
| 30 min | Representação | Contratos e invariantes |
| 25 min | Rastreamento | Demonstração em C |
| 25 min | Exercícios | Análise de custo |
| 10 min | Síntese | Avaliação formativa |

## Diagrama

```mermaid
flowchart LR
 A[10] <--> B[20]
 B <--> C[30]
 C <--> A
```

## Ilustração

![Ligações duplas circulares](../../assets/images/listas/circular.svg)

## Simulação interativa

<div class="aed-simulator" data-simulator="circular"></div>

Explore os controles e registre a previsão do próximo estado antes de executar a operação. O modelo é didático e não representa endereços físicos nem tempos reais de execução.
