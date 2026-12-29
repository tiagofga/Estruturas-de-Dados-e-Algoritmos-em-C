# Estudo guiado 02 — Ponteiros e alocação dinâmica

[Percurso AED I](../README.md) · [Aula](../aulas/semana-02.md) · [Notas de aula](../notas-de-aula/semana-02.md) · [Estudo guiado](../estudos-guiados/semana-02.md) · [Laboratório](../laboratorios/semana-02.md) · [Atividades](../atividades/semana-02.md)

Referência: [SegurancaMemoria](../../SegurancaMemoria.md).

## Preparação

Leia a referência e as notas de aula. Distinguir endereço, valor, propriedade e tempo de vida; validar alocação.

## Questões orientadoras

1. Por que testar overflow antes de multiplicar?
2. O que acontece com o ponteiro original se realloc falhar?
3. Zerar um ponteiro invalida seus aliases?

## Verificação

Registre suas respostas antes de consultar esta síntese: A multiplicação pode sofrer wraparound. O bloco original continua válido. Não: aliases ficam pendentes após free.

## Aplicação

Reproduza manualmente: O chamador recebe um bloco, escreve no índice 2 e libera o bloco uma única vez. Justifique Inicialização de n elementos: Θ(n) no modelo usual; armazenamento Θ(n).
