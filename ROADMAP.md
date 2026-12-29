# Roadmap — Estruturas de Dados e Algoritmos em C

O objetivo é evoluir o repositório como material de ensino de AED, preservando as implementações executáveis em C, a estrutura modular e a organização curricular em AED I e AED II, com 15 semanas por semestre. As versões abaixo organizam os ciclos de trabalho, sem compromissos de data. Consulte o [changelog](./CHANGELOG.md) e as [releases](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/releases) para o histórico.

## Estado de partida

- No início do planejamento, o README identificava v0.5.0; a branch principal é `main`.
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

- [ ] [#20 — Estruturar materiais didáticos de AED I e AED II](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/20)

### v0.9.0 — Aprofundamento acadêmico de AED I

- [ ] Validar padrão editorial e piloto da semana 01.
- [ ] Expandir as 15 semanas com fundamentação, corretude, exemplos resolvidos, práticas e referências.

### v0.10.0 — Aprofundamento acadêmico de AED II

- [ ] Expandir as 15 semanas com invariantes, demonstrações, análise de algoritmos e aplicações.

### v0.11.0 — Visualizações interativas

- [ ] [#17 — Adicionar visualizações interativas de estruturas e algoritmos](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/17)

### v0.12.0 — Segurança e governança (planejado)

- [ ] Dependabot para Python e GitHub Actions; revisar dependências e atualizações.
- [ ] CodeQL para C/C++ com cobertura dos módulos compilados.
- [ ] Auditoria de dependências Python com `pip-audit`.
- [ ] Validador de SVG estático: rejeitar scripts, eventos, referências externas e foreignObject; testar casos negativos.
- [ ] Auditoria de workflows com `zizmor`; revisar permissões mínimas e fixação de ações por SHA.
- [ ] Revisar Secret Scanning e Push Protection conforme disponibilidade.
- [ ] Criar SECURITY.md com canal de reporte responsável.
- [ ] Revisar rulesets e checks obrigatórios após estabilização dos workflows.
- [ ] Atualizar indicadores de segurança nos READMEs somente após validação.

### v1.0.0 — Consolidação e release

- [ ] [#14 — Consolidar qualidade, CI e release educacional v1.0.0](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/issues/14)

## Critérios de passagem

- **v0.6.0:** regressões e contratos técnicos resolvidos, testes e benchmarks pertinentes, documentação consistente.
- **v0.7.0:** navegação de exercícios, build estrito sem warnings, material de referência com diagramas e links válidos.
- **v0.8.0:** roteiros de AED I e AED II (30 semanas), materiais públicos mapeados, objetivos, laboratórios e exercícios alinhados; lacunas curriculares identificadas sem apresentar conteúdo pendente como disponível.
- **v0.9.0 e v0.10.0:** revisão individual das 15 semanas de cada semestre, alinhamento entre dois encontros teóricos semanais, laboratório de AED I ou prática complementar de AED II e avaliação, exemplos verificados e referências bibliográficas.
- **v0.11.0:** visualizações integradas e validadas por módulo de ambos os semestres, preservando acessibilidade e execução em C.
- **v0.12.0:** checks de segurança executados e revisados, achados tratados ou documentados, política de reporte publicada e proteção de branch validada; recursos indisponíveis registrados explicitamente.
- **v1.0.0:** revisão técnica e pedagógica dos dois semestres, CI estável, documentação consistente, changelog e release revisados; edição digital consolidada e PDF revisado.

## Organização curricular

| Componente | AED I | AED II |
|---|---:|---:|
| Semanas | 15 | 15 |
| Encontros teóricos semanais (2 horários cada) | 2 | 2 |
| Horas-aula teóricas | 60 | 60 |
| Horas-aula de laboratório | 30 | 0 |
| Total de horas-aula | 90 | 60 |

Planejamento de 150 horas-aula no conjunto, considerando um encontro semanal de laboratório de dois horários em AED I. AED II não possui laboratório formal; suas práticas computacionais são demonstrações em aula ou atividades extraclasse.

- **AED I:** fundamentos de C, memória, recursividade, TAD, complexidade, listas, pilhas, filas, busca e ordenação.
- **AED II:** árvores, heaps, hash, grafos e algoritmos avançados.
- Cada semestre tem 15 semanas, com objetivos, referências, práticas em C e exercícios. Os módulos existentes serão compartilhados, sem duplicação de código.
- Lacunas a desenvolver: listas circulares, árvores rubro-negras e árvores B/B+. A implementação desses módulos será acompanhada em issues específicas, após revisão de escopo.
- A issue #20 contempla a organização pedagógica; visualizações interativas permanecem na #17 e a consolidação na #14.

## Fluxo de entrega

Priorizar P0/P1 antes das expansões; cada issue deve ter critérios verificáveis e PRs pequenos.
Conferir `make`, `make test`, `make sanitize`, `make coverage`, `make benchmark` e a validação do site conforme o escopo.
Manter código, exemplos, testes e documentação sincronizados. Não fazer push direto em `main`.
As issues são a fonte de acompanhamento; marcar as caixas após a conclusão correspondente.
