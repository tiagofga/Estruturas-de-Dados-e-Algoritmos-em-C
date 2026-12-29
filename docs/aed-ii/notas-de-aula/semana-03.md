# Notas de aula 03 — Árvore binária de busca (BST)

[Percurso AED II](../README.md) · [Aula](../aulas/semana-03.md) · [Notas de aula](../notas-de-aula/semana-03.md) · [Estudo guiado](../estudos-guiados/semana-03.md) · [Laboratório](../laboratorios/semana-03.md) · [Atividades](../atividades/semana-03.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Conceitos

A API BST existente insere, busca, percorre e destrói; não expõe remoção. O exemplo independente acrescenta remoção para fins didáticos. Chaves distintas: esquerda menor, direita maior. Com dois filhos, substitua pela menor chave da direita e remova esse sucessor.

## Ilustração

![Árvore binária de busca (BST): representação esquemática](../../assets/images/arvores/bst.svg)

## Pseudocódigo

```text
buscar chave; se folha ou um filho, religar e liberar
se dois filhos, copiar sucessor e removê-lo
```

## Exemplo em C

```c
typedef struct No { int x; struct No *e,*d; } No;
int inserir(No **p,int x) {
    while(*p) {
        if((*p)->x==x) return 0;
        p=x<(*p)->x?&(*p)->e:&(*p)->d;
    }
    No *q=malloc(sizeof *q);
    if(!q) return 0;
    *q=(No){x,NULL,NULL}; *p=q; return 1;
}
int buscar(const No *p,int x) {
    while(p && p->x!=x) p=x<p->x?p->e:p->d;
    return p!=NULL;
}
No *remover(No *p,int x) {
    if(!p) return NULL;
    if(x<p->x) p->e=remover(p->e,x);
    else if(x>p->x) p->d=remover(p->d,x);
    else {
        if(!p->e || !p->d) {
            No *q=p->e?p->e:p->d; free(p); return q;
        }
        No *q=p->d; while(q->e) q=q->e;
        p->x=q->x; p->d=remover(p->d,q->x);
    }
    return p;
}
void destruir(No *p) {
    if(p) { destruir(p->e); destruir(p->d); free(p); }
}
```

## Rastreamento

Remover 20 com filhos 10 e 30, sendo 25 filho esquerdo de 30: sucessor 25 vira raiz.

## Complexidade

Operações O(h), pior O(n); altura esperada O(log n) sob inserção aleatória de chaves distintas.
