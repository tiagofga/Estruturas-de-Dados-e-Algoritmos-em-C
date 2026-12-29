# Estruturas de Dados e Algoritmos em C

**Português** | [English](./README.en.md)

[![CI](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/actions/workflows/ci.yml/badge.svg)](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/actions/workflows/ci.yml)
[![release](https://img.shields.io/github/v/release/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C)](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/releases)
[![license](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](./LICENSE)
![C](https://img.shields.io/badge/C-language-brightgreen)
![gcc](https://img.shields.io/badge/GCC-7%2B-informational)
[![contributions welcome](https://img.shields.io/badge/contributions-welcome-brightgreen.svg)](../../issues)
<br>
[![issues welcome](https://img.shields.io/badge/issues-welcome-brightgreen.svg)](../../issues)

Repositório educacional com implementações de estruturas de dados e algoritmos em C, cobrindo estruturas fundamentais e avançadas com exemplos executáveis, testes automatizados, documentação por módulo, exercícios práticos, cobertura de testes e benchmarks.

> **Dica:** a escolha da estrutura de dados certa é tão importante quanto o algoritmo.
> Cada estrutura tem um conjunto de operações e trade-offs de complexidade distintos.

---

## Material didático e documentação online

- [Site da disciplina](https://tiagofga.github.io/Estruturas-de-Dados-e-Algoritmos-em-C/) — documentação PT/EN, exemplos em C e diagramas Mermaid.
- [Roteiro de AED I e AED II (30 semanas)](./docs/RoteiroAulas.md) e [seis listas de exercícios](https://tiagofga.github.io/Estruturas-de-Dados-e-Algoritmos-em-C/exercicios/).
- [Modelo de documentação](./docs/ModeloDocumentacao.md) para novas páginas.
- [Roadmap](./ROADMAP.md), [changelog](./CHANGELOG.md) e [releases](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/releases).

## Percursos didáticos

- [AED I](./docs/aed-i/README.md): materiais introdutórios das 15 semanas, projeto integrador e simulado público.
- [AED II](./docs/aed-ii/README.md): materiais introdutórios das 15 semanas, projeto integrador e simulado público.

## Segurança e governança

A CI existente executa testes e sanitizers conforme o módulo. O [roadmap v0.10.0](./ROADMAP.md) prevê Dependabot, CodeQL, pip-audit, validação de SVGs, zizmor, revisão de permissões e rulesets, política de reporte e proteção contra exposição de segredos conforme disponibilidade. Esses controles adicionais estão planejados, não certificados como ativos.

## Novidades das versões

- **v0.6.0 — Estabilização técnica:** Quick Sort em três vias com mediana de três e recursão no lado menor; rehash automático; tratamento de falhas de alocação do Merge Sort; testes de remoção intermediária; revisão dos contratos dos TADs.
- **v0.7.0 — Site e documentação:** validação estrita do MkDocs; exercícios no menu; seis módulos ampliados em PT/EN, com 28 diagramas Mermaid e exemplos em C.

---

## Estruturas e algoritmos implementados

| Módulo | Documentação | Descrição | Complexidade principal |
|--------|-------------|-----------|------------------------|
| [TAD](./Fundamentos/TAD) | [docs/TAD.md](./docs/TAD.md) | Tipo Abstrato de Dados — conceito de interface vs. implementação | — |
| [Lista](./Lineares/Lista) | [docs/Lista.md](./docs/Lista.md) | Lista sequencial dinâmica, versão estática, busca linear/binária e ordenação configurável | O(1) fim, O(n) meio |
| [ListaEncadeada](./Lineares/ListaEncadeada) | [docs/ListasEncadeadas.md](./docs/ListasEncadeadas.md) | Lista simplesmente encadeada | O(1) início, O(n) busca/remoção |
| [ListaDuplamenteEncadeada](./Lineares/ListaDuplamenteEncadeada) | [docs/ListasEncadeadas.md](./docs/ListasEncadeadas.md) | Lista duplamente encadeada | O(1) início/fim, O(n) busca/remoção |
| [Fila](./Lineares/Fila) | [docs/Fila.md](./docs/Fila.md) | Fila circular (FIFO) dinâmica e versão estática, ambas com capacidade fixa | O(1) enfileirar/desenfileirar |
| [Pilha](./Lineares/Pilha) | [docs/Pilha.md](./docs/Pilha.md) | Pilha sequencial (LIFO) dinâmica e versão estática, ambas com capacidade fixa | O(1) empilhar/desempilhar |
| [TabelaHash](./Hash/TabelaHash) | [docs/TabelaHash.md](./docs/TabelaHash.md) | Tabela hash opaca com encadeamento separado e rehash automático | O(1) esperado (inserção amortizada), O(n) pior caso |
| [Heap](./Heaps/Heap) | [docs/Heap.md](./docs/Heap.md) | Heap máximo dinâmico, fila de prioridade e Heap Sort | O(1) consultar raiz, O(log n) inserção amortizada, O(log n) remoção |
| [Árvore](./Arvores/Árvore) / [Arvore](./Arvores/Arvore) | [docs/Arvore.md](./docs/Arvore.md) | Árvore Binária de Busca (BST) + conceitos AVL/Rubro-Negra | O(log n) médio, O(n) pior |
| [AVL](./Arvores/AVL) | [docs/AVL.md](./docs/AVL.md) | Árvore AVL com inserção, remoção, rotações e balanceamento automático | O(log n) buscar/inserir/remover |
| [Grafo](./Grafos/Grafo) | [docs/Grafo.md](./docs/Grafo.md) | Grafo com matriz de adjacência, pesos positivos, BFS/DFS/Dijkstra e ordenação topológica | O(1) consulta de aresta |
| [GrafoListaAdjacencia](./Grafos/GrafoListaAdjacencia) | [docs/GrafoListaAdjacencia.md](./docs/GrafoListaAdjacencia.md) | Grafo com lista de adjacência, pesos positivos, BFS/DFS e Dijkstra | O(V + E) BFS/DFS |
| [AlgoritmosGrafos](./Grafos/AlgoritmosGrafos) | [docs/AlgoritmosGrafos.md](./docs/AlgoritmosGrafos.md) | Algoritmos clássicos: Union-Find, Kruskal, Prim, Bellman-Ford e Floyd-Warshall | O(E log E), O(VE), O(V³) |
| [Métodos de Ordenação](./Ordenacao/Métodos%20de%20Ordenação) / [MetodosOrdenacao](./Ordenacao/MetodosOrdenacao) | [docs/MetodosOrdenacao.md](./docs/MetodosOrdenacao.md) | Bubble, Insertion, Selection, Merge, Quick e Heap Sort para vetores | O(n log n) médio para Merge/Quick/Heap; O(n²) pior para Quick e métodos simples |
| [Métodos de Busca](./Busca/Métodos%20de%20Busca) / [MetodosBusca](./Busca/MetodosBusca) | [docs/MetodosBusca.md](./docs/MetodosBusca.md) | Busca Linear, Binária, por Salto, por Interpolação e Exponencial para vetores | O(n) a O(log n) |
| [Custo Computacional e Complexidade](./Complexidade) | [docs/CustoComputacional.md](./docs/CustoComputacional.md) | Introdução ao custo de tempo/espaço, ordens de crescimento e análise assintótica | O(1) a O(2ⁿ) |

---

## Status por módulo

| Módulo | Build | Testes | Sanitizer | Cobertura | Benchmark | Documentação PT/EN |
|--------|-------|--------|-----------|-----------|-----------|--------------------|
| Lista/Fila/Pilha | CI | CI | — | — | — | Sim |
| Heap | CI | CI | CI | CI | — | Sim |
| TabelaHash | CI | CI | CI | CI | CI | Sim |
| ListaEncadeada / ListaDuplamenteEncadeada | CI | CI | CI | CI | — | Sim |
| Árvore / AVL | CI | CI | AVL | AVL | AVL | Sim |
| Grafo / GrafoListaAdjacencia | CI | CI | GrafoListaAdjacencia | GrafoListaAdjacencia | — | Sim |
| AlgoritmosGrafos | CI | CI | CI | CI | CI | Sim |
| Busca / Ordenação | CI | CI | Ordenação | — | Ordenação | Sim |

---

## Qualidade técnica

- `AVL` usa nó opaco no header público.
- `TabelaHash` usa TAD opaco no header público.
- `UnionFind` usa TAD opaco no header público de `AlgoritmosGrafos`.
- Módulos com alocação validam tamanhos, falhas de alocação e estado destruído antes de usar memória.
- `make coverage` gera relatório com `gcov` para módulos novos e avançados.
- `make benchmark` executa benchmark CSV em `benchmarks/`.
- Módulos antigos com acentos/espaços têm aliases ASCII: `Arvore`, `MetodosOrdenacao` e `MetodosBusca`.

---

## Pré-requisitos

- GCC 7 ou superior
- GNU Make
- `gcov`, para cobertura de testes

```bash
gcc --version
make --version
gcov --version
```

---

## Organização do repositório

| Caminho | Conteúdo |
|---------|----------|
| `Makefile` | Alvos globais para build, testes, sanitizers, cobertura, benchmarks e limpeza |
| `Fundamentos/` | TAD e conceitos-base |
| `Lineares/` | Lista, lista encadeada, lista duplamente encadeada, fila e pilha |
| `Arvores/` | BST, alias ASCII e AVL |
| `Grafos/` | Matriz de adjacência, lista de adjacência e algoritmos clássicos de grafos |
| `Heaps/` | Heap máximo e fila de prioridade |
| `Hash/` | Tabela hash |
| `Ordenacao/` | Métodos de ordenação e alias ASCII |
| `Busca/` | Métodos de busca e alias ASCII |
| `Complexidade/` | Explicação introdutória dedicada a custo computacional e Big-O |
| `include/comum/` | Helpers compartilhados de segurança de memória e alocação |
| `*/include/` | Headers públicos de cada módulo |
| `*/src/` | Implementações e exemplos executáveis |
| `*/tests/` | Testes automatizados por módulo |
| `docs/` | Documentação principal em português |
| `docs/en/` | Páginas de referência em inglês |
| `exercicios/` | Listas práticas por tema |
| `benchmarks/` | Benchmark consolidado em CSV |
| `scripts/` | Scripts auxiliares de cobertura e geração do site |
| `mkdocs.yml` | Configuração do site e navegação PT/EN |
| `ROADMAP.md` / `CHANGELOG.md` | Planejamento e histórico de mudanças |

---

## Como usar

### Clonar o repositório

```bash
git clone https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C.git
cd Estruturas-de-Dados-e-Algoritmos-em-C
```

### Compilar e testar todo o projeto

```bash
make
make test
make sanitize
make coverage
make benchmark
make clean
```

### Compilar e executar um módulo

```bash
cd Grafos/AlgoritmosGrafos  # ou Hash/TabelaHash, Lineares/ListaEncadeada, Grafos/GrafoListaAdjacencia, Arvores/AVL etc.
make
make run
make test
make clean
```

---

## Documentação

A pasta [`docs/`](./docs) contém a documentação principal em português. A versão em inglês está disponível em [`docs/en/`](./docs/en), com páginas de referência equivalentes ou resumidas conforme o módulo.

- [TAD — Tipo Abstrato de Dados](./docs/TAD.md)
- [Lista sequencial dinâmica](./docs/Lista.md)
- [Listas encadeadas](./docs/ListasEncadeadas.md)
- [Fila circular](./docs/Fila.md)
- [Pilha sequencial](./docs/Pilha.md)
- [Tabela hash](./docs/TabelaHash.md)
- [Heap máximo e fila de prioridade](./docs/Heap.md)
- [Árvore Binária de Busca](./docs/Arvore.md)
- [AVL](./docs/AVL.md)
- [Grafo com matriz de adjacência](./docs/Grafo.md)
- [Grafo com lista de adjacência](./docs/GrafoListaAdjacencia.md)
- [Algoritmos avançados de grafos](./docs/AlgoritmosGrafos.md)
- [Benchmarks](./docs/Benchmarks.md)
- [Organização do repositório](./docs/OrganizacaoRepositorio.md)
- [Makefiles e padrão de build](./docs/Makefiles.md)
- [Aliases ASCII](./docs/AliasesASCII.md)
- [Complexidade (Big-O)](./docs/Algoritmos.md#notacao-de-complexidade-big-o)
- [Custo computacional e complexidade](./docs/CustoComputacional.md)
- [Métodos de busca para vetores](./docs/MetodosBusca.md)
- [Métodos de ordenação para vetores](./docs/MetodosOrdenacao.md)
- [Lista/Fila/Pilha estática vs dinâmica](./docs/EstaticoVsDinamico.md)
- [Segurança de memória e alocação](./docs/SegurancaMemoria.md)
- [Política de nomes de módulos](./docs/PadraoNomes.md)

### Executar a documentação localmente

Com Python e um ambiente virtual ativo:

```bash
python -m pip install -r requirements.txt
bash scripts/build-site.sh
python -m mkdocs serve
```

O build estrito valida a navegação, os links e as âncoras. Os diagramas Mermaid são carregados sob demanda; sem acesso ao CDN, o código-fonte do diagrama permanece visível.

## Exercícios e roteiro de aulas

- [Exercícios por módulo](./exercicios/README.md)
- [Roteiro semanal sugerido](./docs/RoteiroAulas.md)

## Testes automatizados

Os testes do projeto estão organizados nas pastas `tests/` de cada módulo implementado. A CI compila e testa todos os módulos com implementação em C, executa sanitizers, gera cobertura e roda benchmarks.

---

## Contribuindo

1. Faça um fork do repositório.
2. Crie uma branch descritiva: `git checkout -b feat/minha-estrutura`.
3. Implemente seguindo o padrão de estrutura de diretórios acima.
4. Use nomes ASCII, sem acentos e sem espaços, para novos módulos.
5. Adicione testes em `tests/`.
6. Garanta que `make`, `make test`, `make sanitize`, `make coverage` e `make benchmark` passam sem erros, quando aplicável.
7. Abra um pull request descrevendo as mudanças; aguarde a CI e a revisão antes do merge na branch protegida `master`.

Encontrou um bug ou tem uma sugestão? [Abra uma issue!](../../issues/new/choose)

---

## Licença

Distribuído sob a licença **Apache 2.0**. Consulte [LICENSE](./LICENSE) para mais informações.
