# Aula 09 - Pilhas

[Percurso AED I](../README.md) · [Aula](../aulas/semana-09.md) · [Notas de aula](../notas-de-aula/semana-09.md) · [Estudo guiado](../estudos-guiados/semana-09.md) · [Laboratório](../laboratorios/semana-09.md) · [Atividades](../atividades/semana-09.md)

Referência: [Pilha](../../Pilha.md) · [Lista temática](../../exercicios/02-pilhas-filas.md).

## Objetivos

Aplicar LIFO e detectar expressões com delimitadores inválidos.

## Sequência sugerida

1. Diagnóstico: Por que uma fila não resolve diretamente o problema?
2. Exposição: A pilha remove o último item inserido. O módulo usa array alocado dinamicamente com capacidade fixa. O exemplo usa pilha local de 64 caracteres e aceita apenas delimitadores (), [] e {}; demais caracteres são ignorados. Exceder a capacidade retorna falha, mesmo que a expressão seja balanceada.
3. Demonstração: ([ ]) sem espaços relevantes: empilha (, empilha [, desempilha [, desempilha (.
4. Prática: Testar capacidade máxima com expressão de 64 pares aninhados.
5. Síntese: Tempo O(n), espaço auxiliar Θ(1) para limite fixo; versão sem limite fixo usa O(n).

## Diagrama

```mermaid
flowchart TD
 A["Ler próximo caractere"] --> B{"Fim da entrada?"}
 B -->|Sim| C{"Pilha vazia?"}
 C -->|Sim| D["Válido"]
 C -->|Não| X["Inválido"]
 B -->|Não| E{"Abertura?"}
 E -->|Sim| F{"Há capacidade?"}
 F -->|Não| X
 F -->|Sim| G["Empilhar"]
 G --> A
 E -->|Não| H{"Fechamento?"}
 H -->|Não| A
 H -->|Sim| I{"Topo corresponde?"}
 I -->|Não| X
 I -->|Sim| J["Desempilhar"]
 J --> A
```

## Ilustração

![Pilha de delimitadores](../../assets/images/pilhas/lifo.svg)

## Organização dos encontros teóricos

| Tempo | Encontro 1: Semântica LIFO e representações | Encontro 2: Contratos, expressões e aplicações |
| --- | --- | --- |
| 10 min | Diagnóstico | Retomada |
| 30 min | Representações e operações | Invariantes e corretude |
| 25 min | Rastreamento | Demonstração em C |
| 25 min | Exercícios | Simulação e casos-limite |
| 10 min | Síntese | Avaliação formativa |

## Simulação interativa

<div class="aed-simulator" data-simulator="stack"></div>

Capacidade didática de quatro elementos. Observe a ordem lógica e os estados de falha.
