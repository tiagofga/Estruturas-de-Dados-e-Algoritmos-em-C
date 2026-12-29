# Notas de aula 09 — Pilhas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-09.md) · [Notas de aula](../notas-de-aula/semana-09.md) · [Estudo guiado](../estudos-guiados/semana-09.md) · [Laboratório](../laboratorios/semana-09.md) · [Atividades](../atividades/semana-09.md)

Referência: [Pilha](../../Pilha.md) · [Lista temática](../../exercicios/02-pilhas-filas.md).

## Conceitos

A pilha remove o último item inserido. O módulo usa array alocado dinamicamente com capacidade fixa. O exemplo usa pilha local de 64 caracteres e aceita apenas delimitadores (), [] e {}; demais caracteres são ignorados. Exceder a capacidade retorna falha, mesmo que a expressão seja balanceada.

## Ilustração

![Pilha de delimitadores](../../assets/images/pilhas/lifo.svg)

## Pseudocódigo

```text
para cada caractere: se abertura, empilhe
se fechamento: rejeite pilha vazia ou topo incompatível; desempilhe
aceite se pilha vazia
```

## Exemplo em C

```c
int balanceada(const char *s) {
    char p[64]; size_t n = 0;
    if (!s) return 0;
    for (; *s; ++s) {
        char c = *s;
        if (c == '(' || c == '[' || c == '{') {
            if (n == sizeof p) return 0;
            p[n++] = c;
        } else if (c == ')' || c == ']' || c == '}') {
            char a = c == ')' ? '(' : c == ']' ? '[' : '{';
            if (!n || p[--n] != a) return 0;
        }
    }
    return n == 0;
}
```

## Rastreamento

([ ]) sem espaços relevantes: empilha (, empilha [, desempilha [, desempilha (.

## Complexidade

Tempo O(n), espaço auxiliar Θ(1) para limite fixo; versão sem limite fixo usa O(n).
