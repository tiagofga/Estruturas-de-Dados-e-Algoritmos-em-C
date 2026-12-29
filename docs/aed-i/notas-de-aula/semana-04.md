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
