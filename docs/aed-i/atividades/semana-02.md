# Atividades 02 - Ponteiros e alocação dinâmica

[Percurso AED I](../README.md) · [Aula](../aulas/semana-02.md) · [Notas de aula](../notas-de-aula/semana-02.md) · [Estudo guiado](../estudos-guiados/semana-02.md) · [Laboratório](../laboratorios/semana-02.md) · [Atividades](../atividades/semana-02.md)

Referência: [SegurancaMemoria](../../SegurancaMemoria.md).

## Questões conceituais

1. Por que testar overflow antes de multiplicar?
2. O que acontece com o ponteiro original se realloc falhar?
3. Zerar um ponteiro invalida seus aliases?

## Exercícios de implementação

1. Implementar redimensionamento com ponteiro temporário.
2. Testar preservação de valores após crescimento.
3. Executar sanitizers e explicar como evitar uso após free.

## Questão de análise

Explique o custo do exemplo e indique as hipóteses necessárias. Compare com uma alternativa.

## Critérios de autoavaliação

Verifique correção, casos-limite, testes, clareza e justificativa de complexidade. Consulte os [critérios gerais](../../RoteiroAulas.md#criterios-de-avaliacao).

## Exercícios adicionais de rastreamento e análise

1. Rastreie x=10, p=&x, q=p, *q=25.
2. Determine os índices válidos de um vetor de cinco elementos e explique o ponteiro final.
3. Escreva uma função de troca por endereço e teste aliases.
4. Implemente uma função que receba vetor e comprimento e inicialize todos os elementos.
5. Implemente crescimento com int ** e teste preservação.
6. Demonstre a soma de custos do crescimento unitário.
7. Proponha um contrato de propriedade para um vetor compartilhado.
8. Explique como injetar falha de alocação sem esgotar a memória real.
