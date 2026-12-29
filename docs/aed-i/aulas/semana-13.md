# Aula 13 - Merge Sort

[Percurso AED I](../README.md) · [Aula](../aulas/semana-13.md) · [Notas de aula](../notas-de-aula/semana-13.md) · [Estudo guiado](../estudos-guiados/semana-13.md) · [Laboratório](../laboratorios/semana-13.md) · [Atividades](../atividades/semana-13.md)

Referência: [MetodosOrdenacao](../../MetodosOrdenacao.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Objetivos

Implementar intercalação estável e preservar vetor em falha de alocação.

## Sequência sugerida

1. Diagnóstico: Por que escolher esquerda em empate?
2. Exposição: Divide em metades e intercala escolhendo a esquerda em empate. A API segura do repositório retorna status e aloca um único buffer antes de escrever. O exemplo independente usa status booleano e injeção de alocador para testar falha determinística.
3. Demonstração: [4,1,3,2] divide em [4,1] e [3,2], ordena [1,4] e [2,3], intercala [1,2,3,4]. Alocador deve retornar memória liberável por free.
4. Prática: Testar estabilidade com registros chave e identidade.
5. Síntese: Θ(n log n) para ordenação concluída, buffer Θ(n), pilha O(log n).

## Diagrama

```mermaid
flowchart TD
 A[4 1 3 2] --> B[4 1]
 A --> C[3 2]
 B --> D[1 4]
 C --> E[2 3]
 D --> F[1 2 3 4]
 E --> F
```

## Ilustração

![Merge Sort: sequência de estados](../../assets/images/ordenacao/merge.svg)

## Organização dos encontros teóricos

| Tempo | Encontro 1: Divisão e conquista, intercalação | Encontro 2: Recorrências, estabilidade e memória |
| --- | --- | --- |
| 10 min | Diagnóstico | Retomada |
| 30 min | Decomposição e operações | Provas e análise |
| 25 min | Rastreamento manual | Demonstração em C |
| 25 min | Exercícios | Simulação e casos-limite |
| 10 min | Síntese | Avaliação formativa |

## Simulação interativa

<div class="aed-simulator" data-simulator="merge"></div>

Observe os intervalos ativos, as comparações e as escritas no vetor. A representação usa pivô central no Quick Sort e buffer auxiliar no Merge Sort.
