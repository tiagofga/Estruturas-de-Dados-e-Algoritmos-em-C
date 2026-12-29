# Aula 03 - Recursividade

[Percurso AED I](../README.md) · [Aula](../aulas/semana-03.md) · [Notas de aula](../notas-de-aula/semana-03.md) · [Estudo guiado](../estudos-guiados/semana-03.md) · [Laboratório](../laboratorios/semana-03.md) · [Atividades](../atividades/semana-03.md)

Referência: [Algoritmos](../../Algoritmos.md).


## Objetivos

- Identificar base e medida de redução.
- Rastrear registros de ativação.
- Distinguir profundidade e número de chamadas.
- Demonstrar corretude por indução.
- Resolver recorrências simples.
- Comparar versões iterativas e recursivas.

## Encontro 1 - Fundamentos da recursividade

| Tempo | Atividade |
| --- | --- |
| 10 min | Diagnóstico de conhecimentos prévios |
| 30 min | Caso base, redução e registros de ativação |
| 30 min | Rastreamento de fatorial e Fibonacci |
| 20 min | Exercícios de previsão de estados |
| 10 min | Síntese e avaliação formativa |

## Encontro 2 - Recorrências e busca binária

| Tempo | Atividade |
| --- | --- |
| 10 min | Retomada |
| 30 min | Indução, recorrências e intervalos semiabertos |
| 25 min | Demonstração em C |
| 25 min | Simulação e análise de casos-limite |
| 10 min | Avaliação formativa |

## Simulação interativa

<div class="aed-simulator" data-simulator="recursion"></div>

A representação é conceitual; não reproduz endereços reais nem a organização física da pilha. Use os controles para prever e conferir cada estado.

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
