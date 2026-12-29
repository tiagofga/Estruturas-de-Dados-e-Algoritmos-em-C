# Aula 01 — C e ambiente de desenvolvimento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [Makefiles](../../Makefiles.md).

## Objetivos

Distinguir compilação, ligação e execução; utilizar funções, vetores e testes.

## Sequência sugerida

1. Diagnóstico: Qual a diferença entre erro de compilação e erro de ligação?
2. Exposição: Um arquivo fonte é traduzido em código objeto; o linker resolve símbolos entre objetos. O compilador pode detectar incompatibilidades de tipos, mas não garante correção funcional. Um vetor de n elementos possui índices de 0 a n-1.
3. Demonstração: Para [2,3,4], o acumulador assume 0, 2, 5 e 9.
4. Prática: Separar a função em arquivo .c e declaração em .h.
5. Síntese: Tempo Θ(n), espaço auxiliar Θ(1).

## Fluxo de aprendizagem

```mermaid
flowchart TD
 A["Fonte C"] --> B["Compilar unidade"]
 B --> C{"Compilação bem-sucedida?"}
 C -->|Não| D["Corrigir diagnóstico"]
 D --> B
 C -->|Sim| E["Ligar objetos"]
 E --> F["Executar testes"]
```

## Ilustração

![Fluxo de compilação e ligação](../../assets/images/fundamentos/compilacao.svg)
