# Notas de aula 08 — Tabelas hash

[Percurso AED II](../README.md) · [Aula](../aulas/semana-08.md) · [Notas de aula](../notas-de-aula/semana-08.md) · [Estudo guiado](../estudos-guiados/semana-08.md) · [Laboratório](../laboratorios/semana-08.md) · [Atividades](../atividades/semana-08.md)

Referência: [TabelaHash](../../TabelaHash.md) · [Exercícios](../../exercicios/03-hash-heap.md).

## Conceitos

Encadeamento separado resolve colisões comparando chaves no balde. O módulo real dobra capacidade antes de ultrapassar carga 0,75, preservando estado em falha. O exemplo usa hash modular simplificado e nós em vetor, sem alocação, para isolar a religação.

## Ilustração

![Tabelas hash: Com módulo 4, chaves 1,5,9 colidem; com módulo 8, 1 e 9 continuam juntas e 5 muda de balde.](../../assets/images/hash/rehash.svg)

## Pseudocódigo

```text
calcular balde; procurar chave
se nova chave exceder carga: dobrar e recalcular índices
inserir no início da cadeia
```

## Exemplo em C

```c
enum { MAX=16 };
typedef struct { unsigned chave; int valor,prox; } No;
typedef struct { No nos[MAX]; int balde[MAX]; size_t n,m; } Hash;
void rehash(Hash *h,size_t m){
    if(m!=4&&m!=8&&m!=16)return;
    h->m=m;
    for(size_t i=0;i<m;++i)h->balde[i]=-1;
    for(size_t i=0;i<h->n;++i){size_t b=h->nos[i].chave%m;
        h->nos[i].prox=h->balde[b];h->balde[b]=(int)i;}
}
int buscar(const Hash *h,unsigned k){
    for(int i=h->balde[k%h->m];i>=0;i=h->nos[i].prox)
        if(h->nos[i].chave==k)return i;
    return -1;
}
int inserir(Hash *h,unsigned k,int v){
    int i=buscar(h,k);
    if(i>=0){h->nos[i].valor=v;return 1;}
    if(h->n==MAX)return 0;
    if(h->n+1>3*h->m/4){
        if(h->m==MAX)return 0;
        rehash(h,2*h->m);
    }
    size_t b=k%h->m,j=h->n++;
    h->nos[j]=(No){k,v,h->balde[b]};h->balde[b]=(int)j;
    return 1;
}
```

## Rastreamento

Com módulo 4, chaves 1,5,9 colidem; com módulo 8, 1 e 9 continuam juntas e 5 muda de balde.

## Complexidade

Busca esperada O(1+α), pior O(n); rehash O(n+m). Inserção esperada amortizada O(1) com distribuição adequada. O exemplo admite 4, 8 e 16 baldes e exige inicialização com `rehash(&h,4)`. Capacidade inválida não altera a tabela. Com carga máxima de 0,75, admite até 12 chaves; a atualização de chave existente continua permitida.
