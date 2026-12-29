# Estudo guiado 06 - Listas sequenciais

[Percurso AED I](../README.md) · [Aula](../aulas/semana-06.md) · [Notas de aula](../notas-de-aula/semana-06.md) · [Estudo guiado](../estudos-guiados/semana-06.md) · [Laboratório](../laboratorios/semana-06.md) · [Atividades](../atividades/semana-06.md)

Referência: [Lista](../../Lista.md) · [Lista temática](../../exercicios/01-listas.md).

## Preparação

Leia as notas e a referência. Manter tamanho e capacidade; distinguir deslocamento de realocação.

## Questões orientadoras

1. Por que tamanho não é capacidade?
2. Quantos deslocamentos ocorrem ao remover o primeiro elemento?
3. Por que a inserção no fim pode ser amortizada O(1)?

## Verificação

Responda antes de consultar a síntese: Tamanho conta elementos válidos; capacidade conta posições reservadas. São n−1 deslocamentos. A soma das cópias em expansões geométricas é linear no número de inserções.

## Aplicação

Rastreie manualmente: [10,20,30,40] → remover índice 1 → [10,30,40]; dois deslocamentos. Justifique os custos: Remoção na posição p: Θ(n−p), espaço auxiliar Θ(1). Acesso por índice Θ(1).

## Questões complementares

1. Rastreie inserção de 15 em [10,20,30,40].
2. Prove que deslocar em ordem crescente pode corromper a inserção.
3. Implemente remoção com validação de índice.
4. Conte cópias em nove inserções com capacidade inicial 1.
5. Teste falha de crescimento e preservação do estado.
