# Aula 03 — Recursividade

[Percurso AED I](../README.md) · [Aula](../aulas/semana-03.md) · [Notas de aula](../notas-de-aula/semana-03.md) · [Estudo guiado](../estudos-guiados/semana-03.md) · [Laboratório](../laboratorios/semana-03.md) · [Atividades](../atividades/semana-03.md)

Referência: [Algoritmos](../../Algoritmos.md).

## Objetivos

Definir caso base, redução do problema e custo da pilha.

## Sequência sugerida

1. Diagnóstico: Qual o caso base?
2. Exposição: Uma função recursiva deve progredir para um caso base. Cada chamada pode consumir um frame de pilha. A busca binária reduz o intervalo pela metade e exige vetor ordenado. Usar intervalo semiaberto evita subtração abaixo de zero.
3. Demonstração: Buscar 2 em [1,3,5,7]: intervalos [0,4), [0,2), [0,1), [1,1).
4. Prática: Implementar fatorial com limite explícito para evitar overflow.
5. Síntese: Pior caso Θ(log n) para n≥2, espaço auxiliar O(log n) sem otimização de cauda.

## Fluxo de aprendizagem

```mermaid
flowchart TD
 A["Intervalo semiaberto"] --> B{"Intervalo vazio?"}
 B -->|Sim| C["Ausente"]
 B -->|Não| D["Calcular meio"]
 D --> E{"Chave igual?"}
 E -->|Sim| F["Encontrado"]
 E -->|Não| G{"Chave menor?"}
 G -->|Sim| H["Recorrer à esquerda"]
 G -->|Não| I["Recorrer à direita"]
 H --> B
 I --> B
```

## Ilustração

![Redução do intervalo recursivo](../../assets/images/fundamentos/recursao.svg)
