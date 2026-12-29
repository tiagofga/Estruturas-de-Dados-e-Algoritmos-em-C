# Estudo guiado 08 — Tabelas hash

[Percurso AED II](../README.md) · [Aula](../aulas/semana-08.md) · [Notas de aula](../notas-de-aula/semana-08.md) · [Estudo guiado](../estudos-guiados/semana-08.md) · [Laboratório](../laboratorios/semana-08.md) · [Atividades](../atividades/semana-08.md)

Referência: [TabelaHash](../../TabelaHash.md) · [Exercícios](../../exercicios/03-hash-heap.md).

## Preparação

Leia as notas e a referência.

## Questões orientadoras

1. Por que atualizar uma chave não deve aumentar o fator de carga?
2. Quais invariantes devem ser preservadas?
3. Qual o custo no pior caso?

## Síntese

A quantidade de chaves distintas permanece igual. Busca esperada O(1+α), pior O(n); rehash O(n+m). Inserção esperada amortizada O(1) com distribuição adequada. O exemplo limita capacidade a 16.

## Aplicação

Com módulo 4, chaves 1,5,9 colidem; com módulo 8, 1 e 9 continuam juntas e 5 muda de balde. Medir comprimentos de cadeias; testar atualização e limite de capacidade; comparar com a API tabela_hash_capacidade e tabela_hash_fator_carga.
