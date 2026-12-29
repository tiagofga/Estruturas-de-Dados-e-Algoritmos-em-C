# Aula 15 - Integração e revisão

[Percurso AED I](../README.md) · [Aula](../aulas/semana-15.md) · [Notas de aula](../notas-de-aula/semana-15.md) · [Estudo guiado](../estudos-guiados/semana-15.md) · [Laboratório](../laboratorios/semana-15.md) · [Atividades](../atividades/semana-15.md)

Referência: [Algoritmos](../../Algoritmos.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Objetivos

Selecionar estruturas e algoritmos para cadastro e consulta com contratos verificáveis.

## Sequência sugerida

1. Diagnóstico: Qual a invariante do cadastro?
2. Exposição: Um cadastro com IDs únicos pode usar vetor ordenado para consulta binária e inserção com deslocamento. Uma lista encadeada favorece inserção no início, mas consulta linear. O projeto deve justificar escolha segundo frequência de operações, memória e invariantes.
3. Demonstração: Inserir 5,1,3 resulta em [1,3,5]; inserir 3 novamente falha sem alterar o estado.
4. Prática: Adicionar remoção e testes de capacidade máxima.
5. Síntese: Consulta O(log n); inserção O(n) devido a deslocamentos; espaço Θ(capacidade).

## Diagrama

```mermaid
flowchart TD
 A[Cadastro] --> B[Validar contrato]
 B --> C[Inserir ou consultar]
 C --> D[Testes]
 D --> E[Analisar custo]
```

## Ilustração

![Integração e revisão: sequência de estados](../../assets/images/fundamentos/integracao.svg)

## Encontros teóricos de integração

| Tempo | Encontro 1: projeto e decisões de engenharia | Encontro 2: revisão integrada |
| --- | --- | --- |
| 10 min | Diagnóstico | Recuperação de conceitos |
| 30 min | Contratos e representações | Invariantes e complexidade |
| 25 min | Projeto de cadastro | Resolução comentada |
| 25 min | Comparação experimental | Simulado e discussão |
| 10 min | Revisão de requisitos | Síntese do semestre |

## Critérios de escolha

Compare o custo de consultas, atualizações, memória e requisitos de estabilidade antes de escolher uma estrutura. Justifique as decisões com contratos e evidências experimentais.

## Simulação interativa

<div class="aed-simulator" data-simulator="integration"></div>

Explore os controles e registre a previsão do próximo estado antes de executar a operação. O modelo é didático e não representa endereços físicos nem tempos reais de execução.
