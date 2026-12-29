# AED II - Estruturas avançadas e algoritmos

[Visão geral do percurso](../RoteiroAulas.md)

## Plano de 15 semanas

As práticas abaixo são atividades computacionais complementares, sem carga horária laboratorial formal. As referências apontam para conteúdo existente; lacunas são identificadas explicitamente.

| Semana | Tema | Objetivo | Referência | Prática proposta |
|---:|---|---|---|---|
| 1 | Revisão de complexidade e recursão | Justificar custos e invariantes | [CustoComputacional](../CustoComputacional.md) | Revisar testes de AED I |
| 2 | Árvores e percursos | Executar percursos em árvores | [Arvore](../Arvore.md) | Comparar pré, em e pós-ordem |
| 3 | BST | Manter propriedade de busca | [Arvore](../Arvore.md) | Testar remoção e degeneração |
| 4 | AVL | Manter balanceamento | [AVL](../AVL.md) | Testar rotações |
| 5 | Rubro-negras | Explicar invariantes de cores | [Arvore](../Arvore.md) | Traçar inserções; implementação a desenvolver |
| 6 | Árvores B e B+ | Explicar organização em blocos | [Notas de aula](notas-de-aula/semana-06.md) | Simular divisões; módulo completo a desenvolver |
| 7 | Heap e fila de prioridade | Manter propriedade de heap | [Heap](../Heap.md) | Testar prioridades e Heap Sort |
| 8 | Hash | Analisar colisões e fator de carga | [TabelaHash](../TabelaHash.md) | Medir colisões e rehash |
| 9 | Representações de grafos | Comparar matriz e lista | [GrafoListaAdjacencia](../GrafoListaAdjacencia.md) | Comparar memória em grafos esparsos e densos |
| 10 | BFS e DFS | Analisar percursos | [Grafo](../Grafo.md) | Testar conectividade |
| 11 | Ordenação topológica | Identificar dependências e ciclos | [Grafo](../Grafo.md) | Modelar pré-requisitos |
| 12 | Dijkstra e Bellman-Ford | Selecionar algoritmo conforme pesos | [AlgoritmosGrafos](../AlgoritmosGrafos.md) | Comparar caminhos e detectar ciclo negativo |
| 13 | Floyd-Warshall | Calcular caminhos entre todos os pares | [AlgoritmosGrafos](../AlgoritmosGrafos.md) | Validar matriz de distâncias |
| 14 | Union-Find, Kruskal e Prim | Construir árvore geradora mínima | [AlgoritmosGrafos](../AlgoritmosGrafos.md) | Comparar custos das árvores |
| 15 | Integração | Justificar representação e algoritmos | [AlgoritmosGrafos](../AlgoritmosGrafos.md) | Projeto de rotas |

## Distribuição dos encontros teóricos

60 horas-aula teóricas, sem laboratório formal. Cada encontro corresponde a dois horários.

| Semana | Encontro 1 | Encontro 2 |
|---:|---|---|
| 1 | Revisão de custos | Recorrências e invariantes |
| 2 | Árvores binárias | Percursos e análise |
| 3 | Propriedade BST e busca | Inserção, remoção e degeneração |
| 4 | Alturas e balanceamento | Rotações, inserção e remoção |
| 5 | Invariantes rubro-negras | Recoloração, rotações e análise |
| 6 | Árvores B e blocos | Árvores B+ e divisões |
| 7 | Heap e invariantes | Fila de prioridade e Heap Sort |
| 8 | Hash e colisões | Fator de carga e rehash |
| 9 | Matriz de adjacência | Listas e comparação de custos |
| 10 | BFS | DFS e aplicações |
| 11 | DAG e dependências | Kahn e detecção de ciclos |
| 12 | Dijkstra | Bellman-Ford e ciclos negativos |
| 13 | Programação dinâmica | Floyd-Warshall e análise |
| 14 | Union-Find e Kruskal | Prim e corretude |
| 15 | Integração de rotas | Revisão e comparação |

## Materiais - Unidade 1

