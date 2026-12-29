# Estudo guiado 11 - Métodos de busca

[Percurso AED I](../README.md) · [Aula](../aulas/semana-11.md) · [Notas de aula](../notas-de-aula/semana-11.md) · [Estudo guiado](../estudos-guiados/semana-11.md) · [Laboratório](../laboratorios/semana-11.md) · [Atividades](../atividades/semana-11.md)

Referência: [MetodosBusca](../../MetodosBusca.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Preparação

Comparar busca linear e binária por contagem de comparações. Leia as notas e a referência.

## Questões orientadoras

1. Qual a pré-condição da busca binária?
2. Por que usar intervalo semiaberto?
3. Quando ordenar para buscar compensa?

## Verificação

Responda antes de consultar a síntese: Vetor crescente; evita subtração de índice zero; quando o custo de ordenar é amortizado por consultas suficientes.

## Aplicação

Buscar 15: comparar 9, 13, 15. Uma comparação de chave significa uma visita ao elemento, não cada operador relacional. Justifique: Linear: pior Θ(n); binária: pior Θ(log n), espaço Θ(1). Ordenar previamente tem custo próprio.

## Questões complementares

1. Rastreie busca linear e binária da chave 14 no vetor ímpar de 1 a 15.
2. Demonstre o invariante do intervalo semiaberto.
3. Implemente busca da primeira ocorrência com lower bound.
4. Implemente limite superior e contagem de duplicatas.
5. Compare custos para uma consulta e mil consultas em dados não ordenados.
6. Teste vetor vazio, unitário, duplicatas e chaves fora dos extremos.
7. Explique por que busca binária em lista encadeada não garante tempo logarítmico.
