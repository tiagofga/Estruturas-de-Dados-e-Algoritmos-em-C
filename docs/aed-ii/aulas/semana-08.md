# Aula 08 — Tabelas hash

[Percurso AED II](../README.md) · [Aula](../aulas/semana-08.md) · [Notas de aula](../notas-de-aula/semana-08.md) · [Estudo guiado](../estudos-guiados/semana-08.md) · [Laboratório](../laboratorios/semana-08.md) · [Atividades](../atividades/semana-08.md)

Referência: [TabelaHash](../../TabelaHash.md) · [Exercícios](../../exercicios/03-hash-heap.md).

## Objetivos

Explicar invariantes, rastrear operações e justificar custos de Tabelas hash.

## Sequência sugerida

1. Diagnóstico: Por que atualizar uma chave não deve aumentar o fator de carga?
2. Exposição: Encadeamento separado resolve colisões comparando chaves no balde. O módulo real dobra capacidade antes de ultrapassar carga 0,75, preservando estado em falha. O exemplo usa hash modular simplificado e nós em vetor, sem alocação, para isolar a religação.
3. Demonstração: Com módulo 4, chaves 1,5,9 colidem; com módulo 8, 1 e 9 continuam juntas e 5 muda de balde.
4. Prática: Medir comprimentos de cadeias; testar atualização e limite de capacidade; comparar com a API tabela_hash_capacidade e tabela_hash_fator_carga.
5. Síntese: Busca esperada O(1+α), pior O(n); rehash O(n+m). Inserção esperada amortizada O(1) com distribuição adequada. O exemplo limita capacidade a 16.

## Diagrama

```mermaid
flowchart TD
 A[Balde 1] --> B[9] --> C[5] --> D[1]
 E[Balde 1 após rehash] --> F[9] --> G[1]
 H[Balde 5] --> I[5]
```

## Ilustração

![Tabelas hash: Com módulo 4, chaves 1,5,9 colidem; com módulo 8, 1 e 9 continuam juntas e 5 muda de balde.](../../assets/images/hash/rehash.svg)
