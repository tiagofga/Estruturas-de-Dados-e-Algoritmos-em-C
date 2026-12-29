# Aula 04 — TAD e encapsulamento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-04.md) · [Notas de aula](../notas-de-aula/semana-04.md) · [Estudo guiado](../estudos-guiados/semana-04.md) · [Laboratório](../laboratorios/semana-04.md) · [Atividades](../atividades/semana-04.md)

Referência: [TAD](../../TAD.md).

## Objetivos

Especificar contratos e invariantes; separar representação de interface.

## Sequência sugerida

1. Diagnóstico: O cliente pode usar sizeof(Contador) com tipo incompleto?
2. Exposição: O TAD define operações e semântica independentemente da representação. Em C, um tipo incompleto no header permite ocultar campos. O módulo controla criação e destruição; o cliente não acessa a representação.
3. Demonstração: Criar → valor 0; incrementar → valor 1; consultar → 1; destruir → fim da vida útil.
4. Prática: Mover typedef e protótipos para contador.h.
5. Síntese: Operações Θ(1), armazenamento Θ(1) por contador.

## Organização dos encontros teóricos

| Tempo | Encontro 1: Abstração, operações e contratos | Encontro 2: Representação opaca, invariantes e testes |
| --- | --- | --- |
| 10 min | Diagnóstico | Retomada |
| 30 min | Exposição conceitual | Formalização |
| 25 min | Exemplo resolvido | Demonstração em C |
| 25 min | Exercícios em pares | Análise de casos-limite |
| 10 min | Síntese | Avaliação formativa |

## Fluxo de aprendizagem

```mermaid
flowchart LR
 A["Cliente"] --> B["Interface pública .h"]
 B --> C["Operações em .c"]
 C --> D["Estado privado"]
 C --> E["Status ou resultado"]
```

## Ilustração

![Interface e implementação de um TAD](../../assets/images/fundamentos/tad.svg)

## Simulação interativa

<div class="aed-simulator" data-simulator="adt"></div>

Explore os controles e registre a previsão do próximo estado antes de executar a operação. O modelo é didático e não representa endereços físicos nem tempos reais de execução.
