# Projeto integrador — Cadastro e consulta

[Percurso AED I](README.md)

## Escopo

Implemente cadastro de registros com ID inteiro único e nome de até 63 caracteres. Operações: inserir, remover, consultar, listar em ordem crescente e destruir. Compare vetor dinâmico ordenado e lista simplesmente encadeada; mantenha interface comum e documente propriedade da memória. Não é necessário persistir arquivos.

## Requisitos

- Rejeitar IDs duplicados e entradas inválidas sem alterar estado.
- Tratar falha de alocação; validar tamanhos e usar temporário em realloc.
- Testar vazio, unitário, duplicatas, remoção inicial/intermediária/final, crescimento e falha de alocação simulada.
- Comparar contagens de operações para 100, 1000 e 10000 registros, com mesma sequência e semente documentada. Separar custo de construção e consulta.

## Entregáveis

Código C11, headers, Makefile com test e sanitize, testes automatizados, relatório de invariantes e complexidade, comandos reproduzíveis. Critérios e pesos: [avaliação geral](../RoteiroAulas.md#criterios-de-avaliacao).
