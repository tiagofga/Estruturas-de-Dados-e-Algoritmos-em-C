# Aula 02 — Árvores binárias e percursos

[Percurso AED II](../README.md) · [Aula](../aulas/semana-02.md) · [Notas de aula](../notas-de-aula/semana-02.md) · [Estudo guiado](../estudos-guiados/semana-02.md) · [Laboratório](../laboratorios/semana-02.md) · [Atividades](../atividades/semana-02.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Objetivos

Executar pré-ordem, em ordem e pós-ordem.

## Sequência sugerida

1. Diagnóstico: Qual percurso é adequado para liberar nós?
2. Exposição: Árvore binária tem até dois filhos por nó. A ordem de visita da raiz distingue os três percursos DFS; BFS usa fila. Em ordem só garante chaves crescentes se a propriedade BST for satisfeita.
3. Demonstração: Raiz 20, filhos 10 e 30: pré 20,10,30; em 10,20,30; pós 10,30,20.
4. Prática: Implementar BFS com fila; testar árvore vazia e degenerada; comparar altura e largura.
5. Síntese: Tempo Θ(n), pilha O(h), saída Θ(n). O chamador fornece vetor suficiente.

## Diagrama

```mermaid
flowchart TD
 A[20] --> B[10]
 A --> C[30]
```

## Ilustração

![Árvores binárias e percursos: representação esquemática](../../assets/images/arvores/percursos.svg)
