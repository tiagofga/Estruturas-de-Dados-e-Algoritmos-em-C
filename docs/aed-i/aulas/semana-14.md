# Aula 14 - Quick Sort

[Percurso AED I](../README.md) · [Aula](../aulas/semana-14.md) · [Notas de aula](../notas-de-aula/semana-14.md) · [Estudo guiado](../estudos-guiados/semana-14.md) · [Laboratório](../laboratorios/semana-14.md) · [Atividades](../atividades/semana-14.md)

Referência: [MetodosOrdenacao](../../MetodosOrdenacao.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Objetivos

Rastrear partição em três vias e limitar profundidade recursiva.

## Sequência sugerida

1. Diagnóstico: Por que não avançar i após trocar com gt?
2. Exposição: O módulo usa mediana de três e partição em menores, iguais e maiores. Recursão apenas no lado menor limita pilha mesmo quando partições são desequilibradas. A mediana de três não elimina pior caso quadrático.
3. Demonstração: Com pivô 3, [3,1,3,2,3,4] termina a partição com regiões [1,2], [3,3,3], [4] (ordem interna pode variar).
4. Prática: Testar vetor inverso, duplicatas e extremos INT_MIN/INT_MAX.
5. Síntese: Melhor Θ(n) para todos iguais; médio O(n log n) sob distribuição usual; pior O(n²); pilha O(log n).

## Diagrama

```mermaid
flowchart TD
 A[Intervalo] --> B[Partição em três vias]
 B --> C[Menores]
 B --> D[Iguais]
 B --> E[Maiores]
 C --> F[Ordenar]
 E --> F
```

## Ilustração

![Quick Sort: sequência de estados](../../assets/images/ordenacao/quick.svg)

## Organização dos encontros teóricos

| Tempo | Encontro 1: Particionamento e escolha de pivô | Encontro 2: Três regiões, recorrências e profundidade |
| --- | --- | --- |
| 10 min | Diagnóstico | Retomada |
| 30 min | Decomposição e operações | Provas e análise |
| 25 min | Rastreamento manual | Demonstração em C |
| 25 min | Exercícios | Simulação e casos-limite |
| 10 min | Síntese | Avaliação formativa |

## Simulação interativa

<div class="aed-simulator" data-simulator="quick"></div>

Observe os intervalos ativos, as comparações e as escritas no vetor. A representação usa pivô central no Quick Sort e buffer auxiliar no Merge Sort.
