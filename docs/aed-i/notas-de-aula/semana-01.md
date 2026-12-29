# Notas de aula 01 — C e ambiente de desenvolvimento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [Makefiles](../../Makefiles.md).

## Conceitos

Um arquivo fonte é traduzido em código objeto; o linker resolve símbolos entre objetos. O compilador pode detectar incompatibilidades de tipos, mas não garante correção funcional. Um vetor de n elementos possui índices de 0 a n-1.

## Ilustração

![Fluxo de compilação e ligação](../../assets/images/fundamentos/compilacao.svg)

## Pseudocódigo

```text
s ← 0
para i de 0 até n-1: s ← s + v[i]
retorne s
```

## Exemplo em C

```c
int soma(const int *v, size_t n) {
    int s = 0;
    for (size_t i = 0; i < n; ++i) s += v[i];
    return s;
}
```

O exemplo pressupõe que as somas parciais cabem em int e que v aponta para n elementos quando n > 0.

## Rastreamento

Para [2,3,4], o acumulador assume 0, 2, 5 e 9.

## Complexidade

Tempo Θ(n), espaço auxiliar Θ(1).
