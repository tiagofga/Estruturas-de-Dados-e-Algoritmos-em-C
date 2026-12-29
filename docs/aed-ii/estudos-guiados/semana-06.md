# Estudo guiado 06 — Árvores B e B+

[Percurso AED II](../README.md) · [Aula](../aulas/semana-06.md) · [Notas de aula](../notas-de-aula/semana-06.md) · [Estudo guiado](../estudos-guiados/semana-06.md) · [Laboratório](../laboratorios/semana-06.md) · [Atividades](../atividades/semana-06.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Preparação

Distinguir organização multivias e divisão de nós. Leia as notas e a referência.

## Questões orientadoras

1. Por que B+ favorece consultas por intervalo?
2. Quais invariantes e pré-condições são necessários?
3. Como altura e número de nós afetam o custo?

## Verificação

Folhas ordenadas e encadeadas permitem percurso sequencial após localizar início.

Divisão de nó O(t); altura O(log_t n) para árvore B válida. Busca por bloco depende da estratégia interna.

## Aplicação

[10,20,30] → promover 20, folhas [10] e [30]. Em B+, separadores podem ser copiados da folha, mantendo registros nela. Simular divisão de raiz e propagação ao pai; desenhar B+ com folhas ligadas; comparar acessos a blocos.
