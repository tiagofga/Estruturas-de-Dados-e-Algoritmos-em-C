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

## Fluxo de aprendizagem

```mermaid
flowchart TD
 A[Problema] --> B[Contrato]
 B --> C[Implementação]
 C --> D[Testes]
 D --> E[Análise]
```

## Ilustração

![Contagem de pares](../../assets/images/fundamentos/complexidade.svg)
