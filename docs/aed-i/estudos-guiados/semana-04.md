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

## Questões complementares

1. Especifique pré e pós-condições para incrementar.
2. Demonstre preservação do invariante no limite.
3. Compare duas representações de uma pilha.
4. Explique por que um tipo incompleto impede acesso a campos.
5. Projete testes de caixa-preta para criação, operação e destruição.
