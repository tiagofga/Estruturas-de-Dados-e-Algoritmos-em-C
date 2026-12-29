# Aula 01 - C e ambiente de desenvolvimento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [Makefiles](../../Makefiles.md).


## Objetivos de aprendizagem

1. Distinguir pré-processamento, compilação, montagem, ligação e execução.
2. Separar declaração e definição de funções.
3. Especificar limites e pré-condições de vetores.
4. Rastrear e justificar a soma por invariante.
5. Comparar custo temporal e espaço auxiliar.
6. Executar testes e interpretar diagnósticos.

## Encontro teórico 1 - Ambiente C e tradução

| Bloco | Minutos sugeridos | Estratégia |
|---|---:|---|
| Diagnóstico | 10 | Classificar erros |
| Exposição | 30 | Pré-processamento, compilação, montagem e ligação |
| Demonstração | 30 | Gerar objetos e diagnosticar referência indefinida |
| Exercícios | 20 | Classificar diagnósticos e interpretar comandos |
| Síntese | 10 | Explicar produtos de cada etapa |

## Encontro teórico 2 - Interfaces, contratos e análise

| Bloco | Minutos sugeridos | Estratégia |
|---|---:|---|
| Revisão | 10 | Declaração e definição |
| Exposição | 25 | Vetores, limites, contratos e overflow |
| Demonstração | 25 | Rastrear soma e provar invariante |
| Exercícios | 30 | Contar operações e elaborar casos de teste |
| Síntese | 10 | Corretude e complexidade |

Cada encontro tem dois horários; os 100 minutos são uma sugestão para horários de 50 minutos. O [laboratório supervisionado](../laboratorios/semana-01.md) é um terceiro encontro, separado da teoria.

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

## Simulação interativa

<div class="aed-simulator" data-simulator="compile"></div>

Explore os controles e registre a previsão do próximo estado antes de executar a operação. O modelo é didático e não representa endereços físicos nem tempos reais de execução.
