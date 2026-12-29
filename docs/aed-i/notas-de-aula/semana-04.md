# Notas de aula 04 — TAD e encapsulamento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-04.md) · [Notas de aula](../notas-de-aula/semana-04.md) · [Estudo guiado](../estudos-guiados/semana-04.md) · [Laboratório](../laboratorios/semana-04.md) · [Atividades](../atividades/semana-04.md)

Referência: [TAD](../../TAD.md).

## Conceitos

O TAD define operações e semântica independentemente da representação. Em C, um tipo incompleto no header permite ocultar campos. O módulo controla criação e destruição; o cliente não acessa a representação.

## Ilustração

![Interface e implementação de um TAD](../../assets/images/fundamentos/tad.svg)

## Pseudocódigo

```text
criar: aloque contador com valor 0
incrementar: rejeite NULL ou limite; some 1
consultar: retorne valor de objeto válido
destruir: libere objeto
```

## Exemplo em C

```c
typedef struct Contador Contador;
struct Contador { unsigned valor; };
Contador *criar(void) {
    Contador *c = malloc(sizeof *c);
    if (c) c->valor = 0;
    return c;
}
int incrementar(Contador *c) {
    if (!c || c->valor == UINT_MAX) return 0;
    ++c->valor;
    return 1;
}
unsigned consultar(const Contador *c) { return c->valor; }
void destruir(Contador *c) { free(c); }
```

Consultar exige objeto válido. O exemplo reúne interface e implementação para execução isolada; o laboratório exige separação real.

## Rastreamento

Criar → valor 0; incrementar → valor 1; consultar → 1; destruir → fim da vida útil.

## Complexidade

Operações Θ(1), armazenamento Θ(1) por contador.

## Abstração e especificação

Um tipo abstrato de dados (TAD) é definido pelo conjunto de valores e operações observáveis, independentemente de sua representação. Uma pilha, por exemplo, pode ser implementada por vetor ou lista sem alterar a semântica LIFO. A interface especifica o comportamento; a implementação escolhe a representação.

Um contrato estabelece pré-condições, pós-condições e invariantes. Pré-condições delimitam entradas válidas; pós-condições descrevem resultados e alterações de estado. Invariantes devem valer antes e depois de cada operação pública. Uma falha prevista deve ter semântica explícita, inclusive quanto à preservação do estado.

## Encapsulamento em C

Uma declaração incompleta em um cabeçalho permite ocultar os campos da estrutura:

```c
typedef struct Contador Contador;
Contador *contador_criar(void);
int contador_incrementar(Contador *c);
void contador_destruir(Contador *c);
```

A definição de struct Contador fica no arquivo de implementação. O cliente pode armazenar ponteiros, mas não acessar campos nem calcular sizeof(Contador). A função de criação assume responsabilidade pela inicialização; o cliente recebe a propriedade do objeto e deve destruí-lo conforme o contrato.

## Exemplo resolvido: contador limitado

Suponha um contador com estado inteiro entre zero e INT_MAX. A operação incrementar rejeita o limite superior sem modificar o estado. O teste deve ocorrer antes da soma, pois overflow de inteiro com sinal tem comportamento indefinido.

| Estado anterior | Operação | Estado posterior | Resultado |
| --- | --- | --- | --- |
| 0 | incrementar | 1 | Sucesso |
| 1 | incrementar | 2 | Sucesso |
| INT_MAX | incrementar | INT_MAX | Falha |

A prova de preservação do invariante considera os dois ramos: no sucesso, o valor anterior é menor que INT_MAX e não negativo; na falha, permanece inalterado. A criação estabelece o invariante inicial. Por indução sobre a sequência de operações, todos os estados observáveis são válidos.

## Independência de representação

Dois módulos podem implementar o mesmo contrato usando representações diferentes. Testes de caixa-preta devem verificar operações públicas e não depender dos campos internos. Testes de caixa-branca podem investigar caminhos de execução e invariantes privados. A equivalência observacional exige resultados e efeitos compatíveis para sequências válidas de operações, não igualdade de bytes internos.

A ocultação de campos reduz acoplamento, mas não garante segurança de memória: ponteiros inválidos e violações de propriedade continuam possíveis. Documente quem libera recursos e se aliases são permitidos.

## Referências complementares

- KING, K. N. C Programming: A Modern Approach. 2. ed., 2008.
- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.
- CORMEN, T. H. et al. Introduction to Algorithms. 4. ed., 2022.
