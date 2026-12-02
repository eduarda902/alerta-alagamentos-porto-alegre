# Sistema de alerta de alagamentos — Porto Alegre
Simulação didática em C, com limites fictícios. Não substitui alertas oficiais. A lista de 94 bairros e seus códigos internos foi mantida da versão anterior.

Compile com `gcc -std=c11 -Wall -Wextra alerta.c -o alerta` ou cole o código no OnlineGDB (C, Interactive Console).

Na primeira execução, selecione um bairro e informe chuva em mm e nível em % do limite local. Cada cadastro ou atualização acrescenta uma linha ao `historico.txt` e atualiza `relatorio.txt`. O histórico permite recuperar a última medição de cada bairro na próxima execução. A hora é registrada em UTC (horário de Brasília: UTC-3).

Opção 7: relatório atual. Opção 9: histórico completo. O arquivo de histórico usa campos separados por ponto e vírgula: código, bairro, chuva, nível, data/hora UTC e risco. Preserve esse arquivo para recuperar os dados. No OnlineGDB a persistência depende de o arquivo continuar disponível entre execuções; não foi verificada nessa plataforma.

A pasta exemplos contém dados fictícios de teste, separados dos arquivos ativos para que a primeira execução comece vazia. Foram testados cadastro, alterações de chuva e nível, relatório, histórico e recuperação após reiniciar. Não representa monitoramento real.
