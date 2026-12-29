# Notas de aula 15 - Integração e revisão

[Percurso AED I](../README.md) · [Aula](../aulas/semana-15.md) · [Notas de aula](../notas-de-aula/semana-15.md) · [Estudo guiado](../estudos-guiados/semana-15.md) · [Laboratório](../laboratorios/semana-15.md) · [Atividades](../atividades/semana-15.md)

Referência: [Algoritmos](../../Algoritmos.md) · [Exercícios](../../exercicios/06-busca-ordenacao-complexidade.md).

## Conceitos

Um cadastro com IDs únicos pode usar vetor ordenado para consulta binária e inserção com deslocamento. Uma lista encadeada favorece inserção no início, mas consulta linear. O projeto deve justificar escolha segundo frequência de operações, memória e invariantes.

## Ilustração

![Integração e revisão: sequência de estados](../../assets/images/fundamentos/integracao.svg)

## Pseudocódigo

```text
buscar posição de inserção por limite inferior
rejeitar duplicata ou capacidade esgotada
deslocar sufixo e inserir
consultar por busca binária
```

## Exemplo em C

```c
enum { CAP=8 };
typedef struct { int id[CAP]; size_t n; } Cadastro;
size_t limite(const Cadastro *c,int x) {
    size_t lo=0,hi=c->n;
    while(lo<hi) {
        size_t m=lo+(hi-lo)/2;
        if(c->id[m]<x) lo=m+1; else hi=m;
    }
    return lo;
}
int inserir(Cadastro *c,int x) {
    size_t p=limite(c,x);
    if(c->n==CAP||(p<c->n&&c->id[p]==x)) return 0;
    for(size_t i=c->n;i>p;--i) c->id[i]=c->id[i-1];
    c->id[p]=x; ++c->n; return 1;
}
int consultar(const Cadastro *c,int x) {
    size_t p=limite(c,x);
    return p<c->n&&c->id[p]==x;
}
```

## Rastreamento

Inserir 5,1,3 resulta em [1,3,5]; inserir 3 novamente falha sem alterar o estado.

## Complexidade

Consulta O(log n); inserção O(n) devido a deslocamentos; espaço Θ(capacidade).

## Integração: cadastro de registros

Considere um cadastro de registros com identificador inteiro único e operações de inclusão, consulta, remoção e listagem ordenada. A interface deve distinguir duplicata, ausência, falha de alocação e sucesso. A representação não deve ser exposta ao cliente. O contrato estabelece propriedade dos registros e validade dos ponteiros devolvidos.

Um vetor não ordenado permite inclusão no fim com custo amortizado O(1), mas verificar unicidade exige busca O(n) sem índice adicional. Um vetor ordenado permite consulta O(log n), mas inclusão e remoção podem deslocar Θ(n) elementos. Uma lista linear permite religação constante após localizar a posição, mas localizar por identificador custa O(n).

## Matriz de decisão

| Estrutura | Consulta por chave | Inserção | Remoção por chave |
| --- | --- | --- | --- |
| Vetor não ordenado | O(n) | O(n) com unicidade | O(n) |
| Vetor ordenado | O(log n) | O(n) | O(n) |
| Lista simples | O(n) | O(n) com unicidade | O(n) |

Os limites consideram busca por chave, preservação da unicidade e custo de movimentação ou religação. Não incluem custos internos do alocador. A escolha depende do perfil de operações, não apenas de uma operação isolada.

## Exemplo de carga de trabalho

Para n registros estáticos e q consultas, ordenar inicialmente com Merge Sort e consultar por busca binária custa O(n log n + q log n). Consultar linearmente custa O(qn). Para poucas consultas, a preparação pode não compensar; para muitas consultas, o custo de ordenação pode ser amortizado. Se houver atualizações frequentes, inclua deslocamentos e manutenção da ordem no modelo.

## Corretude integrada

Defina invariantes: tamanho válido, identificadores únicos, propriedade consistente e ordenação quando exigida. A criação estabelece o estado vazio. Cada operação pública preserva os invariantes em sucesso e em falha. A busca deve retornar um registro existente ou indicar ausência; a remoção deve eliminar exatamente a chave solicitada; a listagem não deve perder registros.

## Protocolo experimental

Gere sequências determinísticas de operações com sementes registradas. Execute a mesma sequência nas duas representações. Compare resultados com um modelo simples de referência. Registre comparações, deslocamentos, alocações e tempo separadamente. Use sanitizers para segurança e uma compilação otimizada distinta para desempenho. Teste vazio, duplicatas, ausência, extremos e falha de alocação injetada.

## Síntese de complexidade

| Operação ou algoritmo | Tempo de pior caso | Espaço auxiliar |
| --- | --- | --- |
| Busca linear | Θ(n) | Θ(1) |
| Busca binária iterativa | Θ(log n) | Θ(1) |
| Insertion Sort | Θ(n²) | Θ(1) |
| Merge Sort | Θ(n log n) | Θ(n) |
| Quick Sort com recursão menor | Θ(n²) | O(log n) |
| Push e pop em pilha fixa | Θ(1) | Θ(1) |
| Enqueue e dequeue circular | Θ(1) | Θ(1) |

## Referências complementares

- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.
- KING, K. N. C Programming: A Modern Approach. 2. ed., 2008.
