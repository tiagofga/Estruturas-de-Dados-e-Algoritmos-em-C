# Tabela Hash — Encadeamento Separado

## Visão geral

Implementação de uma **tabela hash** em C usando **encadeamento separado** para tratamento de colisões. Cada balde da tabela armazena uma lista ligada de pares `(chave, valor)`.

O tipo `TabelaHash` é opaco no header público: o usuário manipula apenas ponteiros para a estrutura, sem acessar diretamente seus campos internos. As chaves e os valores são inteiros, inclusive negativos.

## Operações principais

```c
TabelaHash *tabela_hash_criar(size_t capacidade);
void tabela_hash_destruir(TabelaHash *tabela);
int tabela_hash_inserir(TabelaHash *tabela, int chave, int valor);
int tabela_hash_buscar(const TabelaHash *tabela, int chave, int *valor);
int tabela_hash_remover(TabelaHash *tabela, int chave);
int tabela_hash_contem(const TabelaHash *tabela, int chave);
size_t tabela_hash_tamanho(const TabelaHash *tabela);
size_t tabela_hash_capacidade(const TabelaHash *tabela);
double tabela_hash_fator_carga(const TabelaHash *tabela);
void tabela_hash_imprimir(const TabelaHash *tabela);
const char *tabela_hash_complexidade(void);
```

- `tabela_hash_criar` recebe a capacidade **inicial** de baldes, maior que zero.
- `tabela_hash_inserir` retorna 1 se inseriu uma nova chave ou atualizou uma chave existente; retorna 0 se a tabela for inválida ou se não puder alocar memória. Em caso de falha, chaves, valores, tamanho e capacidade anteriores permanecem inalterados.
- `tabela_hash_buscar` escreve o valor no ponteiro de saída e retorna 1 quando encontra a chave; caso contrário, retorna 0.
- `tabela_hash_remover` retorna 1 quando remove a chave, sem reduzir automaticamente a capacidade.
- `tabela_hash_capacidade` retorna a quantidade atual de baldes (0 para `NULL`).

## Fator de carga e redimensionamento

O fator de carga é a razão **α = n / m**, onde `n` é o número de chaves distintas e `m` a capacidade em baldes. Com encadeamento separado, colisões são possíveis mesmo quando α é menor que 1.

Nesta implementação, antes de inserir uma **nova** chave que faria α ultrapassar 0,75, a capacidade dobra. O limite é calculado como ⌊3m/4⌋ com aritmética inteira, sem multiplicar `m` por 3 diretamente (evitando overflow). Uma atualização de valor não aumenta o número de chaves nem dispara rehash.

| Chaves | Baldes | Fator de carga |
|------:|------:|------:|
| 2 | 4 | 0,50 |
| 3 | 4 | 0,75 |
| 4 | 8 | 0,50 |
| 6 | 8 | 0,75 |
| 7 | 16 | 0,4375 |

### Como ocorre o rehash

1. Alocar o nó da nova chave.
2. Se necessário, validar o dobro da capacidade e alocar um novo vetor de baldes, inicialmente vazio.
3. Percorrer os baldes antigos, recalcular o índice de cada chave para a nova capacidade e religar os nós existentes.
4. Liberar o vetor de baldes antigo, atualizar a capacidade e inserir a nova chave no balde recalculado.

Se a alocação do nó ou dos novos baldes falhar (incluindo overflow), a função retorna 0. O vetor anterior e seus nós não são alterados. Nenhum nó existente é copiado ou alocado novamente durante a redistribuição.

A tabela não encolhe automaticamente após remoções; essa escolha evita oscilações de redimensionamento e simplifica o exemplo, mas pode reter baldes ociosos.

## Exemplo de uso

```c
TabelaHash *tabela = tabela_hash_criar(4U);
if (tabela != NULL) {
    for (int i = 0; i < 4; ++i) {
        if (!tabela_hash_inserir(tabela, i, i * 10)) {
            break; /* tabela ainda válida; inserções anteriores preservadas */
        }
    }
    printf("Baldes: %zu; carga: %.2f\n",
           tabela_hash_capacidade(tabela), tabela_hash_fator_carga(tabela));
    tabela_hash_destruir(tabela);
}
```

Com quatro inserções bem-sucedidas, a saída será `Baldes: 8; carga: 0.50`.

## Complexidade

| Operação | Caso esperado | Pior caso |
|----------|------------|-----------|
| Inserir | O(1) amortizado | O(n) |
| Buscar | O(1) | O(n) |
| Remover | O(1) | O(n) |
| Redimensionar | O(n + m) | O(n + m) |
| Espaço | O(n + m) | O(n + m) |

Os custos esperados supõem uma distribuição adequada das chaves entre os baldes. A busca ou remoção percorre uma cadeia com custo esperado O(1 + α). Mesmo com crescimento automático, muitas chaves podem colidir em um único balde e produzir tempo O(n).

Um rehash individual custa O(n + m): percorre os baldes e religa todos os nós. No momento de crescer, m = O(n + 1). Como a capacidade dobra, a soma dos custos de rehash ao longo de inserções é linear no número de inserções, resultando em custo esperado amortizado O(1) por inserção. A análise não promete O(1) para cada operação individual.

## Prática

Compare esta implementação com uma variante de capacidade fixa: mantenha os mesmos dados e função hash, varie a capacidade inicial, registre α, comprimento máximo de cadeia e tempo. Observe que a capacidade fixa pode apresentar α crescente e degradar o custo esperado. Consulte os [benchmarks](Benchmarks.md) para a comparação entre crescimento automático e capacidade inicial suficiente.

Os testes incluem colisões, várias expansões, chaves extremas, atualização no limite de carga e falhas controladas de `malloc` e `calloc` via GNU ld (`--wrap`).
