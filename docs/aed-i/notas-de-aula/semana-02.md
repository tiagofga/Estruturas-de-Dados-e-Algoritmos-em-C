# Notas de aula 02 - Ponteiros e alocação dinâmica

[Percurso AED I](../README.md) · [Aula](../aulas/semana-02.md) · [Notas de aula](../notas-de-aula/semana-02.md) · [Estudo guiado](../estudos-guiados/semana-02.md) · [Laboratório](../laboratorios/semana-02.md) · [Atividades](../atividades/semana-02.md)

Referência: [SegurancaMemoria](../../SegurancaMemoria.md).


## 1. Modelo de memória e endereçamento

Um objeto em C ocupa uma região de armazenamento e possui tipo, tamanho, alinhamento e tempo de vida. O endereço identifica sua localização no modelo abstrato da linguagem. Não se deve confundir endereço virtual com endereço físico. Um ponteiro é um objeto cujo valor pode designar outro objeto, uma função ou representar um ponteiro nulo.

Considere:

```c
int x = 10;
int *p = &x;
int *q = p;
*q = 25;
```

A expressão &x obtém o endereço de x; *q designa o objeto apontado. Após a atribuição, x vale 25 e p e q continuam designando o mesmo objeto. Copiar um ponteiro não copia o objeto. Essa situação é denominada aliasing.

| Expressão | Tipo | Significado |
| --- | --- | --- |
| x | int | Valor do objeto |
| &x | int * | Endereço de x |
| p | int * | Valor armazenado no ponteiro |
| *p | int | Objeto designado |
| &p | int ** | Endereço do próprio ponteiro |

Um ponteiro não inicializado não deve ser lido. NULL representa ausência de objeto designado; não pode ser desreferenciado. Para imprimir um endereço de objeto, use printf com %p e conversão para void *.

## 2. Vetores e aritmética de ponteiros

Para int v[4] = {10,20,30,40}, a expressão v geralmente é convertida em ponteiro para v[0]. A expressão v[i] equivale a *(v+i). O deslocamento é medido em elementos, não em bytes. Se sizeof(int) for 4, o deslocamento de dois elementos corresponde a oito bytes.

É permitido formar o ponteiro v+4, imediatamente após o vetor, mas não desreferenciá-lo. A aritmética deve permanecer dentro do mesmo vetor ou nessa posição final. Não se pode inferir que objetos independentes sejam contíguos.

O operador sizeof aplicado ao vetor local fornece o tamanho total; aplicado a um parâmetro declarado int v[] fornece o tamanho do ponteiro ajustado. Portanto, funções que recebem vetores precisam receber também seu comprimento.

### Exemplo resolvido: troca por endereço

```c
void trocar(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}
```

Com x=3 e y=8, trocar(&x,&y) modifica os objetos do chamador. C passa argumentos por valor: os valores copiados neste caso são endereços. O contrato exige dois ponteiros válidos para objetos modificáveis; apontar ambos para o mesmo objeto é permitido.

## 3. Escopo, duração e propriedade

Escopo determina onde um identificador pode ser utilizado; duração de armazenamento determina por quanto tempo o objeto existe. Objetos automáticos locais normalmente deixam de existir ao sair do bloco. Objetos estáticos existem durante a execução. Objetos alocados dinamicamente permanecem vivos até a desalocação.

A pilha e o heap são modelos usuais de implementação, não regiões impostas pelo padrão C. Nunca retorne o endereço de uma variável automática local.

Propriedade é uma convenção de projeto: o proprietário deve garantir a liberação do recurso. Um ponteiro emprestado pode acessar o objeto durante seu tempo de vida, mas não deve liberá-lo sem autorização contratual.

## 4. Alocação dinâmica

| Função | Efeito | Cuidados |
| --- | --- | --- |
| malloc | Reserva bytes | Conteúdo não inicializado |
| calloc | Reserva elementos e zera os bytes | Verificar tamanho e retorno |
| realloc | Altera o tamanho de um bloco | Pode mover o bloco |
| free | Libera um bloco | Não usar novamente o objeto |

