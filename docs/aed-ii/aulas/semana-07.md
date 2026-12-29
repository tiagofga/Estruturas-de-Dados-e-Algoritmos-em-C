# Aula 07 — Heap e fila de prioridade

[Percurso AED II](../README.md) · [Aula](../aulas/semana-07.md) · [Notas de aula](../notas-de-aula/semana-07.md) · [Estudo guiado](../estudos-guiados/semana-07.md) · [Laboratório](../laboratorios/semana-07.md) · [Atividades](../atividades/semana-07.md)

Referência: [Heap](../../Heap.md) · [Exercícios](../../exercicios/03-hash-heap.md).

## Objetivos

Explicar invariantes, rastrear operações e justificar custos de Heap e fila de prioridade.

## Sequência sugerida

1. Diagnóstico: Por que um heap não é necessariamente um vetor ordenado?
2. Exposição: Heap máximo mantém cada pai maior ou igual aos filhos. Inserção sobe; extração substitui a raiz pelo último elemento e desce. Construção bottom-up custa O(n); Heap Sort usa extrações no próprio vetor e não é estável.
3. Demonstração: Inserir 70 em [40,10] gera [70,10,40]; extrair 70 restaura [40,10].
4. Prática: Testar capacidade máxima, duplicatas e negativos; comparar heap_construir com inserções sucessivas no módulo real.
5. Síntese: Consulta O(1), subida/descida O(log n), construção O(n), Heap Sort O(n log n) e espaço auxiliar O(1). O exemplo usa capacidade fixa; o módulo real é dinâmico.

## Diagrama

```mermaid
flowchart TD
 A[40] --> B[10]
 A --> C[70]
 D[70] --> E[10]
 D --> F[40]
```

## Ilustração

![Heap e fila de prioridade: Inserir 70 em [40,10] gera [70,10,40]; extrair 70 restaura [40,10].](../../assets/images/heap/subida.svg)
