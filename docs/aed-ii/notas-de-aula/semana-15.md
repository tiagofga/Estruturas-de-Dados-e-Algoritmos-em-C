# Notas de aula 15 — Integração e revisão

[Percurso AED II](../README.md) · [Aula](../aulas/semana-15.md) · [Notas de aula](../notas-de-aula/semana-15.md) · [Estudo guiado](../estudos-guiados/semana-15.md) · [Laboratório](../laboratorios/semana-15.md) · [Atividades](../atividades/semana-15.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Conceitos

Caminho mínimo e AGM resolvem objetivos diferentes: deslocamento entre pontos e custo total de conexão. Escolher representação conforme densidade e algoritmos conforme pesos e direção.

## Ilustração

![Integração e revisão](../../assets/images/grafos/rotas.svg)

## Pseudocódigo

```text
validar grafo; calcular distâncias; comparar custo de conexão; testar casos limite
```

## Exemplo em C

```c
enum { V=3, INF=10000 };
int menor_rota(int g[V][V]){
    int d[V][V];
    for(size_t i=0;i<V;++i)for(size_t j=0;j<V;++j)d[i][j]=i==j?0:g[i][j]?g[i][j]:INF;
    for(size_t k=0;k<V;++k)for(size_t i=0;i<V;++i)for(size_t j=0;j<V;++j)
        if(d[i][k]!=INF&&d[k][j]!=INF&&d[i][k]+d[k][j]<d[i][j])d[i][j]=d[i][k]+d[k][j];
    return d[0][2];
}
```

## Rastreamento

Rede de três pontos: rota indireta de custo 3 supera ligação direta de custo 5.

## Complexidade

Exemplo Floyd O(V³), memória O(V²); projeto deve comparar alternativas e medir custos.

[Projeto integrador](../projeto-integrador.md) · [Simulado público](../simulados/revisao.md).

## Contrato e validação

O exemplo usa zero para ausência de aresta e admite apenas pesos positivos, com somas representáveis em int e distâncias finitas menores que INF. Não detecta ciclos negativos. O laboratório verifica rota indireta, desconexão e ligação direta.
