# AED I — Fundamentos e estruturas lineares

[Visão geral do percurso](../RoteiroAulas.md)

## Plano de 15 semanas

As práticas abaixo são propostas de laboratório. As referências apontam para conteúdo existente; lacunas são identificadas explicitamente.

| Semana | Tema | Objetivo | Referência | Prática proposta |
|---:|---|---|---|---|
| 1 | Revisão de C e ferramentas | Compilar e testar programas | [Makefiles](../Makefiles.md) | Compilar um módulo e executar testes |
| 2 | Ponteiros e memória | Gerenciar alocação e tempo de vida | [SegurancaMemoria](../SegurancaMemoria.md) | Alocar vetor e testar falhas |
| 3 | Recursividade | Definir caso base e analisar chamadas | [Algoritmos](../Algoritmos.md) | Implementar fatorial e busca recursiva |
| 4 | TAD e encapsulamento | Separar interface e implementação | [TAD](../TAD.md) | Criar TAD com header e testes |
| 5 | Complexidade | Estimar tempo e espaço | [CustoComputacional](../CustoComputacional.md) | Contar operações em laços |
| 6 | Listas sequenciais | Comparar capacidade fixa e dinâmica | [Lista](../Lista.md) | Testar inserção e remoção |
| 7 | Listas simplesmente encadeadas | Manipular nós e invariantes | [ListasEncadeadas](../ListasEncadeadas.md) | Remover nós em posições distintas |
| 8 | Listas duplas e circulares | Comparar ligações e percursos | [ListasEncadeadas](../ListasEncadeadas.md) | Testar lista dupla; circular a desenvolver |
| 9 | Pilhas | Aplicar LIFO | [Pilha](../Pilha.md) | Validar parênteses |
| 10 | Filas | Aplicar FIFO e indexação circular | [Fila](../Fila.md) | Simular atendimento |
| 11 | Busca | Comparar busca linear e binária | [MetodosBusca](../MetodosBusca.md) | Medir comparações |
| 12 | Ordenação quadrática | Comparar estabilidade e custo | [MetodosOrdenacao](../MetodosOrdenacao.md) | Instrumentar Bubble, Selection e Insertion |
| 13 | Merge Sort | Aplicar divisão e conquista | [MetodosOrdenacao](../MetodosOrdenacao.md) | Testar estabilidade e falha de alocação |
| 14 | Quick Sort | Analisar partição e casos extremos | [MetodosOrdenacao](../MetodosOrdenacao.md) | Testar duplicatas e vetores ordenados |
| 15 | Integração | Selecionar estruturas e justificar custos | [Algoritmos](../Algoritmos.md) | Projeto de cadastro e consulta |

## Distribuição dos encontros teóricos

60 horas-aula teóricas e 30 de laboratório supervisionado. Cada encontro corresponde a dois horários.

| Semana | Encontro 1 | Encontro 2 |
|---:|---|---|
| 1 | Ambiente C e tradução | Interfaces, vetores, contratos e testes |
| 2 | Ponteiros e endereços | Alocação dinâmica e segurança |
| 3 | Caso base e pilha | Recorrências e busca recursiva |
| 4 | Abstração e contratos | Encapsulamento e implementação |
| 5 | Modelo de custo | Notações assintóticas e provas |
| 6 | Representação sequencial | Redimensionamento e custo amortizado |
| 7 | Nós e percursos | Inserção, remoção e invariantes |
| 8 | Listas duplas | Listas circulares e comparação |
| 9 | LIFO e operações | Aplicações e delimitadores |
| 10 | FIFO e operações | Filas circulares e aplicações |
| 11 | Busca linear | Busca binária e corretude |
| 12 | Bubble e Selection | Insertion e comparação |
| 13 | Divisão e conquista | Merge Sort e recorrência |
| 14 | Particionamento | Quick Sort e casos extremos |
| 15 | Integração de estruturas | Revisão e resolução de problemas |

## Materiais — Unidade 1

