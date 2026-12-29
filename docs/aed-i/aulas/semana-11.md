# Aula 11 — Métodos de busca

[Percurso AED I](../README.md) · [Aula](../aulas/semana-11.md) · [Notas de aula](../notas-de-aula/semana-11.md) · [Estudo guiado](../estudos-guiados/semana-11.md) · [Laboratório](../laboratorios/semana-11.md) · [Atividades](../atividades/semana-11.md)

Referência: [MetodosBusca](../../MetodosBusca.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Objetivos

Comparar busca linear e binária por contagem de comparações.

## Sequência sugerida

1. Diagnóstico: Qual a pré-condição da busca binária?
2. Exposição: A busca linear não exige ordenação. A binária mantém um intervalo semiaberto de candidatos em vetor crescente. Salto, interpolação e exponencial são alternativas documentadas no módulo; interpolação depende da distribuição das chaves.
3. Demonstração: Buscar 15: comparar 9, 13, 15. Uma comparação de chave significa uma visita ao elemento, não cada operador relacional.
4. Prática: Testar chaves ausentes, duplicadas e extremos.
5. Síntese: Linear: pior Θ(n); binária: pior Θ(log n), espaço Θ(1). Ordenar previamente tem custo próprio.

## Diagrama

```mermaid
flowchart TD
 A["Intervalo ordenado"] --> B{"Vazio?"}
 B -->|Sim| C["Ausente"]
 B -->|Não| D["Comparar meio"]
 D --> E{"Igual?"}
 E -->|Sim| F["Encontrado"]
 E -->|Não| G["Reduzir intervalo conforme comparação"]
 G --> B
```

## Ilustração

![Métodos de busca: sequência de estados](../../assets/images/busca/binaria.svg)
