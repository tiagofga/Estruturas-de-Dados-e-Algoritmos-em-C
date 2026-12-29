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
