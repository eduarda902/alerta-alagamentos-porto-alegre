# Sistema de Alerta de Alagamentos – Porto Alegre/RS

## Sobre o projeto

Este projeto foi desenvolvido para a disciplina de Programação em Funções, utilizando a linguagem C.

A escolha do tema surgiu a partir dos problemas de alagamentos enfrentados em Porto Alegre. A ideia foi desenvolver um programa simples que pudesse simular o monitoramento dessas situações, relacionando os conteúdos aprendidos em aula com um problema real.

## Como funciona?

O programa possui uma lista com 94 bairros de Porto Alegre. O usuário seleciona o bairro que deseja monitorar e informa dois dados:

- Quantidade de chuva acumulada nas últimas 24 horas (mm);
- Nível da água em relação ao limite local (%).

A partir dessas informações, o programa calcula automaticamente o risco de alagamento, classificando-o como baixo, moderado, alto ou crítico.

Também é possível atualizar os dados, consultar os bairros monitorados e acompanhar o histórico das medições. As informações são salvas automaticamente em arquivos de texto, permitindo recuperar os registros anteriores quando esses arquivos estiverem disponíveis.

## Conhecimentos aplicados

Durante o desenvolvimento do programa, foram utilizados alguns dos principais conteúdos trabalhados na disciplina:

- Funções;
- Ponteiros e passagem de parâmetros por referência;
- Estruturas (struct);
- Alocação dinâmica de memória;
- Leitura e escrita de arquivos;
- Estruturas condicionais e de repetição.

## Como executar?

Para testar o programa, basta utilizar o arquivo `alerta.c` em um compilador de linguagem C, como o OnlineGDB.

Na pasta `exemplos`, estão disponíveis alguns arquivos gerados durante os testes do programa.

## Possibilidades futuras

Pensando na área de Engenharia de Controle e Automação, uma possível melhoria seria integrar o programa a sensores de chuva e de nível da água, permitindo que a coleta das informações fosse realizada de forma automática.

Atualmente, os dados são inseridos manualmente e os critérios de classificação são simulados, pois o projeto possui finalidade acadêmica e não substitui os alertas oficiais.
