# Simulado público — AED I

[Percurso AED I](../README.md)

Material de estudo autônomo, sem caráter de avaliação restrita. Resolva antes de consultar as respostas.

## Questões

1. Explique a diferença entre tamanho e capacidade de um vetor dinâmico.
2. Descreva o tratamento de falha de realloc.
3. Determine o custo de dois laços triangulares com n(n−1)/2 iterações.
4. Remova 20 de 10 → 20 → 30 → NULL e indique a ordem das operações.
5. Explique por que uma pilha reconhece delimitadores aninhados.
6. Em fila circular de capacidade 3, insira 10,20,30; remova um; insira 40. Qual a ordem lógica?
7. Qual a pré-condição da busca binária?
8. Compare estabilidade de Insertion e Selection Sort usuais.
9. Explique como Merge Sort pode preservar entrada se alocação falhar.
10. Por que Quick Sort com recursão no menor lado usa pilha O(log n)?

## Respostas comentadas

1. Tamanho é quantidade válida; capacidade é armazenamento reservado.
2. Guardar retorno em temporário; atualizar ponteiro somente em sucesso.
3. Θ(n²) tempo, Θ(1) espaço se apenas contadores.
4. Guardar alvo e sucessor, religar 10 a 30, liberar alvo.
5. LIFO fecha primeiro a abertura mais recente.
6. 20,30,40.
7. Vetor ordenado conforme comparador.
8. Insertion com deslocamento estrito é estável; Selection por troca não garante estabilidade.
9. Alocar buffer antes de qualquer escrita e retornar erro se falhar.
10. Cada chamada recursiva recebe no máximo metade dos elementos; o outro lado é iterativo.
