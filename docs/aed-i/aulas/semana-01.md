# Aula 01 — C e ambiente de desenvolvimento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [Makefiles](../../Makefiles.md).


## Objetivos de aprendizagem

1. Distinguir pré-processamento, compilação, montagem, ligação e execução.
2. Separar declaração e definição de funções.
3. Especificar limites e pré-condições de vetores.
4. Rastrear e justificar a soma por invariante.
5. Comparar custo temporal e espaço auxiliar.
6. Executar testes e interpretar diagnósticos.

## Sequência sugerida

| Bloco | Tempo sugerido | Estratégia |
|---|---:|---|
| Diagnóstico | 10 min | Classificar erros de tradução, ligação e lógica |
| Exposição | 25 min | Cadeia de ferramentas, interfaces e contratos |
| Demonstração | 25 min | Compilar objetos, ligar e rastrear soma |
| Prática | 30 min | Laboratório em duplas, casos-limite |
| Síntese | 10 min | Invariante, custo e questão de saída |

Os tempos são ajustáveis à carga horária real. Use as notas como fundamentação e não como roteiro de leitura integral em sala.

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


## Avaliação formativa

Peça que o estudante explique por que a ausência de soma.o não impede necessariamente a compilação de main.c, e que justifique o limite i < n. Na saída, solicite o invariante do acumulador e a distinção entre espaço de entrada e auxiliar.
