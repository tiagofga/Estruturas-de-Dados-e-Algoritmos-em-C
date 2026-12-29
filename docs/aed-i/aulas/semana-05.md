# Aula 05 — Análise de algoritmos e complexidade

[Percurso AED I](../README.md) · [Aula](../aulas/semana-05.md) · [Notas de aula](../notas-de-aula/semana-05.md) · [Estudo guiado](../estudos-guiados/semana-05.md) · [Laboratório](../laboratorios/semana-05.md) · [Atividades](../atividades/semana-05.md)

Referência: [CustoComputacional](../../CustoComputacional.md).

## Objetivos

Contar operações, distinguir O, Ω e Θ e comparar crescimento.

## Sequência sugerida

1. Diagnóstico: Por que dois laços nem sempre implicam Θ(n²)?
2. Exposição: O fornece limite superior assintótico, Ω inferior e Θ limite justo. Melhor, médio e pior caso são propriedades distintas da notação. Contagem de operações é independente de tempo de relógio; benchmarks complementam a análise.
3. Demonstração: n=4: 3+2+1+0=6; n=8: 28. A soma é n(n−1)/2.
4. Prática: Instrumentar laço linear e busca binária.
5. Síntese: Tempo Θ(n²), espaço auxiliar Θ(1).

## Organização dos encontros teóricos

| Tempo | Encontro 1: Modelo RAM, contagem de operações e casos | Encontro 2: Limites assintóticos e análise de algoritmos |
| --- | --- | --- |
| 10 min | Diagnóstico | Retomada |
| 30 min | Exposição conceitual | Formalização |
| 25 min | Exemplo resolvido | Demonstração em C |
| 25 min | Exercícios em pares | Análise de casos-limite |
| 10 min | Síntese | Avaliação formativa |

## Fluxo de aprendizagem

```mermaid
flowchart TD
 A["Inicializar contador e i"] --> B{"i menor que n?"}
 B -->|Não| F["Retornar contador"]
 B -->|Sim| C["j recebe i + 1"]
 C --> D{"j menor que n?"}
 D -->|Sim| E["Contar par e incrementar j"]
 E --> D
 D -->|Não| G["Incrementar i"]
 G --> B
```

## Ilustração

![Contagem de pares](../../assets/images/fundamentos/complexidade.svg)

## Simulação interativa

<div class="aed-simulator" data-simulator="growth"></div>

Explore os controles e registre a previsão do próximo estado antes de executar a operação. O modelo é didático e não representa endereços físicos nem tempos reais de execução.
