# Atividades 01 — C e ambiente de desenvolvimento

[Percurso AED I](../README.md) · [Aula](../aulas/semana-01.md) · [Notas de aula](../notas-de-aula/semana-01.md) · [Estudo guiado](../estudos-guiados/semana-01.md) · [Laboratório](../laboratorios/semana-01.md) · [Atividades](../atividades/semana-01.md)

Referência: [Makefiles](../../Makefiles.md).


Questões 1–3: primeiro encontro. Questões 4–11 e 16–17: segundo encontro. Questões 12–15 e 18: laboratório ou complementação extraclasse, conforme o tempo disponível.

## Questões conceituais

1. Diferencie pré-processamento, compilação, montagem e ligação.
2. Explique declaração e definição.
3. Por que um programa compilável pode estar incorreto?
4. Qual o papel de const na interface de soma?
5. Por que n é necessário?
6. Explique a validade do caso vazio.
7. Diferencie memória total e auxiliar.
8. Por que a soma final representável não garante ausência de overflow intermediário?

## Rastreamento

9. Rastreie [5,-2,0,4] e registre o acumulador antes e depois de cada iteração.
10. Conte adições e testes para n=0,1,10.
11. Identifique a falha de um laço que usa i <= n.

## Implementação

12. Separe soma em cabeçalho e implementação e crie Makefile com all, test e clean.
13. Implemente contagem de ocorrências de uma chave com contrato explícito.
14. Implemente máximo de vetor não vazio; defina como a interface sinaliza vetor vazio.
15. Crie uma variante de soma que detecta overflow antes de adicionar e não modifica o parâmetro de saída em caso de erro.

## Problemas avançados

16. Demonstre a corretude da contagem de ocorrências por invariante.
17. Compare soma iterativa e recursiva quanto a custo, pilha e ordem de associação.
18. Proponha uma matriz de testes para a variante com detecção de overflow, incluindo limites positivos e negativos.

## Orientações de conferência

Na questão 9, o resultado é 7. Na questão 10, as contagens são n e n+1. Na questão 11, v[n] está fora do vetor. Nas implementações, avalie contratos, casos-limite, testes, clareza e complexidade. Consulte os [critérios gerais](../../RoteiroAulas.md#criterios-de-avaliacao).
