# Notas de aula 06 - Listas sequenciais

[Percurso AED I](../README.md) · [Aula](../aulas/semana-06.md) · [Notas de aula](../notas-de-aula/semana-06.md) · [Estudo guiado](../estudos-guiados/semana-06.md) · [Laboratório](../laboratorios/semana-06.md) · [Atividades](../atividades/semana-06.md)

Referência: [Lista](../../Lista.md) · [Lista temática](../../exercicios/01-listas.md).

## Conceitos

Uma lista sequencial ocupa memória contígua. O módulo Lista dobra a capacidade quando necessário; inserir no fim tem custo amortizado constante, mas uma expansão isolada pode copiar todos os elementos. Inserir ou remover no meio exige deslocamentos. O exemplo usa capacidade fixa para isolar esse custo.

## Ilustração

![Deslocamento após remoção](../../assets/images/listas/sequencial.svg)

## Pseudocódigo

```text
se posição >= tamanho: falha
para i de posição até tamanho-2: dados[i] ← dados[i+1]
tamanho ← tamanho-1
```

## Exemplo em C

```c
int remover(int *v, size_t *n, size_t pos) {
    if (!v || !n || pos >= *n) return 0;
    for (size_t i = pos; i < *n - 1; ++i)
        v[i] = v[i + 1];
    --*n;
    return 1;
}
```

## Rastreamento

[10,20,30,40] → remover índice 1 → [10,30,40]; dois deslocamentos.

## Complexidade

Remoção na posição p: Θ(n−p), espaço auxiliar Θ(1). Acesso por índice Θ(1).

## Representação e contratos

Uma lista sequencial mantém elementos contíguos. O comprimento n representa elementos válidos e a capacidade c representa posições reservadas. O invariante é 0 <= n <= c. Leitura e remoção exigem i < n; inserção admite i = n. Acesso indexado custa Θ(1) no modelo RAM.

## Inserção posicional

```c
/* Pré-condição: i <= *n < capacidade. */
void inserir(int *v, size_t *n, size_t i, int x) {
    for (size_t j = *n; j > i; --j)
        v[j] = v[j - 1];
    v[i] = x;
    ++*n;
}
```

O percurso decrescente evita sobrescrever elementos antes de copiá-los. Na remoção, o percurso crescente desloca sucessores para a esquerda. Inserir em i exige n-i deslocamentos; remover exige n-i-1.

| Entrada | Operação | Saída | Deslocamentos |
| --- | --- | --- | --- |
| [10,20,30,40] | Inserir 15 em 1 | [10,15,20,30,40] | 3 |
| [10,20,30,40] | Remover 1 | [10,30,40] | 2 |

## Crescimento e custo amortizado

Valide overflow antes de dobrar a capacidade e multiplicar pelo tamanho do elemento. Use realloc com ponteiro temporário. Em falha, preserve proprietário, capacidade e comprimento. Após sucesso, não reutilize aliases antigos.

Com capacidades 1,2,4,8,..., o total de elementos copiados durante N inserções é menor que 2N, supondo cópia integral em cada expansão. Somando N escritas, o custo total é O(N), portanto O(1) amortizado por inserção final. Uma expansão isolada pode custar Θ(n). Inserção no início continua exigindo deslocamentos lineares.

## Escolha de representação

Vetores favorecem localidade espacial e acesso aleatório. Listas encadeadas favorecem religação de posições conhecidas. Teste vazio, cheio, índice inválido, início, meio, fim e falha de crescimento.

## Referências complementares

- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.
- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
