<div class="aed-hero" markdown="1">

<div class="aed-hero-main" markdown="1">

<div class="aed-kicker">Material didático</div>

# Estruturas de Dados e Algoritmos em C

Do conceito à implementação: estude estruturas de dados, resolva problemas e analise a complexidade com exemplos executáveis em C.

<div class="aed-actions" markdown="1">

[Começar pelo roteiro](./RoteiroAulas.md) [Resolver exercícios](./exercicios/README.md)

</div>

</div>

<div class="aed-hero-aside" markdown="1">

**15** semanas de estudo

**6** listas de exercícios

**28** diagramas didáticos

</div>

</div>

<div class="aed-resources" markdown="1">

**Português** · [English](./en/README.md) · [GitHub](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C)

</div>

## Destaques do material

<div class="aed-cards" markdown="1">

<div class="aed-card" markdown="1">

### [Fundamentos](./TAD.md)

Entenda tipos abstratos de dados, memória, ponteiros e [complexidade](./Algoritmos.md).

</div>

<div class="aed-card" markdown="1">

### [Estruturas lineares e hash](./ListasEncadeadas.md)

Explore listas, pilhas, filas, heap e [tabelas hash](./TabelaHash.md) com exemplos em C.

</div>

<div class="aed-card" markdown="1">

### [Árvores e grafos](./AVL.md)

Visualize rotações AVL e [representações de grafos](./Grafo.md) com diagramas Mermaid.

</div>

<div class="aed-card" markdown="1">

### [Busca e ordenação](./MetodosOrdenacao.md)

Estude algoritmos de [busca](./MetodosBusca.md), ordenação e compare [benchmarks](./Benchmarks.md).

</div>

</div>

- [Modelo de documentação](./ModeloDocumentacao.md): objetivos, invariantes, complexidade, operações e exercícios.
- [Roadmap](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/blob/master/ROADMAP.md), [histórico de mudanças](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/blob/master/CHANGELOG.md) e [versões](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/releases).

## Como usar este material

Uma sequência recomendada de estudo é:

1. revisar os fundamentos de C, ponteiros, memória e Tipos Abstratos de Dados;
2. estudar a documentação conceitual do tema;
3. analisar a interface pública e a implementação correspondente;
4. compilar e executar os exemplos;
5. executar os testes automatizados;
6. resolver as [listas de exercícios propostas](./exercicios/README.md);
7. comparar custos de tempo e espaço;
8. consultar benchmarks quando disponíveis.

## Percurso sugerido

O conteúdo pode ser acompanhado aproximadamente nesta ordem:

1. fundamentos de C, memória e TAD;
2. listas sequenciais e encadeadas;
3. pilhas e filas;
4. busca e análise de complexidade;
5. métodos de ordenação;
6. heaps e filas de prioridade;
7. tabelas hash;
8. árvores binárias de busca;
9. árvores AVL;
10. grafos e suas representações;
11. algoritmos clássicos de grafos.

Consulte o [Roteiro de aulas](RoteiroAulas.md) para uma distribuição sugerida ao longo de 15 semanas.

## Referência por módulo

| Módulo | Descrição |
|--------|-----------|
| [TAD](./TAD.md) | Tipo Abstrato de Dados — conceito, dados, ações e exemplo |
| [Lista](./Lista.md) | Lista sequencial dinâmica, versão estática, busca e ordenação |
| [Listas encadeadas](./ListasEncadeadas.md) | Lista simplesmente encadeada e lista duplamente encadeada |
| [Fila](./Fila.md) | Fila circular (FIFO) dinâmica e versão estática com capacidade fixa |
| [Pilha](./Pilha.md) | Pilha sequencial (LIFO) dinâmica e versão estática com capacidade fixa |
| [Tabela Hash](./TabelaHash.md) | Tabela hash opaca com encadeamento separado e rehash automático |
| [Heap](./Heap.md) | Heap máximo dinâmico, fila de prioridade e Heap Sort |
| [Árvore](./Arvore.md) | Árvore Binária de Busca (BST) + conceitos AVL/Rubro-Negra |
| [AVL](./AVL.md) | Árvore AVL opaca com inserção, remoção, rotações e balanceamento automático |
| [Grafo](./Grafo.md) | Grafo direcionado/não-direcionado com matriz de adjacência, pesos positivos e algoritmos de grafos |
| [Grafo por lista de adjacência](./GrafoListaAdjacencia.md) | Grafo esparso com pesos positivos, BFS, DFS e Dijkstra |
| [Algoritmos avançados de grafos](./AlgoritmosGrafos.md) | Union-Find opaco, Kruskal, Prim, Bellman-Ford e Floyd-Warshall |
| [Benchmarks](./Benchmarks.md) | Benchmark formal com saída CSV |
| [Organização do repositório](./OrganizacaoRepositorio.md) | Separação entre módulos, helpers compartilhados, documentação, exercícios e benchmarks |
| [Makefiles](./Makefiles.md) | Padrão de build modular e referências externas dos Makefiles-base |
| [Aliases ASCII](./AliasesASCII.md) | Aliases para módulos antigos com acentos ou espaços |
| [Complexidade (Big-O)](./Algoritmos.md#notacao-de-complexidade-big-o) | Fundamentos de análise de complexidade de tempo e espaço |
| [Custo computacional e complexidade](./CustoComputacional.md) | Material dedicado a custo de tempo/espaço, análise assintótica e ordens de crescimento |
| [Métodos de busca para vetores](./MetodosBusca.md) | Complexidade e custo de métodos de busca sequencial e ordenada |
| [Métodos de ordenação para vetores](./MetodosOrdenacao.md) | Complexidade e custo dos algoritmos de ordenação para vetores |
| [Estática vs Dinâmica](./EstaticoVsDinamico.md) | Diferenças entre lista/fila/pilha estática e dinâmica com ponteiros |
| [Segurança de memória](./SegurancaMemoria.md) | Contratos de alocação, destruição, overflow de tamanho e arquivos |
| [Política de nomes](./PadraoNomes.md) | Convenção para novos módulos sem acentos e sem espaços |
| [Roteiro de aulas](./RoteiroAulas.md) | Sequência semanal sugerida para disciplina |
| [Exercícios](./exercicios/README.md) | Seis listas práticas e questões de análise por tema |


## Implementações

As implementações permanecem organizadas no repositório principal:

| Área | Caminho |
|---|---|
| Fundamentos | `Fundamentos/` |
| Estruturas lineares | `Lineares/` |
| Busca | `Busca/` |
| Ordenação | `Ordenacao/` |
| Heaps | `Heaps/` |
| Hash | `Hash/` |
| Árvores | `Arvores/` |
| Grafos | `Grafos/` |
| Complexidade | `Complexidade/` |

A criação deste site não altera a organização nem o comportamento das implementações em C. O site integra a documentação de referência, exercícios e diagramas conceituais.

## Qualidade técnica

A estabilização técnica incluiu Quick Sort com partição em três vias, rehash automático, tratamento de falhas de alocação do Merge Sort, testes de remoção intermediária e revisão dos contratos dos TADs.

O repositório possui infraestrutura para:

- compilação modular com GNU Make;
- testes automatizados;
- sanitizers em módulos selecionados;
- cobertura de testes;
- benchmarks;
- integração contínua com GitHub Actions;
- build estrito do MkDocs, com validação de links e âncoras.

## Próximas etapas

A próxima etapa é organizar os materiais públicos por semana de aula, com estudos guiados, laboratórios e atividades. Visualizações interativas estão previstas no roadmap.

---

Consulte também o [README principal do repositório](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/blob/master/README.md).
