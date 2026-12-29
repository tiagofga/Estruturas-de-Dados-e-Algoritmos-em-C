# Aula 06 - Listas sequenciais

[Percurso AED I](../README.md) · [Aula](../aulas/semana-06.md) · [Notas de aula](../notas-de-aula/semana-06.md) · [Estudo guiado](../estudos-guiados/semana-06.md) · [Laboratório](../laboratorios/semana-06.md) · [Atividades](../atividades/semana-06.md)

Referência: [Lista](../../Lista.md) · [Lista temática](../../exercicios/01-listas.md).

## Objetivos

Manter tamanho e capacidade; distinguir deslocamento de realocação.

## Sequência sugerida

1. Diagnóstico: Por que tamanho não é capacidade?
2. Exposição: Uma lista sequencial ocupa memória contígua. O módulo Lista dobra a capacidade quando necessário; inserir no fim tem custo amortizado constante, mas uma expansão isolada pode copiar todos os elementos. Inserir ou remover no meio exige deslocamentos. O exemplo usa capacidade fixa para isolar esse custo.
3. Demonstração: [10,20,30,40] → remover índice 1 → [10,30,40]; dois deslocamentos.
4. Prática: Implementar inserção posicional com capacidade fixa e testar lista cheia.
5. Síntese: Remoção na posição p: Θ(n−p), espaço auxiliar Θ(1). Acesso por índice Θ(1).

## Encontros teóricos

| Tempo | Encontro 1: Representação contígua e operações | Encontro 2: Redimensionamento e análise amortizada |
| --- | --- | --- |
| 10 min | Diagnóstico | Retomada |
| 30 min | Representação | Contratos e invariantes |
| 25 min | Rastreamento | Demonstração em C |
| 25 min | Exercícios | Análise de custo |
| 10 min | Síntese | Avaliação formativa |

## Diagrama

```mermaid
flowchart LR
 A[10] --> B[20]
 B --> C[30]
 C --> D[40]
 C -. deslocar .-> B
 D -. deslocar .-> C
```

## Ilustração

![Deslocamento após remoção](../../assets/images/listas/sequencial.svg)

## Simulação interativa

<div class="aed-simulator" data-simulator="vector"></div>

Explore os controles e registre a previsão do próximo estado antes de executar a operação. O modelo é didático e não representa endereços físicos nem tempos reais de execução.
