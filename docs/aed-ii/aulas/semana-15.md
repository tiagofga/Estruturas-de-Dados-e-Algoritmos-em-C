# Aula 15 — Integração e revisão

[Percurso AED II](../README.md) · [Aula](../aulas/semana-15.md) · [Notas de aula](../notas-de-aula/semana-15.md) · [Estudo guiado](../estudos-guiados/semana-15.md) · [Laboratório](../laboratorios/semana-15.md) · [Atividades](../atividades/semana-15.md)

[Referência](../../AlgoritmosGrafos.md) · [Exercícios](../../exercicios/05-grafos.md).

## Objetivos

Explicar contratos, rastrear operações e justificar complexidade.

## Sequência sugerida

1. Diagnóstico: Uma AGM garante menor caminho entre qualquer par?
2. Exposição: Caminho mínimo e AGM resolvem objetivos diferentes: deslocamento entre pontos e custo total de conexão. Escolher representação conforme densidade e algoritmos conforme pesos e direção.
3. Demonstração: Rede de três pontos: rota indireta de custo 3 supera ligação direta de custo 5.
4. Prática: Implementar projeto integrador com módulos existentes, testes e relatório.
5. Síntese: Exemplo Floyd O(V³), memória O(V²); projeto deve comparar alternativas e medir custos.

## Diagrama

```mermaid
flowchart TD
 A[Origem] -->|2| B[Intermediário]
 B -->|1| C[Destino]
 A -->|5| C
```

## Ilustração

![Integração e revisão](../../assets/images/grafos/rotas.svg)

[Projeto integrador](../projeto-integrador.md) · [Simulado público](../simulados/revisao.md).
