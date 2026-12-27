# Modelo de documentação por módulo

**Português** | [English](./en/DocumentationTemplate.md)

Use este roteiro para escrever e revisar as páginas conceituais. O objetivo é que o estudante consiga explicar a estrutura, usar a API e testar as próprias hipóteses.

| Seção | Pergunta que deve responder |
|---|---|
| Objetivos de aprendizagem | O que o estudante deve conseguir fazer ao final? |
| Representação | Como os dados são organizados e quais campos ou relações importam? |
| Operações | Quais funções públicas existem e quais seus contratos? |
| Invariantes | O que continua verdadeiro após cada operação? O que acontece em limites e falhas? |
| Complexidade | Qual custo em tempo e espaço, sob quais hipóteses? Diferencie pior caso e amortizado. |
| Exemplo C | Como inicializar, usar, verificar retornos e liberar recursos? |
| Exercícios e testes | Como praticar, verificar resultados e explorar limites? |

## Diagramas Mermaid

Use blocos Markdown com linguagem `mermaid`, mantendo o texto explicativo e a descrição alternativa (`accTitle` e, quando útil, `accDescr`). Rotule nós, arestas e estados; para passos de transformação, mostre antes e depois. Não use diagramas como substitutos de contratos, tabelas ou exemplos.

O site carrega a versão fixada de Mermaid somente nas páginas com diagramas, com verificação de integridade e sem referenciador. Sem JavaScript ou sem acesso ao CDN, o código Mermaid permanece disponível e o texto explica a representação. O GitHub também pode renderizar blocos Mermaid nos arquivos Markdown.

## Revisão

- Compare as versões em português e inglês: mesmas operações, exemplos e hipóteses.
- Confira a API nos cabeçalhos e a implementação no módulo; evite prometer operações que não existem.
- Compile os exemplos completos e execute os testes do módulo pertinente.
- Rode `bash scripts/build-site.sh` e confira a renderização dos diagramas em tela larga e estreita.
- Vincule a [lista de exercícios correspondente](./exercicios/README.md), sem duplicar enunciados.

A aplicação inicial deste modelo cobre [listas encadeadas](./ListasEncadeadas.md), [hash](./TabelaHash.md), [heap](./Heap.md), [AVL](./AVL.md) e grafos por [matriz](./Grafo.md) e [lista de adjacência](./GrafoListaAdjacencia.md). Use-o também em revisões futuras das demais páginas.
