# Data Structures and Algorithms in C

[Português](./README.md) | **English**

[![CI](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/actions/workflows/ci.yml/badge.svg)](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/actions/workflows/ci.yml)
[![release](https://img.shields.io/github/v/release/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C)](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/releases)
[![license](https://img.shields.io/badge/license-Apache--2.0-blue.svg)](./LICENSE)
![C](https://img.shields.io/badge/C-language-brightgreen)
![gcc](https://img.shields.io/badge/GCC-7%2B-informational)
[![contributions welcome](https://img.shields.io/badge/contributions-welcome-brightgreen.svg)](../../issues)
<br>
[![issues welcome](https://img.shields.io/badge/issues-welcome-brightgreen.svg)](../../issues)

Educational repository with implementations of data structures and algorithms in C, including fundamental and advanced structures, executable examples, automated tests, module-level documentation, practical exercises, test coverage, and benchmarks.

> **Tip:** choosing the right data structure is as important as choosing the right algorithm.
> Each structure has its own operations, costs, and complexity trade-offs.

---

## Learning materials and online documentation

- [Course website](https://tiagofga.github.io/Estruturas-de-Dados-e-Algoritmos-em-C/) — PT/EN documentation, C examples, and Mermaid diagrams.
- [Two-semester course plan (30 weeks)](./docs/RoteiroAulas.md) and [six exercise lists](https://tiagofga.github.io/Estruturas-de-Dados-e-Algoritmos-em-C/exercicios/) (in Portuguese).
- [Documentation template](./docs/en/DocumentationTemplate.md) for new pages.
- [Roadmap](./ROADMAP.md), [changelog](./CHANGELOG.md), and [releases](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/releases).

## Learning paths

- [AED I](./docs/aed-i/README.md): introductory materials for all 15 weeks, integrative project and public practice exam (Portuguese).
- [AED II](./docs/aed-ii/README.md): introductory materials for all 15 weeks, integrative project and public practice exam (Portuguese).

## Security and governance

Existing CI runs tests and sanitizers where applicable. The [v0.10.0 roadmap](./ROADMAP.md) plans Dependabot, CodeQL, pip-audit, SVG validation, zizmor, permission and ruleset reviews, a reporting policy, and secret exposure protection where available. These additional controls are planned, not verified as active.

## Version highlights

- **v0.6.0 — Technical stabilization:** three-way Quick Sort with median-of-three and smaller-side recursion; automatic rehash; Merge Sort allocation failure handling; middle-node removal tests; ADT contract review.
- **v0.7.0 — Website and documentation:** strict MkDocs validation; exercises in the menu; six expanded PT/EN modules, with 28 Mermaid diagrams and C examples.

---

## Implemented structures and algorithms

| Module | Documentation | Description | Main complexity |
|--------|---------------|-------------|-----------------|
| [ADT](./Fundamentos/TAD) | [docs/en/TAD.md](./docs/en/TAD.md) | Abstract Data Type — interface vs. implementation | — |
| [List](./Lineares/Lista) | [docs/en/List.md](./docs/en/List.md) | Dynamic sequential list, static version, linear/binary search, and configurable sorting | O(1) end insertion, O(n) middle operations |
| [SinglyLinkedList](./Lineares/ListaEncadeada) | [docs/en/LinkedLists.md](./docs/en/LinkedLists.md) | Singly linked list | O(1) front insertion, O(n) search/removal |
| [DoublyLinkedList](./Lineares/ListaDuplamenteEncadeada) | [docs/en/LinkedLists.md](./docs/en/LinkedLists.md) | Doubly linked list | O(1) front/back insertion, O(n) search/removal |
| [Queue](./Lineares/Fila) | [docs/en/Queue.md](./docs/en/Queue.md) | Dynamic circular queue (FIFO) and static version, both with fixed capacity | O(1) enqueue/dequeue |
| [Stack](./Lineares/Pilha) | [docs/en/Stack.md](./docs/en/Stack.md) | Dynamic sequential stack (LIFO) and static version, both with fixed capacity | O(1) push/pop |
| [HashTable](./Hash/TabelaHash) | [docs/en/HashTable.md](./docs/en/HashTable.md) | Opaque hash table with separate chaining and automatic rehash | O(1) expected (amortized insert), O(n) worst case |
| [Heap](./Heaps/Heap) | [docs/en/Heap.md](./docs/en/Heap.md) | Dynamic max heap, priority queue, and heap sort | O(1) peek, O(log n) amortized insertion, O(log n) removal |
| [Tree](./Arvores/Árvore) / [Arvore](./Arvores/Arvore) | [docs/en/Tree.md](./docs/en/Tree.md) | Binary Search Tree (BST) + AVL/Red-Black concepts | O(log n) average, O(n) worst case |
| [AVL](./Arvores/AVL) | [docs/en/AVL.md](./docs/en/AVL.md) | Opaque AVL tree with insertion, removal, rotations, and automatic balancing | O(log n) search/insert/remove |
| [Graph](./Grafos/Grafo) | [docs/en/Graph.md](./docs/en/Graph.md) | Graph using an adjacency matrix, positive weights, BFS/DFS/Dijkstra, and topological sort | O(1) edge lookup |
| [AdjacencyListGraph](./Grafos/GrafoListaAdjacencia) | [docs/en/AdjacencyListGraph.md](./docs/en/AdjacencyListGraph.md) | Graph using adjacency lists, positive weights, BFS/DFS, and Dijkstra | O(V + E) BFS/DFS |
| [GraphAlgorithms](./Grafos/AlgoritmosGrafos) | [docs/en/AdvancedGraphAlgorithms.md](./docs/en/AdvancedGraphAlgorithms.md) | Classic algorithms: Union-Find, Kruskal, Prim, Bellman-Ford, and Floyd-Warshall | O(E log E), O(VE), O(V³) |
| [Sorting Methods](./Ordenacao/Métodos%20de%20Ordenação) / [MetodosOrdenacao](./Ordenacao/MetodosOrdenacao) | [docs/en/SortingMethods.md](./docs/en/SortingMethods.md) | Bubble, Insertion, Selection, Merge, Quick, and Heap Sort | O(n²) to O(n log n) |
| [Search Methods](./Busca/Métodos%20de%20Busca) / [MetodosBusca](./Busca/MetodosBusca) | [docs/en/SearchMethods.md](./docs/en/SearchMethods.md) | Linear, Binary, Jump, Interpolation, and Exponential Search | O(n) to O(log n) |
| [Computational Cost and Complexity](./Complexidade) | [docs/en/ComputationalCost.md](./docs/en/ComputationalCost.md) | Time/space cost, growth rates, and asymptotic analysis | O(1) to O(2ⁿ) |

---

## Module status

| Module | Build | Tests | Sanitizer | Coverage | Benchmark | PT/EN docs |
|--------|-------|-------|-----------|----------|-----------|------------|
| List/Queue/Stack | CI | CI | — | — | — | Yes |
| Heap | CI | CI | CI | CI | — | Yes |
| HashTable | CI | CI | CI | CI | CI | Yes |
| Singly/Doubly linked lists | CI | CI | CI | CI | — | Yes |
| Tree / AVL | CI | CI | AVL | AVL | AVL | Yes |
| Graph / AdjacencyListGraph | CI | CI | AdjacencyListGraph | AdjacencyListGraph | — | Yes |
| GraphAlgorithms | CI | CI | CI | CI | CI | Yes |
| Search / Sorting | CI | CI | Sorting | — | Sorting | Yes |

---

## Technical quality

- `AVL` uses an opaque node type in the public header.
- `TabelaHash` uses an opaque ADT in the public header.
- `UnionFind` uses an opaque ADT in the public header of `AlgoritmosGrafos`.
- Allocation-sensitive modules validate allocation sizes and destroyed states before use.
- `make coverage` generates a `gcov` report for new and advanced modules.
- `make benchmark` runs a CSV benchmark in `benchmarks/`.
- Legacy modules with accents/spaces have ASCII aliases: `Arvore`, `MetodosOrdenacao`, and `MetodosBusca`.

---

## Prerequisites

- GCC 7 or newer
- GNU Make
- `gcov`, for test coverage

```bash
gcc --version
make --version
gcov --version
```

---

## Repository layout

| Path | Contents |
|------|----------|
| `Makefile` | Global targets for build, tests, sanitizers, coverage, benchmarks, and cleanup |
| `Fundamentos/` | ADT and base concepts |
| `Lineares/` | List, linked lists, queue, and stack |
| `Arvores/` | BST, ASCII alias, and AVL |
| `Grafos/` | Adjacency matrix, adjacency list, and classic graph algorithms |
| `Heaps/` | Max heap and priority queue |
| `Hash/` | Hash table |
| `Ordenacao/` | Sorting methods and ASCII alias |
| `Busca/` | Search methods and ASCII alias |
| `Complexidade/` | Introductory explanation dedicated to computational cost and Big-O |
| `include/comum/` | Shared memory-safety and allocation helpers |
| `*/include/` | Public headers for each module |
| `*/src/` | Implementations and executable examples |
| `*/tests/` | Automated tests per module |
| `docs/` | Complete Portuguese documentation |
| `docs/en/` | English documentation |
| `exercicios/` | Practice exercises by topic |
| `benchmarks/` | Consolidated CSV benchmark |
| `scripts/` | Helper scripts for coverage and site generation |
| `mkdocs.yml` | Site configuration and PT/EN navigation |
| `ROADMAP.md` / `CHANGELOG.md` | Planning and change history |

---

## Usage

### Clone the repository

```bash
git clone https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C.git
cd Estruturas-de-Dados-e-Algoritmos-em-C
```

### Build and test the whole project

```bash
make
make test
make sanitize
make coverage
make benchmark
make clean
```

### Build and run one module

```bash
cd Grafos/AlgoritmosGrafos  # or Hash/TabelaHash, Lineares/ListaEncadeada, Grafos/GrafoListaAdjacencia, Arvores/AVL etc.
make
make run
make test
make clean
```

---

## Documentation

The [`docs/`](./docs) folder contains the main Portuguese documentation. The English version is available in [`docs/en/`](./docs/en), with equivalent or summarized reference pages depending on the module.

- [ADT — Abstract Data Type](./docs/en/TAD.md)
- [Dynamic sequential list](./docs/en/List.md)
- [Linked lists](./docs/en/LinkedLists.md)
- [Circular queue](./docs/en/Queue.md)
- [Sequential stack](./docs/en/Stack.md)
- [Hash table](./docs/en/HashTable.md)
- [Max heap and priority queue](./docs/en/Heap.md)
- [Binary Search Tree](./docs/en/Tree.md)
- [AVL](./docs/en/AVL.md)
- [Graph with adjacency matrix](./docs/en/Graph.md)
- [Graph with adjacency list](./docs/en/AdjacencyListGraph.md)
- [Advanced graph algorithms](./docs/en/AdvancedGraphAlgorithms.md)
- [Benchmarks](./docs/Benchmarks.md)
- [Repository organization](./docs/en/RepositoryOrganization.md)
- [Makefiles and build pattern](./docs/en/Makefiles.md)
- [ASCII aliases](./docs/AliasesASCII.md)
- [Complexity and Big-O](./docs/en/Algorithms.md)
- [Computational cost and complexity](./docs/en/ComputationalCost.md)
- [Search methods for arrays](./docs/en/SearchMethods.md)
- [Sorting methods for arrays](./docs/en/SortingMethods.md)
- [Static vs. dynamic list/queue/stack](./docs/en/StaticVsDynamic.md)
- [Memory safety and allocation](./docs/en/MemorySafety.md)
- [Module naming policy](./docs/PadraoNomes.md)

### Run the documentation locally

With Python and an active virtual environment:

```bash
python -m pip install -r requirements.txt
bash scripts/build-site.sh
python -m mkdocs serve
```

The strict build validates navigation, links, and anchors. Mermaid diagrams load on demand; if the CDN is unavailable, their source remains visible.

## Exercises and course plan

- [Exercises by module](./exercicios/README.md)
- [Suggested weekly course plan](./docs/RoteiroAulas.md)

---

## Automated tests

Automated tests are organized in each module's `tests/` directory. The CI builds and tests all implemented modules, runs sanitizer tests, generates coverage artifacts, and executes benchmarks.

---

## Contributing

1. Fork the repository.
2. Create a descriptive branch: `git checkout -b feat/my-structure`.
3. Follow the existing directory layout.
4. Use ASCII names, without accents and without spaces, for new modules.
5. Add tests in `tests/`.
6. Ensure `make`, `make test`, `make sanitize`, `make coverage`, and `make benchmark` pass when applicable.
7. Open a pull request describing the changes; wait for CI and review before merging into protected `master`.

Found a bug or have a suggestion? [Open an issue.](../../issues/new/choose)

---

## License

Distributed under the **Apache 2.0** license. See [LICENSE](./LICENSE) for more information.
