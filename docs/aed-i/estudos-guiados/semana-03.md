# Estudo guiado 03 - Recursividade

[Percurso AED I](../README.md) · [Aula](../aulas/semana-03.md) · [Notas de aula](../notas-de-aula/semana-03.md) · [Estudo guiado](../estudos-guiados/semana-03.md) · [Laboratório](../laboratorios/semana-03.md) · [Atividades](../atividades/semana-03.md)

Referência: [Algoritmos](../../Algoritmos.md).

## Preparação

Leia a referência e as notas de aula. Definir caso base, redução do problema e custo da pilha.

## Questões orientadoras

1. Qual o caso base?
2. Por que m+1 é necessário no ramo direito?
3. Qual a recorrência do pior caso?

## Verificação

Registre suas respostas antes de consultar esta síntese: Intervalo vazio. Exclui o elemento já comparado e garante progresso. T(n)=T(n/2)+Θ(1).

## Aplicação

Reproduza manualmente: Buscar 2 em [1,3,5,7]: intervalos [0,4), [0,2), [0,1), [1,1). Justifique Pior caso Θ(log n) para n≥2, espaço auxiliar O(log n) sem otimização de cauda.

## Investigação complementar

1. Defina uma medida de terminação para MDC.
2. Rastreie fat(4) na descida e no retorno.
3. Conte as chamadas de Fibonacci(5).
4. Demonstre por indução a busca binária.
5. Compare profundidade e total de chamadas.
6. Explique por que recursão de cauda não garante espaço constante.

Registre previsões antes de executar os exemplos. Confronte suas respostas com as notas de aula e apresente uma justificativa para cada divergência.
