# Notas de aula 02 — Árvores binárias e percursos

[Percurso AED II](../README.md) · [Aula](../aulas/semana-02.md) · [Notas de aula](../notas-de-aula/semana-02.md) · [Estudo guiado](../estudos-guiados/semana-02.md) · [Laboratório](../laboratorios/semana-02.md) · [Atividades](../atividades/semana-02.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Conceitos

Árvore binária tem até dois filhos por nó. A ordem de visita da raiz distingue os três percursos DFS; BFS usa fila. Em ordem só garante chaves crescentes se a propriedade BST for satisfeita.

## Ilustração

![Árvores binárias e percursos: representação esquemática](../../assets/images/arvores/percursos.svg)

## Pseudocódigo

```text
pré: visite raiz, esquerda, direita
em: esquerda, raiz, direita
pós: esquerda, direita, raiz
```

## Exemplo em C

```c
typedef struct No { int x; struct No *e,*d; } No;
void percurso(const No *p,int modo,int *v,size_t *n) {
    if(!p) return;
    if(modo==0) v[(*n)++]=p->x;
    percurso(p->e,modo,v,n);
    if(modo==1) v[(*n)++]=p->x;
    percurso(p->d,modo,v,n);
    if(modo==2) v[(*n)++]=p->x;
}
```

## Rastreamento

Raiz 20, filhos 10 e 30: pré 20,10,30; em 10,20,30; pós 10,30,20.

## Complexidade

Tempo Θ(n), pilha O(h), saída Θ(n). O chamador fornece vetor suficiente.