| Semana | Aula | Notas de aula | Estudo guiado | Prática computacional | Atividades |
|---|---|---|---|---|---|
| 01 - Revisão de complexidade e recursão | [Aula](aulas/semana-01.md) | [Notas de aula](notas-de-aula/semana-01.md) | [Estudo guiado](estudos-guiados/semana-01.md) | [Prática computacional](laboratorios/semana-01.md) | [Atividades](atividades/semana-01.md) |
| 02 - Árvores binárias e percursos | [Aula](aulas/semana-02.md) | [Notas de aula](notas-de-aula/semana-02.md) | [Estudo guiado](estudos-guiados/semana-02.md) | [Prática computacional](laboratorios/semana-02.md) | [Atividades](atividades/semana-02.md) |
| 03 - Árvore binária de busca (BST) | [Aula](aulas/semana-03.md) | [Notas de aula](notas-de-aula/semana-03.md) | [Estudo guiado](estudos-guiados/semana-03.md) | [Prática computacional](laboratorios/semana-03.md) | [Atividades](atividades/semana-03.md) |
| 04 - Árvores AVL | [Aula](aulas/semana-04.md) | [Notas de aula](notas-de-aula/semana-04.md) | [Estudo guiado](estudos-guiados/semana-04.md) | [Prática computacional](laboratorios/semana-04.md) | [Atividades](atividades/semana-04.md) |
| 05 - Árvores rubro-negras | [Aula](aulas/semana-05.md) | [Notas de aula](notas-de-aula/semana-05.md) | [Estudo guiado](estudos-guiados/semana-05.md) | [Prática computacional](laboratorios/semana-05.md) | [Atividades](atividades/semana-05.md) |
| 06 - Árvores B e B+ | [Aula](aulas/semana-06.md) | [Notas de aula](notas-de-aula/semana-06.md) | [Estudo guiado](estudos-guiados/semana-06.md) | [Prática computacional](laboratorios/semana-06.md) | [Atividades](atividades/semana-06.md) |

## Materiais - Unidade 2

| Semana | Aula | Notas de aula | Estudo guiado | Prática computacional | Atividades |
|---|---|---|---|---|---|
| 07 - Heap e fila de prioridade | [Aula](aulas/semana-07.md) | [Notas de aula](notas-de-aula/semana-07.md) | [Estudo guiado](estudos-guiados/semana-07.md) | [Prática computacional](laboratorios/semana-07.md) | [Atividades](atividades/semana-07.md) |
| 08 - Tabelas hash | [Aula](aulas/semana-08.md) | [Notas de aula](notas-de-aula/semana-08.md) | [Estudo guiado](estudos-guiados/semana-08.md) | [Prática computacional](laboratorios/semana-08.md) | [Atividades](atividades/semana-08.md) |
| 09 - Representações de grafos | [Aula](aulas/semana-09.md) | [Notas de aula](notas-de-aula/semana-09.md) | [Estudo guiado](estudos-guiados/semana-09.md) | [Prática computacional](laboratorios/semana-09.md) | [Atividades](atividades/semana-09.md) |
| 10 - BFS e DFS | [Aula](aulas/semana-10.md) | [Notas de aula](notas-de-aula/semana-10.md) | [Estudo guiado](estudos-guiados/semana-10.md) | [Prática computacional](laboratorios/semana-10.md) | [Atividades](atividades/semana-10.md) |

## Materiais - Unidade 3

| Semana | Aula | Notas de aula | Estudo guiado | Prática computacional | Atividades |
|---|---|---|---|---|---|
| 11 - Ordenação topológica | [Aula](aulas/semana-11.md) | [Notas de aula](notas-de-aula/semana-11.md) | [Estudo guiado](estudos-guiados/semana-11.md) | [Prática computacional](laboratorios/semana-11.md) | [Atividades](atividades/semana-11.md) |
| 12 - Dijkstra e Bellman-Ford | [Aula](aulas/semana-12.md) | [Notas de aula](notas-de-aula/semana-12.md) | [Estudo guiado](estudos-guiados/semana-12.md) | [Prática computacional](laboratorios/semana-12.md) | [Atividades](atividades/semana-12.md) |
| 13 - Floyd-Warshall | [Aula](aulas/semana-13.md) | [Notas de aula](notas-de-aula/semana-13.md) | [Estudo guiado](estudos-guiados/semana-13.md) | [Prática computacional](laboratorios/semana-13.md) | [Atividades](atividades/semana-13.md) |
| 14 - Union-Find, Kruskal e Prim | [Aula](aulas/semana-14.md) | [Notas de aula](notas-de-aula/semana-14.md) | [Estudo guiado](estudos-guiados/semana-14.md) | [Prática computacional](laboratorios/semana-14.md) | [Atividades](atividades/semana-14.md) |
| 15 - Integração e revisão | [Aula](aulas/semana-15.md) | [Notas de aula](notas-de-aula/semana-15.md) | [Estudo guiado](estudos-guiados/semana-15.md) | [Prática computacional](laboratorios/semana-15.md) | [Atividades](atividades/semana-15.md) |

[Projeto integrador](projeto-integrador.md) · [Simulado público](simulados/revisao.md)

## Exercícios disponíveis

- [Hash e heap](../exercicios/03-hash-heap.md)
- [Árvores](../exercicios/04-arvores.md)
- [Grafos](../exercicios/05-grafos.md)

## Avaliação

Consultar os [critérios sugeridos](../RoteiroAulas.md#criterios-de-avaliacao). Materiais introdutórios das 15 semanas disponíveis.
