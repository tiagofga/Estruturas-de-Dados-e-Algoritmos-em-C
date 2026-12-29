# Estudo guiado 02 — Árvores binárias e percursos

[Percurso AED II](../README.md) · [Aula](../aulas/semana-02.md) · [Notas de aula](../notas-de-aula/semana-02.md) · [Estudo guiado](../estudos-guiados/semana-02.md) · [Laboratório](../laboratorios/semana-02.md) · [Atividades](../atividades/semana-02.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Preparação

Executar pré-ordem, em ordem e pós-ordem. Leia as notas e a referência.

## Questões orientadoras

1. Qual percurso é adequado para liberar nós?
2. Quais invariantes e pré-condições são necessários?
3. Como altura e número de nós afetam o custo?

## Verificação

Pós-ordem, pois filhos são processados antes do pai.

Tempo Θ(n), pilha O(h), saída Θ(n). O chamador fornece vetor suficiente.

## Aplicação

Raiz 20, filhos 10 e 30: pré 20,10,30; em 10,20,30; pós 10,30,20. Implementar BFS com fila; testar árvore vazia e degenerada; comparar altura e largura.
