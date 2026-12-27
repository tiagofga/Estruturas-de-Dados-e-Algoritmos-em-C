# Listas Encadeadas

## Lista simplesmente encadeada

A lista simplesmente encadeada armazena nós com um valor e um ponteiro para o próximo nó. No módulo `ListaEncadeada`, o tipo `ListaEncadeada` é opaco no header público: a alocação, os nós e os campos internos ficam privados na implementação.

### Operações principais

```c
ListaEncadeada *lista_encadeada_criar(void);
void lista_encadeada_destruir(ListaEncadeada *lista);
int lista_encadeada_inserir_inicio(ListaEncadeada *lista, int valor);
int lista_encadeada_inserir_fim(ListaEncadeada *lista, int valor);
int lista_encadeada_remover(ListaEncadeada *lista, int valor);
int lista_encadeada_buscar(const ListaEncadeada *lista, int valor);
size_t lista_encadeada_tamanho(const ListaEncadeada *lista);
```

### Complexidade

| Operação | Complexidade |
|----------|-------------|
| Inserir no início | O(1) |
| Inserir no fim | O(n) |
| Buscar | O(n) |
| Remover por valor | O(n) |
| Espaço | O(n) |

## Lista duplamente encadeada

A lista duplamente encadeada armazena nós com ponteiro para o nó anterior e para o próximo nó. Isso permite percorrer a lista nos dois sentidos.

O tipo `ListaDupla` permanece completo para preservar a inicialização pelo chamador e a comparação dos encadeamentos em aula. O cliente deve usar a API, sem escrever nos nós ou copiar a struct por valor. Consulte [os critérios de encapsulamento](./TAD.md). As novas consultas não alteram a representação nem a lista.

### Consultas dos extremos

```c
int lista_dupla_primeiro(const ListaDupla *lista, int *valor);
int lista_dupla_ultimo(const ListaDupla *lista, int *valor);
```

Ambas retornam `1` em sucesso, ou `0` quando a lista é vazia, a lista é `NULL` ou a saída é `NULL`. Em falha, a saída não é alterada. Consultam em O(1), sem remover elementos.

```c
ListaDupla lista;
lista_dupla_criar(&lista);
int primeiro = 0;
if (lista_dupla_inserir_fim(&lista, 42) &&
    lista_dupla_primeiro(&lista, &primeiro)) {
    printf("Primeiro: %d\n", primeiro);
}
lista_dupla_destruir(&lista);
```

### Complexidade

| Operação | Complexidade |
|----------|-------------|
| Inserir no início | O(1) |
| Inserir no fim | O(1) |
| Consultar primeiro/último | O(1) |
| Buscar | O(n) |
| Remover por valor | O(n) |
| Espaço | O(n) |

## Comparação

A lista simples é menor e mais direta. A lista dupla usa mais memória por nó, mas facilita operações próximas ao fim e percursos reversos.
