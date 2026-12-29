# Notas de aula 06 — Listas sequenciais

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
