# Laboratório 02 — Árvores binárias e percursos

[Percurso AED II](../README.md) · [Aula](../aulas/semana-02.md) · [Notas de aula](../notas-de-aula/semana-02.md) · [Estudo guiado](../estudos-guiados/semana-02.md) · [Laboratório](../laboratorios/semana-02.md) · [Atividades](../atividades/semana-02.md)

Referência: [Arvore](../../Arvore.md) · [Exercícios de árvores](../../exercicios/04-arvores.md).

## Objetivo

Executar pré-ordem, em ordem e pós-ordem.

## Exemplo reproduzível

Salve como `semana-02.c`. Exemplo independente; pressupõe estruturas válidas e acíclicas, argumentos válidos e memória suficiente, salvo falhas testadas.

```c
#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

typedef struct No { int x; struct No *e,*d; } No;
void percurso(const No *p,int modo,int *v,size_t *n) {
    if(!p) return;
    if(modo==0) v[(*n)++]=p->x;
    percurso(p->e,modo,v,n);
    if(modo==1) v[(*n)++]=p->x;
    percurso(p->d,modo,v,n);
    if(modo==2) v[(*n)++]=p->x;
}

int main(void) {
    No a={10,NULL,NULL}, b={30,NULL,NULL}, r={20,&a,&b};
    int v[3], e[3][3]={{20,10,30},{10,20,30},{10,30,20}};
    for(int m=0;m<3;++m) {
        size_t n=0; percurso(&r,m,v,&n);
        assert(n==3);
        for(size_t i=0;i<n;++i) assert(v[i]==e[m][i]);
    }
    size_t vazio=0;percurso(NULL,0,v,&vazio);assert(vazio==0);
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra -Werror -g -fsanitize=address,undefined semana-02.c -o semana-02
./semana-02
```

Resultado esperado: saída vazia e código zero.

## Extensões

Implementar BFS com fila; testar árvore vazia e degenerada; comparar altura e largura.

## Entrega

Código, testes e análise de complexidade; preserve os módulos originais.

## Contrato adicional

A árvore deve ser acíclica; o vetor de saída deve comportar todos os nós e modo deve estar entre 0 e 2.
