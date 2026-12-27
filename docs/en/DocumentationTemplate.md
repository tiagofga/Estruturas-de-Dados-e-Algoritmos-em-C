# Module documentation template

[Português](../ModeloDocumentacao.md) | **English**

Use this outline to write and review conceptual pages so students can explain a structure, use its API and test their own hypotheses.

| Section | Question it should answer |
|---|---|
| Learning objectives | What should students be able to do? |
| Representation | How are data organized? Which fields or relationships matter? |
| Operations | Which public functions exist, and what are their contracts? |
| Invariants | What remains true after each operation? What happens at boundaries or on failure? |
| Complexity | What are the time/space costs and assumptions? Distinguish worst-case and amortized costs. |
| C example | How do we initialize, use, check returns and release resources? |
| Exercises and tests | How can students practice, verify outcomes and explore limits? |

## Mermaid diagrams

Use Markdown fences with language `mermaid` and keep explanatory text and accessible descriptions (`accTitle`, optionally `accDescr`). Label nodes, edges and states; show before and after for transformations. Diagrams complement, rather than replace, contracts, tables and examples.

The site loads a pinned version of Mermaid only on pages with diagrams, with integrity checking and without sending the referring page. If JavaScript or the CDN is unavailable, the diagram source remains visible and surrounding text explains it. GitHub can also render Mermaid fences in Markdown files.

## Review

- Keep Portuguese and English versions aligned in operations, examples and assumptions.
- Check headers and implementations; do not promise missing operations.
- Compile complete examples and run the module's tests.
- Run `bash scripts/build-site.sh` and check diagrams on wide and narrow screens.
- Link the [matching exercise list](../exercicios/README.md) without duplicating questions.

The initial application covers [linked lists](./LinkedLists.md), [hash tables](./HashTable.md), [heap](./Heap.md), [AVL](./AVL.md), and graphs using an [adjacency matrix](./Graph.md) and [adjacency list](./AdjacencyListGraph.md). Apply it to future revisions of other pages.
