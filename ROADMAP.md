# Roadmap — Estruturas de Dados e Algoritmos em C

O objetivo é evoluir o repositório como material de ensino de AED, preservando as implementações executáveis em C, a estrutura modular e o roteiro de 15 semanas. As versões abaixo organizam os ciclos de trabalho, sem compromissos de data. Consulte o [changelog](./CHANGELOG.md) e as [releases](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/releases) para o histórico.

## Estado de partida

- No início do planejamento, o README identificava v0.5.0; a branch principal é `master`.
- 14 módulos compilados/testados na CI; infraestrutura de cobertura, sanitizers e benchmarks existente.
- Documentação PT/EN, seis listas de exercícios e roteiro de aulas existentes.
- MkDocs, GitHub Pages e integração de analytics já incorporados (PRs #9–#12).
- Contribuições via PR (PR #8); preservar proteção da branch e aguardar CI antes de integrar.
- A validação estrita do MkDocs foi temporariamente relaxada no PR #10 e restaurada na v0.7.0 pela issue #16.

## Milestones

### v0.6.0 — Estabilização técnica (implementação concluída)

- [x] [#15 — Corrigir Quick Sort com partição em três vias](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/15)
- [x] [#22 — Redimensionar tabela hash e documentar fator de carga](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/22)
- [x] [#21 — Propagar falhas de alocação do Merge Sort](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/21)
- [x] [#23 — Cobrir remoção intermediária da lista simplesmente encadeada](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/23)
- [x] [#13 — Revisar encapsulamento e contratos dos TADs](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/13)

### v0.7.0 — Site e documentação (implementação concluída)

- [x] [#16 — Normalizar links do MkDocs e restaurar validação estrita](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/16)
- [x] [#18 — Publicar exercícios no menu do site](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/18)
- [x] [#19 — Padronizar e ampliar documentação com diagramas Mermaid](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/19)

### v0.8.0 — Organização pedagógica

- [ ] [#20 — Estruturar materiais didáticos nas 15 semanas](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/20)

### v0.9.0 — Visualizações interativas

- [ ] [#17 — Adicionar visualizações interativas de estruturas e algoritmos](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/17)

### v1.0.0 — Consolidação e release

- [ ] [#14 — Consolidar qualidade, CI e release educacional v1.0.0](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/14)

## Critérios de passagem

- **v0.6.0:** regressões e contratos técnicos resolvidos, testes e benchmarks pertinentes, documentação consistente.
- **v0.7.0:** navegação de exercícios, build estrito sem warnings, material de referência com diagramas e links válidos.
- **v0.8.0:** materiais públicos mapeados ao roteiro de 15 semanas, objetivos, laboratórios e exercícios alinhados.
- **v0.9.0:** visualizações integradas e validadas por módulo, preservando acessibilidade e execução em C.
- **v1.0.0:** revisão técnica e pedagógica, CI estável, documentação consistente, changelog e release revisados.

## Fluxo de entrega

Priorizar P0/P1 antes das expansões; cada issue deve ter critérios verificáveis e PRs pequenos.
Conferir `make`, `make test`, `make sanitize`, `make coverage`, `make benchmark` e a validação do site conforme o escopo.
Manter código, exemplos, testes e documentação sincronizados. Não fazer push direto em `master`.
As issues são a fonte de acompanhamento; marcar as caixas após a conclusão correspondente.
