# Estudo guiado 01 — C e ambiente de desenvolvimento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [Makefiles](../../Makefiles.md).


Questões 1–2 acompanham o primeiro encontro; questões 3–7 preparam ou consolidam o segundo. A reflexão é retomada após o laboratório.

## Preparação

Leia as notas, identifique as cinco etapas da cadeia de ferramentas e anote dúvidas sobre ponteiros e limites.

## Previsão e investigação

1. Preveja o resultado de compilar main.c sem ligar soma.o.
2. Explique o que muda quando o protótipo não corresponde à definição.
3. Rastreie [3,-1,0,5] antes de executar.
4. Determine se soma(NULL,0) é válida e justifique.
5. Compare sizeof de um vetor local e de um parâmetro ponteiro.
6. Conte adições e testes da condição para n=0,1,8.
7. Formule o invariante e explique inicialização, manutenção e término.

## Verificação orientada

A referência indefinida surge na ligação quando falta a definição necessária. O vetor proposto soma 7. O caso vazio não acessa o ponteiro. A contagem de adições é n e a de testes é n+1. Compare suas justificativas com as notas; não apenas os resultados.

## Reflexão

Registre um erro encontrado, a etapa em que apareceu, a hipótese formulada e a evidência que permitiu corrigi-lo. Explique por que a aprovação de testes não demonstra corretude universal.
