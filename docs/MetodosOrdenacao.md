# Métodos de Ordenação — Referência de Complexidade

Este documento é a referência detalhada dos algoritmos de ordenação implementados no módulo
[Métodos de Ordenação](https://github.com/tiagofga/Estruturas-de-Dados-e-Algoritmos-em-C/tree/master/Ordenacao/M%C3%A9todos%20de%20Ordena%C3%A7%C3%A3o).

---

## Notação usada

| Símbolo | Significado |
|---------|-------------|
| n | número de elementos no vetor |
| O(f(n)) | limite assintótico superior (pior caso ou caso médio) |
| Ω(f(n)) | limite assintótico inferior (melhor caso) |
| Θ(f(n)) | limite exato (melhor = pior = médio) |

---

## 1. Bubble Sort

**Ideia:** compara pares adjacentes e troca quando fora de ordem; repete até não haver trocas.

| Caso | Tempo | Condição |
|------|-------|----------|
| Melhor | Ω(n) | vetor já ordenado (otimização de parada) |
| Médio | O(n²) | |
| Pior | O(n²) | vetor em ordem inversa |

- **Espaço extra:** O(1)
- **Estável:** sim
- **Custo em vetor:** acessos sequenciais — excelente localidade de cache, mas alto número de trocas.

---

## 2. Insertion Sort

**Ideia:** mantém prefixo ordenado e insere cada novo elemento no lugar correto deslocando os maiores.

| Caso | Tempo | Condição |
|------|-------|----------|
| Melhor | Ω(n) | vetor já ordenado |
| Médio | O(n²) | |
| Pior | O(n²) | vetor em ordem inversa |

- **Espaço extra:** O(1)
- **Estável:** sim
- **Custo em vetor:** deslocamentos são O(n) por elemento no pior caso; ótimo para n pequeno ou quase-ordenado.

---

## 3. Selection Sort

**Ideia:** encontra o menor elemento da parte não ordenada e o coloca na posição correta.

| Caso | Tempo | Condição |
|------|-------|----------|
| Melhor | Θ(n²) | independente dos dados |
| Médio | Θ(n²) | |
| Pior | Θ(n²) | |

- **Espaço extra:** O(1)
- **Estável:** não (troca pode quebrar ordem relativa de iguais)
- **Custo em vetor:** sempre O(n) trocas — indicado quando trocas são caras e comparações são baratas.

---

## 4. Merge Sort

**Ideia:** divide o vetor ao meio recursivamente; intercala (merge) subvetores já ordenados.

| Caso | Tempo | Condição |
|------|-------|----------|
| Melhor | Θ(n log n) | |
| Médio | Θ(n log n) | |
| Pior | Θ(n log n) | |

- **Espaço extra:** O(n) — um único buffer de n inteiros, alocado antes da recursão e reutilizado em todas as intercalações; pilha O(log n).
- **Estável:** sim, pois em empate a metade esquerda é escolhida primeiro.
- **Custo em vetor:** O(n log n) em toda ordenação concluída com sucesso. Para n > 1, há uma única alocação dinâmica, em vez de duas por intercalação. Se a alocação falhar, nenhuma escrita terá ocorrido no vetor.

### Tratamento de erros na API

A função recomendada é `ordenacao_ordenar_seguro(vetor, n, metodo)`, com retorno do tipo `OrdenacaoStatus`:

| Retorno | Significado |
|---------|-------------|
| `ORDENACAO_SUCESSO` | Vetor ordenado (ou operação vazia/trivial) |
| `ORDENACAO_ERRO_ARGUMENTO` | Método inválido, ponteiro nulo para n > 0 ou tamanho em bytes não representável |
| `ORDENACAO_ERRO_MEMORIA` | Falha de alocação do buffer auxiliar do Merge Sort |

Em caso de erro, o vetor permanece inalterado. `NULL` é permitido com n = 0 e método válido; vetores com zero ou um elemento não exigem alocação. O chamador continua responsável por fornecer um vetor com pelo menos n inteiros acessíveis.

```c
int vetor[] = {5, 2, 4, 2, 1};
OrdenacaoStatus status = ordenacao_ordenar_seguro(
    vetor, sizeof(vetor) / sizeof(vetor[0]), ORDENACAO_MERGE);
if (status != ORDENACAO_SUCESSO) {
    /* tratar o erro; o vetor original permanece intacto */
}
```

A função antiga `ordenacao_ordenar` (`void`) continua disponível por compatibilidade, mas descarta o status; use a nova API em código que precisa detectar falhas.

---

## 5. Quick Sort

**Ideia:** escolhe a mediana dos valores do primeiro, do meio e do último elemento como pivô.
A partição em três vias separa os valores menores, iguais e maiores que o pivô.

Para o intervalo semiaberto `[esq, dir)`, o resultado é:

- `[esq, lt)`: menores que o pivô;
- `[lt, gt)`: iguais ao pivô (já na posição final relativa às demais regiões);
- `[gt, dir)`: maiores que o pivô.

Apenas o lado menor é ordenado recursivamente; o maior é processado por um laço.
Como o lado recursivo tem no máximo metade dos elementos, a pilha tem O(log n)
no pior caso, mesmo se o tempo for quadrático.

| Caso | Tempo | Condição |
|------|-------|----------|
| Melhor | Θ(n) | todos os valores iguais: uma partição |
| Médio | O(n log n) | distribuição usual de entradas |
| Pior | O(n²) | sucessivas partições muito desequilibradas |

- **Espaço extra:** O(log n) no pior caso (pilha de recursão).
- **Estável:** não.
- **Mediana de três:** reduz situações de pivôs ruins, mas não elimina o pior caso.
- **Exercício:** simule a partição de `[3, 1, 3, 2, 3, 4]` e identifique as três regiões.

---

## 6. Heap Sort

**Ideia:** constrói heap máximo no próprio vetor; extrai repetidamente o maior para o final.

| Caso | Tempo | Condição |
|------|-------|----------|
| Melhor | Θ(n log n) | |
| Médio | Θ(n log n) | |
| Pior | Θ(n log n) | |

- **Espaço extra:** O(1) — in-place
- **Estável:** não
- **Custo em vetor:** acessos não sequenciais ao heap reduzem localidade de cache; compensa pela garantia de O(n log n) com O(1) espaço.

---

## Tabela comparativa

| Algoritmo | Melhor | Médio | Pior | Espaço extra | Estável |
|-----------|--------|-------|------|--------------|---------|
| Bubble | Ω(n) | O(n²) | O(n²) | O(1) | Sim |
| Insertion | Ω(n) | O(n²) | O(n²) | O(1) | Sim |
| Selection | Θ(n²) | Θ(n²) | Θ(n²) | O(1) | Não |
| Merge | Θ(n log n) | Θ(n log n) | Θ(n log n) | O(n) | Sim |
| Quick | Θ(n) | O(n log n) | O(n²) | O(log n) | Não |
| Heap | Θ(n log n) | Θ(n log n) | Θ(n log n) | O(1) | Não |

---

## Como escolher

| Situação | Algoritmo recomendado |
|----------|-----------------------|
| Vetor pequeno (≤ ~20 elementos) | Insertion Sort |
| Vetor quase ordenado | Insertion Sort ou Bubble Sort |
| Estabilidade obrigatória | Merge Sort |
| Melhor desempenho médio geral | Quick Sort |
| O(n log n) garantido com O(1) espaço | Heap Sort |
| Minimizar trocas de elementos | Selection Sort |

---

Voltar para o [índice da documentação](./README.md).
