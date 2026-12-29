# Aula 06 — Árvores B e B+

[Percurso AED II](../README.md) · [Aula](../aulas/semana-06.md) · [Notas de aula](../notas-de-aula/semana-06.md) · [Estudo guiado](../estudos-guiados/semana-06.md) · [Laboratório](../laboratorios/semana-06.md) · [Atividades](../atividades/semana-06.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Objetivos

Distinguir organização multivias e divisão de nós.

## Sequência sugerida

1. Diagnóstico: Por que B+ favorece consultas por intervalo?
2. Exposição: Árvore B de grau mínimo t possui até 2t−1 chaves por nó e, salvo raiz, ao menos t−1. Todas as folhas têm mesma profundidade. B+ mantém registros ou referências de registros nas folhas, geralmente ligadas; internos guardam separadores. A referência Arvore trata árvores binárias, não implementa B/B+. O exemplo divide um nó folha cheio de árvore B com t=2.
3. Demonstração: [10,20,30] → promover 20, folhas [10] e [30]. Em B+, separadores podem ser copiados da folha, mantendo registros nela.
4. Prática: Simular divisão de raiz e propagação ao pai; desenhar B+ com folhas ligadas; comparar acessos a blocos.
5. Síntese: Divisão de nó O(t); altura O(log_t n) para árvore B válida. Busca por bloco depende da estratégia interna.

## Diagrama

```mermaid
flowchart TD
 A[10 20 30] --> B[20]
 B --> C[10]
 B --> D[30]
```

## Ilustração

![Árvores B e B+: representação esquemática](../../assets/images/arvores/b-bmais.svg)
