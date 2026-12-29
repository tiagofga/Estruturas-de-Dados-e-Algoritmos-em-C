# Notas de aula 11 — Ordenação topológica

[Percurso AED II](../README.md) · [Aula](../aulas/semana-11.md) · [Notas de aula](../notas-de-aula/semana-11.md) · [Estudo guiado](../estudos-guiados/semana-11.md) · [Laboratório](../laboratorios/semana-11.md) · [Atividades](../atividades/semana-11.md)

[Referência](../../Grafo.md) · [Exercícios](../../exercicios/05-grafos.md).

## Conceitos

Kahn remove vértices de grau de entrada zero; se menos de V forem removidos, há ciclo. A ordem não é necessariamente única.

## Ilustração

![Ordenação topológica](../../assets/images/grafos/topologica.svg)

## Pseudocódigo

```text
calcular graus de entrada; enfileirar zeros; retirar e decrementar sucessores; verificar total
```

## Exemplo em C

```c
enum { V=4 };
size_t kahn(int g[V][V],size_t ordem[V]){
    size_t grau[V]={0},q[V],a=0,b=0,n=0;
    for(size_t u=0;u<V;++u)for(size_t v=0;v<V;++v)if(g[u][v])++grau[v];
    for(size_t v=0;v<V;++v)if(!grau[v])q[b++]=v;
    while(a<b){size_t u=q[a++];ordem[n++]=u;
        for(size_t v=0;v<V;++v)if(g[u][v]&&!--grau[v])q[b++]=v;}
    return n;
}
```

## Rastreamento

0 precede 1 e 2; ambos precedem 3.

## Complexidade

O(V²) com matriz; O(V+E) com lista; espaço auxiliar O(V).

## Contrato e validação

O teste verifica todas as arestas u→v pela condição pos[u] < pos[v]. O vetor de saída deve comportar V vértices; uma ordem parcial não é uma ordenação topológica completa.
