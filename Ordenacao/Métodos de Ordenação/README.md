# Métodos de Ordenação para Vetores

Implementações dos principais algoritmos de ordenação para vetores (`int[]`) em C,
com análise de complexidade de tempo e espaço para cada método.

---

## Algoritmos implementados

| # | Algoritmo | Melhor | Médio | Pior | Espaço extra | Estável |
|---|-----------|--------|-------|------|--------------|---------|
| 1 | Bubble Sort | Ω(n) | O(n²) | O(n²) | O(1) | Sim |
| 2 | Insertion Sort | Ω(n) | O(n²) | O(n²) | O(1) | Sim |
| 3 | Selection Sort | Θ(n²) | Θ(n²) | Θ(n²) | O(1) | Não |
| 4 | Merge Sort | Θ(n log n) | Θ(n log n) | Θ(n log n) | O(n) | Sim |
| 5 | Quick Sort | Θ(n) | O(n log n) | O(n²) | O(log n) | Não |
| 6 | Heap Sort | Θ(n log n) | Θ(n log n) | Θ(n log n) | O(1) | Não |

---

## Explicação dos algoritmos

### 1. Bubble Sort

Percorre o vetor repetidamente comparando pares adjacentes e trocando quando estão fora de ordem.
A cada passagem o maior elemento "borbulha" para o final.
A implementação inclui a otimização de parada antecipada: se nenhuma troca ocorrer, o vetor já está ordenado.

**Custo no vetor:**
- Acessa elementos consecutivos → boa localidade de cache.
- Alto número de trocas no pior caso.

---

### 2. Insertion Sort

Mantém um prefixo ordenado e, a cada passo, insere o próximo elemento na posição correta deslocando os maiores.

**Custo no vetor:**
- Deslocamento de elementos é O(n) por iteração no pior caso.
- Excelente para vetores pequenos ou quase ordenados.
- Usado internamente por Timsort (Python/Java) para subvetores pequenos.

---

### 3. Selection Sort

Seleciona o menor elemento da parte não ordenada e troca com a posição atual.

**Custo no vetor:**
- Sempre O(n²) comparações, independentemente dos dados.
- Apenas O(n) trocas — vantagem quando trocas são custosas.
- Não é estável na forma clássica (a troca pode mudar a ordem relativa de iguais).

---

### 4. Merge Sort

Divide o vetor ao meio recursivamente até subarranjos de tamanho 1, depois intercala (merge) as partes já ordenadas.

**Custo no vetor:**
- Requer O(n) de memória auxiliar: um único buffer alocado antes da recursão e reutilizado.
- Se a alocação falhar, retorna erro pela API segura e não modifica o vetor.
- Garantia de O(n log n) em todos os casos.
- Estável — preserva a ordem relativa de elementos iguais.
- Preferido quando estabilidade é obrigatória ou os dados estão em memória externa.

---

### 5. Quick Sort

Escolhe a mediana dos valores inicial, central e final como pivô, particiona em menores,
iguais e maiores e exclui os iguais do processamento seguinte. O lado menor é ordenado
por recursão; o maior, por iteração.

**Custo no vetor:**
- Opera in-place, sem buffer auxiliar.
- Todos iguais: Θ(n), uma única partição.
- Tempo médio O(n log n); pior caso O(n²), mesmo com mediana de três.
- Espaço de pilha O(log n) no pior caso.

---

### 6. Heap Sort

Constrói um heap máximo no próprio vetor e extrai repetidamente o maior elemento para o final.

**Custo no vetor:**
- In-place: O(1) espaço extra.
- Garantia de O(n log n) sem risco de pior caso O(n²).
- Não é estável.
- Menor localidade de cache que Merge/Quick na prática — acessos ao heap pulam posições.

---

## Estrutura do módulo

```
Métodos de Ordenação/
├── include/
│   └── ordenacao.h      # API pública e enum OrdenacaoMetodo
├── src/
│   ├── ordenacao.c      # implementações dos seis algoritmos
│   └── main.c           # exemplo executável
├── tests/
│   ├── test_ordenacao.c # testes automatizados
│   └── alloc_failure/   # injeção de falha via GNU ld --wrap=malloc
└── Makefile
```

---

## Como usar

```bash
cd "Métodos de Ordenação"
make            # compila o exemplo
make run        # executa o exemplo
make test       # executa os testes
make sanitize   # executa com ASan e UBSan
make debug      # compila com -g -DDEBUG
make release    # compila com -O3
make clean      # remove artefatos
```

---

## Documentação

- [Referência completa em português](../../docs/MetodosOrdenacao.md)
- [English reference](../../docs/en/SortingMethods.md)
- [Complexidade e Big-O](../../docs/Algoritmos.md#notação-de-complexidade-big-o)

---

## API pública (`ordenacao.h`)

```c
/* Seleciona o algoritmo de ordenação */
typedef enum {
    ORDENACAO_BUBBLE    = 0,
    ORDENACAO_INSERTION = 1,
    ORDENACAO_SELECTION = 2,
    ORDENACAO_MERGE     = 3,
    ORDENACAO_QUICK     = 4,
    ORDENACAO_HEAP      = 5
} OrdenacaoMetodo;

/* Status da ordenação */
typedef enum {
    ORDENACAO_SUCESSO = 0,
    ORDENACAO_ERRO_ARGUMENTO,
    ORDENACAO_ERRO_MEMORIA
} OrdenacaoStatus;

/* API recomendada: informa sucesso ou erro */
OrdenacaoStatus ordenacao_ordenar_seguro(int *vetor, size_t n, OrdenacaoMetodo metodo);

/* API legada: preservada, mas descarta o status */
void ordenacao_ordenar(int *vetor, size_t n, OrdenacaoMetodo metodo);

/* Retorna string com notação de complexidade do método */
const char *ordenacao_complexidade(OrdenacaoMetodo metodo);

/* Retorna o nome legível do método */
const char *ordenacao_nome(OrdenacaoMetodo metodo);

/* Imprime o vetor no formato [ a, b, c ] */
void ordenacao_imprimir(const int *vetor, size_t n);
```

---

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

## Quando usar cada algoritmo

| Situação | Recomendado |
|----------|-------------|
| Vetor pequeno (≤ ~20 elementos) | Insertion Sort |
| Vetor quase ordenado | Insertion Sort ou Bubble Sort |
| Necessidade de estabilidade garantida | Merge Sort |
| Melhor desempenho médio, sem restrição de memória | Quick Sort |
| Garantia O(n log n) com O(1) espaço extra | Heap Sort |
| Minimizar número de trocas | Selection Sort |

---

Voltar para o [índice da documentação](../../docs/README.md).
