# Estudo guiado 15 - Integração e revisão

[Percurso AED I](../README.md) · [Aula](../aulas/semana-15.md) · [Notas de aula](../notas-de-aula/semana-15.md) · [Estudo guiado](../estudos-guiados/semana-15.md) · [Laboratório](../laboratorios/semana-15.md) · [Atividades](../atividades/semana-15.md)

Referência: [Algoritmos](../../Algoritmos.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Preparação

Selecionar estruturas e algoritmos para cadastro e consulta com contratos verificáveis. Leia as notas e a referência.

## Questões orientadoras

1. Qual a invariante do cadastro?
2. Por que busca binária não torna inserção O(log n)?
3. Quando escolher lista encadeada?

## Verificação

Responda antes de consultar a síntese: IDs únicos e crescentes; deslocamento pode ser linear; quando inserções locais dominam e consultas lineares são aceitáveis.

## Aplicação

Inserir 5,1,3 resulta em [1,3,5]; inserir 3 novamente falha sem alterar o estado. Justifique: Consulta O(log n); inserção O(n) devido a deslocamentos; espaço Θ(capacidade).

## Revisão integrada

1. Especifique um TAD cadastro com identificadores únicos.
2. Compare vetor ordenado e lista simples para consultas e atualizações.
3. Demonstre preservação dos invariantes após uma remoção.
4. Escolha um algoritmo estável para ordenar registros por chave secundária e justifique.
5. Analise a profundidade da pilha em Merge Sort e Quick Sort.
6. Projete testes de falha de alocação e verifique preservação do estado.
7. Compare contagens experimentais com os limites assintóticos.
8. Explique como uma fila pode organizar solicitações de atualização do cadastro.

Registre a justificativa de cada decisão e confronte os resultados com as notas das semanas anteriores.