Inclua stdlib.h. Use sizeof *p para manter a alocação coerente com o tipo apontado. Em C não é necessário converter o retorno de malloc.

### Exemplo resolvido: validação do tamanho

```c
#include <stdint.h>
#include <stdlib.h>

int *criar(size_t n) {
    if (n == 0 || n > SIZE_MAX / sizeof(int))
        return NULL;
    return calloc(n, sizeof(int));
}
```

O teste anterior à multiplicação impede wraparound de size_t. O contrato rejeita tamanho zero e devolve NULL em caso de falha. Para três inteiros, o bloco possui três elementos inicialmente iguais a zero. O chamador deve verificar o retorno antes de escrever.

## 5. Redimensionamento seguro

```c
int crescer(int **p, size_t n) {
    if (!p || n == 0 || n > SIZE_MAX / sizeof **p)
        return 0;
    int *tmp = realloc(*p, n * sizeof **p);
    if (!tmp) return 0;
    *p = tmp;
    return 1;
}
```

Contrato: p aponta para um ponteiro proprietário inicializado, n é a capacidade desejada e o bloco original é válido para realloc ou nulo. Em falha, o proprietário permanece inalterado. Em sucesso, os primeiros elementos até o menor tamanho são preservados; novos elementos precisam ser inicializados antes da leitura. Aliases antigos não devem ser usados após sucesso, mesmo que o endereço pareça igual.

### Rastreamento

| Operação | Capacidade | Conteúdo conhecido |
| --- | --- | --- |
| calloc(3, sizeof(int)) | 3 | 0, 0, 0 |
| v[2] = 7 | 3 | 0, 0, 7 |
| crescimento para 5 | 5 | 0, 0, 7, ?, ? |
| inicializar novos elementos | 5 | 0, 0, 7, 0, 0 |
| free(v) | 0 | Nenhum objeto acessível |

## 6. Segurança e corretude

Um vazamento ocorre quando um recurso permanece alocado sem possibilidade de liberação. Uso após free, dupla liberação e acesso fora dos limites têm comportamento indefinido. Atribuir NULL ao proprietário após free ajuda a evitar reutilização acidental, mas não corrige aliases.

Invariante de um vetor dinâmico: comprimento <= capacidade; se a capacidade for positiva, existe armazenamento suficiente para os elementos; somente posições inicializadas podem ser lidas. Cada operação deve preservar esse contrato.

AddressSanitizer detecta diversas violações de memória durante execuções instrumentadas. UndefinedBehaviorSanitizer detecta determinadas operações indefinidas. Nenhum deles prova ausência de erros para todas as entradas.

## 7. Análise de custo

Acesso indexado tem custo constante no modelo RAM. Inicializar explicitamente n elementos custa Θ(n). A reserva de memória depende do alocador e do sistema operacional; não se deve atribuir um custo universal a malloc ou calloc. Um redimensionamento que copia n elementos custa Θ(n), enquanto uma expansão no mesmo local pode ser mais barata. O armazenamento solicitado é Θ(n).

Crescer uma posição por vez pode exigir uma soma de custos 1+2+...+n, resultando em Θ(n²) no pior cenário de cópias. Crescimento geométrico reduz a soma de elementos copiados a O(n), fornecendo custo amortizado constante por inserção sob esse modelo. A demonstração será retomada na semana 06.

## 8. Referências

- KING, K. N. C Programming: A Modern Approach. 2. ed., 2008.
- ISO/IEC 9899:2011. Linguagem C, seções 6.2.4, 6.5.6 e 7.22.3.
- WEISS, M. A. Data Structures and Algorithm Analysis in C. 2. ed., 1997.

## Ilustração

![Ponteiro e memória alocada](../../assets/images/fundamentos/ponteiros.svg)

