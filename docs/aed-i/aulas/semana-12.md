# Aula 12 - Ordenação quadrática

[Percurso AED I](../README.md) · [Aula](../aulas/semana-12.md) · [Notas de aula](../notas-de-aula/semana-12.md) · [Estudo guiado](../estudos-guiados/semana-12.md) · [Laboratório](../laboratorios/semana-12.md) · [Atividades](../atividades/semana-12.md)

Referência: [MetodosOrdenacao](../../MetodosOrdenacao.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Objetivos

Comparar trocas, deslocamentos, estabilidade e adaptatividade.

## Sequência sugerida

1. Diagnóstico: Qual algoritmo faz sempre n(n−1)/2 comparações?
2. Exposição: Bubble troca adjacentes fora de ordem e pode parar cedo. Selection seleciona o mínimo do sufixo e faz poucas trocas, mas não é estável na forma usual. Insertion mantém prefixo ordenado e desloca elementos maiores; é estável se não deslocar iguais.
3. Demonstração: Insertion em [3,1,2]: [1,3,2] → [1,2,3]. Selection em [2a,2b,1] troca 1 com 2a, invertendo iguais.
4. Prática: Contar trocas e deslocamentos separadamente.
5. Síntese: Pior Θ(n²) nos três; melhor Θ(n) para Bubble otimizado e Insertion, Θ(n²) para Selection; espaço Θ(1).

## Diagrama

```mermaid
flowchart TD
 A["Prefixo inicial"] --> B{"Há próxima chave?"}
 B -->|Não| D["Ordenado"]
 B -->|Sim| C["Inserir chave no prefixo"]
 C --> B
```

## Ilustração

![Ordenação quadrática: sequência de estados](../../assets/images/ordenacao/quadratica.svg)

## Organização dos encontros teóricos

| Tempo | Encontro 1: Bubble Sort e Selection Sort | Encontro 2: Insertion Sort, estabilidade e adaptatividade |
| --- | --- | --- |
| 10 min | Diagnóstico | Retomada |
| 30 min | Contratos e algoritmos | Invariantes e análise |
| 25 min | Rastreamento manual | Demonstração em C |
| 25 min | Exercícios | Simulação e comparação |
| 10 min | Síntese | Avaliação formativa |

## Simulação interativa

<div class="aed-simulator" data-simulator="sort"></div>

Altere a entrada e o algoritmo. Preveja a próxima operação antes de avançar. As contagens representam operações sobre chaves, não instruções de máquina.
