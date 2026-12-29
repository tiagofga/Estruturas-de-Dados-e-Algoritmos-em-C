# Estudo guiado 04 — TAD e encapsulamento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-04.md) · [Notas de aula](../notas-de-aula/semana-04.md) · [Estudo guiado](../estudos-guiados/semana-04.md) · [Laboratório](../laboratorios/semana-04.md) · [Atividades](../atividades/semana-04.md)

Referência: [TAD](../../TAD.md).

## Preparação

Leia a referência e as notas de aula. Especificar contratos e invariantes; separar representação de interface.

## Questões orientadoras

1. O cliente pode usar sizeof(Contador) com tipo incompleto?
2. Qual a diferença entre contrato e representação?
3. Por que incrementar retorna status?

## Verificação

Registre suas respostas antes de consultar esta síntese: Não. Contrato define comportamento; representação define armazenamento. O status sinaliza ponteiro inválido ou limite.

## Aplicação

Reproduza manualmente: Criar → valor 0; incrementar → valor 1; consultar → 1; destruir → fim da vida útil. Justifique Operações Θ(1), armazenamento Θ(1) por contador.
