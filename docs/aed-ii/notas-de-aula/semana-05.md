# Notas de aula 05 — Árvores rubro-negras

[Percurso AED II](../README.md) · [Aula](../aulas/semana-05.md) · [Notas de aula](../notas-de-aula/semana-05.md) · [Estudo guiado](../estudos-guiados/semana-05.md) · [Laboratório](../laboratorios/semana-05.md) · [Atividades](../atividades/semana-05.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Conceitos

Raiz e folhas nulas pretas; vermelho não tem filho vermelho; caminhos de cada nó até folhas nulas têm mesma altura negra. Inserção vermelha pode exigir recoloração e rotações. O laboratório é verificador, não implementação de inserção ou remoção.

## Ilustração

![Árvores rubro-negras: representação esquemática](../../assets/images/arvores/rubro-negra.svg)

## Pseudocódigo

```text
validar raiz preta e ordem estrita de BST por limites ancestrais
recursivamente verificar filhos e altura negra
rejeitar vermelho com filho vermelho ou alturas diferentes
```

## Exemplo em C

```c
typedef struct No { int x,vermelho; struct No *e,*d; } No;
int negra(const No *p) {
    if(!p) return 1;
    if(p->vermelho!=0 && p->vermelho!=1) return -1;
    if(p->vermelho && ((p->e&&p->e->vermelho)||(p->d&&p->d->vermelho))) return -1;
    int a=negra(p->e),b=negra(p->d);
    if(a<0||b<0||a!=b) return -1;
    return a+!p->vermelho;
}
int ordem(const No *p,const No *lo,const No *hi) {
    if(!p) return 1;
    if((lo&&p->x<=lo->x)||(hi&&p->x>=hi->x)) return 0;
    return ordem(p->e,lo,p)&&ordem(p->d,p,hi);
}
int valida(const No *p) { return (!p||!p->vermelho)&&negra(p)>0&&ordem(p,NULL,NULL); }
```

## Rastreamento

Raiz 20 preta com filhos 10 e 30 vermelhos é válida; tornar apenas 10 preto quebra igualdade de altura negra.

## Complexidade

Verificação de cores Θ(n) no pior caso, pilha O(h). Operações de uma rubro-negra completa O(log n). O verificador também testa a ordenação estrita de BST em O(n), usando limites ancestrais. Pressupõe uma árvore finita e acíclica.
