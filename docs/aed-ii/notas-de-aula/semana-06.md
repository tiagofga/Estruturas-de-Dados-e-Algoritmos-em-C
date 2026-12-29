# Notas de aula 06 — Árvores B e B+

[Percurso AED II](../README.md) · [Aula](../aulas/semana-06.md) · [Notas de aula](../notas-de-aula/semana-06.md) · [Estudo guiado](../estudos-guiados/semana-06.md) · [Laboratório](../laboratorios/semana-06.md) · [Atividades](../atividades/semana-06.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Conceitos

Árvore B de grau mínimo t possui até 2t−1 chaves por nó e, salvo raiz, ao menos t−1. Todas as folhas têm mesma profundidade. B+ mantém registros ou referências de registros nas folhas, geralmente ligadas; internos guardam separadores. A referência Arvore trata árvores binárias, não implementa B/B+. O exemplo divide um nó folha cheio de árvore B com t=2.

## Ilustração

![Árvores B e B+: representação esquemática](../../assets/images/arvores/b-bmais.svg)

## Pseudocódigo

```text
em nó cheio [a,b,c], promover b ao pai
manter a à esquerda e c à direita
```

## Exemplo em C

```c
typedef struct { int k[3]; size_t n; } Folha;
int dividir(Folha cheia,Folha *e,int *meio,Folha *d) {
    if(cheia.n!=3 || !e || !meio || !d || e==d) return 0;
    if(!(cheia.k[0]<cheia.k[1]&&cheia.k[1]<cheia.k[2])) return 0;
    *e=(Folha){{cheia.k[0],0,0},1};
    *meio=cheia.k[1];
    *d=(Folha){{cheia.k[2],0,0},1};
    return 1;
}
```

## Rastreamento

[10,20,30] → promover 20, folhas [10] e [30]. Em B+, separadores podem ser copiados da folha, mantendo registros nela.

## Complexidade

Divisão de nó O(t); altura O(log_t n) para árvore B válida. Busca por bloco depende da estratégia interna.