| Semana | Aula | Notas de aula | Estudo guiado | Laboratório | Atividades |
|---|---|---|---|---|---|
| 01 — C e ambiente de desenvolvimento | [Aula](aulas/semana-01.md) | [Notas de aula](notas-de-aula/semana-01.md) | [Estudo guiado](estudos-guiados/semana-01.md) | [Laboratório](laboratorios/semana-01.md) | [Atividades](atividades/semana-01.md) |
| 02 — Ponteiros e alocação dinâmica | [Aula](aulas/semana-02.md) | [Notas de aula](notas-de-aula/semana-02.md) | [Estudo guiado](estudos-guiados/semana-02.md) | [Laboratório](laboratorios/semana-02.md) | [Atividades](atividades/semana-02.md) |
| 03 — Recursividade | [Aula](aulas/semana-03.md) | [Notas de aula](notas-de-aula/semana-03.md) | [Estudo guiado](estudos-guiados/semana-03.md) | [Laboratório](laboratorios/semana-03.md) | [Atividades](atividades/semana-03.md) |
| 04 — TAD e encapsulamento | [Aula](aulas/semana-04.md) | [Notas de aula](notas-de-aula/semana-04.md) | [Estudo guiado](estudos-guiados/semana-04.md) | [Laboratório](laboratorios/semana-04.md) | [Atividades](atividades/semana-04.md) |
| 05 — Análise de algoritmos e complexidade | [Aula](aulas/semana-05.md) | [Notas de aula](notas-de-aula/semana-05.md) | [Estudo guiado](estudos-guiados/semana-05.md) | [Laboratório](laboratorios/semana-05.md) | [Atividades](atividades/semana-05.md) |

## Materiais — Unidade 2

| Semana | Aula | Notas de aula | Estudo guiado | Laboratório | Atividades |
|---|---|---|---|---|---|
| 06 — Listas sequenciais | [Aula](aulas/semana-06.md) | [Notas de aula](notas-de-aula/semana-06.md) | [Estudo guiado](estudos-guiados/semana-06.md) | [Laboratório](laboratorios/semana-06.md) | [Atividades](atividades/semana-06.md) |
| 07 — Listas simplesmente encadeadas | [Aula](aulas/semana-07.md) | [Notas de aula](notas-de-aula/semana-07.md) | [Estudo guiado](estudos-guiados/semana-07.md) | [Laboratório](laboratorios/semana-07.md) | [Atividades](atividades/semana-07.md) |
| 08 — Listas duplas e circulares | [Aula](aulas/semana-08.md) | [Notas de aula](notas-de-aula/semana-08.md) | [Estudo guiado](estudos-guiados/semana-08.md) | [Laboratório](laboratorios/semana-08.md) | [Atividades](atividades/semana-08.md) |
| 09 — Pilhas | [Aula](aulas/semana-09.md) | [Notas de aula](notas-de-aula/semana-09.md) | [Estudo guiado](estudos-guiados/semana-09.md) | [Laboratório](laboratorios/semana-09.md) | [Atividades](atividades/semana-09.md) |
| 10 — Filas | [Aula](aulas/semana-10.md) | [Notas de aula](notas-de-aula/semana-10.md) | [Estudo guiado](estudos-guiados/semana-10.md) | [Laboratório](laboratorios/semana-10.md) | [Atividades](atividades/semana-10.md) |

## Materiais — Unidade 3 e integração

| Semana | Aula | Notas de aula | Estudo guiado | Laboratório | Atividades |
|---|---|---|---|---|---|
| 11 — Métodos de busca | [Aula](aulas/semana-11.md) | [Notas de aula](notas-de-aula/semana-11.md) | [Estudo guiado](estudos-guiados/semana-11.md) | [Laboratório](laboratorios/semana-11.md) | [Atividades](atividades/semana-11.md) |
| 12 — Ordenação quadrática | [Aula](aulas/semana-12.md) | [Notas de aula](notas-de-aula/semana-12.md) | [Estudo guiado](estudos-guiados/semana-12.md) | [Laboratório](laboratorios/semana-12.md) | [Atividades](atividades/semana-12.md) |
| 13 — Merge Sort | [Aula](aulas/semana-13.md) | [Notas de aula](notas-de-aula/semana-13.md) | [Estudo guiado](estudos-guiados/semana-13.md) | [Laboratório](laboratorios/semana-13.md) | [Atividades](atividades/semana-13.md) |
| 14 — Quick Sort | [Aula](aulas/semana-14.md) | [Notas de aula](notas-de-aula/semana-14.md) | [Estudo guiado](estudos-guiados/semana-14.md) | [Laboratório](laboratorios/semana-14.md) | [Atividades](atividades/semana-14.md) |
| 15 — Integração e revisão | [Aula](aulas/semana-15.md) | [Notas de aula](notas-de-aula/semana-15.md) | [Estudo guiado](estudos-guiados/semana-15.md) | [Laboratório](laboratorios/semana-15.md) | [Atividades](atividades/semana-15.md) |

[Projeto integrador](projeto-integrador.md) · [Simulado público](simulados/revisao.md)

## Exercícios disponíveis

- [Listas](../exercicios/01-listas.md)
- [Pilhas e filas](../exercicios/02-pilhas-filas.md)
- [Busca, ordenação e complexidade](../exercicios/06-busca-ordenacao-complexidade.md)

## Avaliação

Consultar os [critérios sugeridos](../RoteiroAulas.md#criterios-de-avaliacao). Materiais introdutórios das 15 semanas disponíveis.
