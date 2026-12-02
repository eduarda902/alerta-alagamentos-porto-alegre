#include <stdio.h>  // Entrada, saida e arquivos.
#include <stdlib.h> // Alocacao e liberacao de memoria.
#include <string.h> // Manipulacao de strings.
#include <time.h> // Data e hora do ambiente de execucao.
#include <errno.h> // Permite distinguir arquivo ausente de erro de abertura.

typedef struct { // Agrupa os dados de uma regiao.
    char data[32]; // Data e hora da ultima medicao.
    int codigo; // Identificador fixo do bairro.
    char nome[80]; // Nome da regiao.
    float chuva; // Chuva acumulada em 24 horas (mm).
    float nivel; // Altura da agua em relacao ao limite local (%).
} Regiao; // Nome do novo tipo.

// Lista de bairros de Porto Alegre (Lei 12.112/2016; nomes sem acentos).
const char bairros[94][80] = {
    "Aberta dos Morros",
    "Agronomia",
    "Anchieta",
    "Arquipelago",
    "Auxiliadora",
    "Azenha",
    "Bela Vista",
    "Belem Novo",
    "Belem Velho",
    "Boa Vista",
    "Boa Vista do Sul",
    "Bom Fim",
    "Bom Jesus",
    "Camaqua",
    "Campo Novo",
    "Cascata",
    "Cavalhada",
    "Centro Historico",
    "Chacara das Pedras",
    "Chapeu do Sol",
    "Cidade Baixa",
    "Coronel Aparicio Borges",
    "Costa e Silva",
    "Cristal",
    "Cristo Redentor",
    "Espirito Santo",
    "Extrema",
    "Farrapos",
    "Farroupilha",
    "Floresta",
    "Gloria",
    "Guaruja",
    "Higienopolis",
    "Hipica",
    "Humaita",
    "Independencia",
    "Ipanema",
    "Jardim Botanico",
    "Jardim Carvalho",
    "Jardim do Salso",
    "Jardim Europa",
    "Jardim Floresta",
    "Jardim Isabel",
    "Jardim Itu",
    "Jardim Leopoldina",
    "Jardim Lindoia",
    "Jardim Sabara",
    "Jardim Sao Pedro",
    "Lageado",
    "Lami",
    "Lomba do Pinheiro",
    "Mario Quintana",
    "Medianeira",
    "Menino Deus",
    "Moinhos de Vento",
    "Montserrat",
    "Morro Santana",
    "Navegantes",
    "Nonoai",
    "Parque Santa Fe",
    "Partenon",
    "Passo da Areia",
    "Passo das Pedras",
    "Pedra Redonda",
    "Petropolis",
    "Pitinga",
    "Ponta Grossa",
    "Praia de Belas",
    "Restinga",
    "Rio Branco",
    "Rubem Berta",
    "Santa Cecilia",
    "Santa Maria Goretti",
    "Santa Rosa de Lima",
    "Santa Tereza",
    "Santana",
    "Santo Antonio",
    "Sao Caetano",
    "Sao Geraldo",
    "Sao Joao",
    "Sao Jose",
    "Sao Sebastiao",
    "Sarandi",
    "Serraria",
    "Setimo Ceu",
    "Teresopolis",
    "Tres Figueiras",
    "Tristeza",
    "Vila Assuncao",
    "Vila Conceicao",
    "Vila Ipiranga",
    "Vila Jardim",
    "Vila Joao Pessoa",
    "Vila Nova"
}; // Vetor com os nomes dos bairros.

void limpar(void) { // Descarta o restante da linha digitada.
    int c; // Guarda cada caractere ou EOF.
    while ((c = getchar()) != '\n' && c != EOF) {} // Le ate o fim da linha.
}

int lerNumero(float *valor, float maximo) { // Recebe o endereco da variavel.
    float x; // Valor temporario.
    char linha[128], extra; // Linha digitada e eventual caractere extra.
    if (!fgets(linha, sizeof linha, stdin)) return 0; // Le a linha inteira.
    if (!strchr(linha, '\n') && !feof(stdin)) { limpar(); return 0; } // Rejeita linha longa.
    for (int i = 0; linha[i] != '\0'; i++) { // Percorre os caracteres.
        if (linha[i] == ',') linha[i] = '.'; // Aceita virgula decimal.
    }
    int ok = sscanf(linha, "%f %c", &x, &extra); // Rejeita texto apos o numero.
    if (ok != 1 || !(x >= 0 && x <= maximo)) return 0; // Rejeita valores invalidos.
    *valor = x; // Altera a variavel original por referencia.
    return 1; // Indica sucesso.
}

// Solicita um numero novamente quando o usuario erra, sem perder o cadastro.
int pedirNumero(float *valor, int tipo) {
    if (tipo == 1) { // Tipo 1 representa chuva.
        puts("Informe a chuva acumulada em 24 horas, em milimetros."); // Exibe uma instrucao ao usuario.
        puts("Exemplo: 45,5 (digite apenas o numero)."); // Exibe uma instrucao ao usuario.
    } else { // Tipo 2 representa nivel da agua.
        puts("Informe o nivel da agua em porcentagem do limite local."); // Exibe uma instrucao ao usuario.
        puts("0 = nivel zero; 50 = metade do limite; 100 = limite de transbordamento."); // Exibe uma instrucao ao usuario.
        puts("Acima de 100 = limite ultrapassado. Exemplo: 60 (sem o sinal %)."); // Exibe uma instrucao ao usuario.
    }
    while (1) { // Repete ate receber um valor valido ou terminar a entrada.
        printf("%s", tipo == 1 ? "Chuva (mm): " : "Nivel da agua (%): "); // Exibe uma instrucao ao usuario.
        if (lerNumero(valor, 10000)) return 1; // Atualiza por referencia.
        if (feof(stdin) || ferror(stdin)) return 0; // Evita repeticao infinita.
        puts("Valor invalido. Digite um numero entre 0 e 10000, sem unidades."); // Exibe uma instrucao ao usuario.
    }
}

const char *risco(Regiao r) { // Classifica uma regiao por regras simuladas.
    if (r.chuva >= 100 || r.nivel >= 90) return "CRITICO"; // Maior faixa.
    if (r.chuva >= 60 || r.nivel >= 75) return "ALTO"; // Segunda faixa.
    if (r.chuva >= 30 || r.nivel >= 50) return "MODERADO"; // Faixa de atencao.
    return "BAIXO"; // Nenhum limite anterior atingido.
}

void orientar(Regiao r) { // Exibe sugestoes didaticas conforme o risco.
    printf("Risco calculado: %s\n", risco(r)); // Mostra classificacao automatica.
    if (r.chuva >= 100 || r.nivel >= 90) puts("Simulacao: consultar alertas oficiais e evitar areas alagadas."); // Exibe uma instrucao ao usuario.
    else if (r.chuva >= 60 || r.nivel >= 75) puts("Simulacao: reforcar o monitoramento e consultar alertas oficiais."); // Exibe uma instrucao ao usuario.
    else if (r.chuva >= 30 || r.nivel >= 50) puts("Simulacao: acompanhar a evolucao da chuva e do nivel da agua."); // Exibe uma instrucao ao usuario.
    else puts("Simulacao: manter o monitoramento. Risco baixo nao garante seguranca."); // Exibe uma instrucao ao usuario.
}

void ajuda(void) { // Explica os campos e as regras do programa.
    puts("\n=== AJUDA ==="); // Exibe uma instrucao ao usuario.
    puts("Selecione um bairro da lista e informe chuva em mm e nivel em % do limite local."); // Exibe uma instrucao ao usuario.
    puts("O nivel percentual = altura medida / altura do limite x 100."); // Exibe uma instrucao ao usuario.
    puts("Exemplo: altura de 60 cm e limite de 100 cm = 60%."); // Exibe uma instrucao ao usuario.
    puts("Risco BAIXO: chuva menor que 30 mm E nivel menor que 50%."); // Exibe uma instrucao ao usuario.
    puts("MODERADO: chuva a partir de 30 mm OU nivel a partir de 50%."); // Exibe uma instrucao ao usuario.
    puts("ALTO: chuva a partir de 60 mm OU nivel a partir de 75%."); // Exibe uma instrucao ao usuario.
    puts("CRITICO: chuva a partir de 100 mm OU nivel a partir de 90%."); // Exibe uma instrucao ao usuario.
    puts("Vale sempre o maior risco. Limites ficticios, nao oficiais."); // Exibe uma instrucao ao usuario.
    puts("Use a opcao 6 para salvar, a 7 para ler o relatorio e a 9 para consultar o historico."); // Exibe uma instrucao ao usuario.
    puts("Os dados sao salvos automaticamente e recuperados se o arquivo estiver disponivel."); // Exibe uma instrucao ao usuario.
}

void mostrar(FILE *saida, Regiao r, int numero) { // Escreve na tela ou em arquivo.
    fprintf(saida, "%d - %s | chuva: %.1f mm | nivel: %.1f%% | risco: %s\n", // Exibe uma instrucao ao usuario.
            numero, r.nome, r.chuva, r.nivel, risco(r)); // Formata os dados e a classificacao.
    fprintf(saida, "    Codigo: %d | Registro (UTC): %s\n", r.codigo, r.data); // Mostra codigo fixo e horario.
}

int lerInteiro(int *valor) { // Le um inteiro por referencia.
    char linha[128], extra; // Guarda a entrada e eventual texto adicional.
    if (!fgets(linha, sizeof linha, stdin)) return EOF; // Detecta fim da entrada.
    if (!strchr(linha, '\n') && !feof(stdin)) { limpar(); return 0; } // Rejeita linha longa.
    return sscanf(linha, "%d %c", valor, &extra) == 1; // Aceita somente um inteiro.
}

int escolher(int total) { // Seleciona uma regiao pelo numero.
    int n; // Numero informado.
    printf("Numero na lista de bairros monitorados (1 a %d): ", total); // Mostra intervalo valido.
    int ok = lerInteiro(&n); // Le a escolha inteira.
    if (ok != 1 || n < 1 || n > total) return -1; // Indica escolha invalida.
    return n - 1; // Converte numero em indice do vetor.
}


void registrarHora(Regiao *r) { // Atualiza o horario da medicao por referencia.
    time_t agora = time(NULL); // Obtem o instante atual do computador.
    struct tm *hora = gmtime(&agora); // Converte para data e hora UTC, sem depender do fuso do servidor.
    if (hora == NULL || strftime(r->data, sizeof r->data, "%Y-%m-%dT%H:%M:%SZ", hora) == 0) // Formata ano, mes, dia e hora.
        strcpy(r->data, "indisponivel"); // Trata falha na obtencao da hora.
}

int salvarRelatorio(Regiao *regioes, int total) { // Gera o resumo das ultimas medicoes.
    FILE *arq = fopen("relatorio.txt", "w"); // Abre para reescrever o resumo.
    if (arq == NULL) return 0; // Indica falha na abertura.
    fprintf(arq, "RELATORIO DE ALAGAMENTOS - PORTO ALEGRE/RS - SIMULACAO DIDATICA\nTotal: %d\n", total); // Cabecalho.
    for (int i = 0; i < total; i++) mostrar(arq, regioes[i], i+1); // Grava os bairros monitorados.
    int erro = ferror(arq); // Verifica erros de escrita.
    return fclose(arq) == 0 && !erro; // Fecha o arquivo e informa sucesso ou falha.
}

int registrarMedicao(Regiao r) { // Acrescenta uma medicao ao historico permanente.
    FILE *arq = fopen("historico.txt", "a"); // Modo a acrescenta sem apagar os registros anteriores.
    if (arq == NULL) return 0; // Indica falha na abertura.
    int ok = fprintf(arq, "%d;%s;%.9g;%.9g;%s;%s\n", r.codigo, r.nome, r.chuva, r.nivel, r.data, risco(r)); // Grava codigo, nome, valores, hora UTC e risco.
    return fclose(arq) == 0 && ok >= 0; // Fecha e verifica a gravacao.
}

int recuperar(Regiao **regioes, int *total) { // Recupera a ultima medicao de cada bairro por referencia.
    FILE *arq = fopen("historico.txt", "r"); // Abre o historico para leitura.
    if (arq == NULL) return errno == ENOENT; // Arquivo ausente significa primeira execucao.
    char linha[256]; // Guarda uma linha do arquivo.
    while (fgets(linha, sizeof linha, arq)) { // Percorre todas as medicoes na ordem em que foram salvas.
        Regiao r; // Guarda os dados temporariamente.
        char classe[20]; // Guarda o texto da classificacao registrada.
        if (sscanf(linha, "%d;%79[^;];%f;%f;%31[^;];%19s", &r.codigo, r.nome, &r.chuva, &r.nivel, r.data, classe) != 6 || r.codigo < 1 || r.codigo > 94 || strcmp(r.nome, bairros[r.codigo-1]) != 0 || !(r.chuva >= 0 && r.chuva <= 10000 && r.nivel >= 0 && r.nivel <= 10000)) { // Valida os campos lidos.
            fclose(arq); // Fecha arquivo invalido.
            return 0; // Impede continuar com dados incompletos.
        }
        int i = 0; // Inicia a busca pelo bairro.
        while (i < *total && (*regioes)[i].codigo != r.codigo) i++; // Procura registro existente.
        if (i == *total) { // Se for um bairro novo, amplia o vetor.
            Regiao *temp = realloc(*regioes, (*total + 1) * sizeof(Regiao)); // Reserva mais uma posicao.
            if (temp == NULL) { fclose(arq); return 0; } // Trata falha de memoria.
            *regioes = temp; // Atualiza o ponteiro original.
            (*total)++; // Incrementa a quantidade de bairros.
        }
        (*regioes)[i] = r; // Mantem a medicao mais recente do bairro.
    }
    int erro = ferror(arq); // Verifica falha de leitura.
    fclose(arq); // Fecha o historico.
    return !erro; // Indica se a recuperacao foi concluida.
}

void salvarAutomatico(Regiao *regioes, int total, int i) { // Registra a alteracao e atualiza o resumo.
    registrarHora(&regioes[i]); // Marca a data e hora da medicao.
    if (!registrarMedicao(regioes[i])) { // Tenta gravar a nova medicao.
        puts("ERRO: medicao nao salva no historico. Dados apenas em memoria."); // Avisa sobre falha.
        return; // Nao anuncia sucesso indevidamente.
    }
    if (salvarRelatorio(regioes, total)) puts("Dados salvos automaticamente!"); // Confirma ambos os arquivos.
    else puts("Historico salvo, mas houve erro ao gerar o relatorio."); // Indica falha parcial.
}

int main(void) { // Inicio do programa.
    Regiao *regioes = NULL; // Vetor dinamico inicialmente vazio.
    int total = 0, opcao = -1; // Quantidade de regioes e escolha do menu.
    printf("========================================\n"); // Separador visual.
    printf("SISTEMA DE ALERTA DE ALAGAMENTOS - PORTO ALEGRE/RS\n"); // Titulo do sistema.
    printf("Seja bem-vindo ao sistema!\n\n"); // Mensagem de boas-vindas.
    printf("Este programa permite monitorar o volume de chuvas e o nivel da agua em diferentes regioes, classificando o risco de alagamentos.\n\n"); // Explica a finalidade.
    printf("COMO UTILIZAR O SISTEMA:\n"); // Titulo das instrucoes.
    printf("1. Selecione um bairro de Porto Alegre na lista.\n"); // Orienta o cadastro.
    printf("2. Informe a chuva acumulada nas ultimas 24 horas, em milimetros (mm).\n"); // Explica a unidade da chuva.
    printf("3. Informe o nivel da agua em porcentagem (%%).\n"); // Explica o nivel.
    printf("4. O sistema calculara automaticamente o risco de alagamento.\n\n"); // Explica a classificacao.
    printf("5. Consulte ou atualize os dados. Cada medicao e salva automaticamente.\n"); // Explica as outras operacoes.
    printf("ATENCAO: Simulacao didatica. Nao substitui os alertas oficiais.\n"); // Esclarece a limitacao.
    printf("========================================\n"); // Encerra a apresentacao.
    if (!recuperar(&regioes, &total)) { // Le os dados de sessoes anteriores.
        puts("Erro ao recuperar historico. Verifique o arquivo antes de continuar."); // Avisa sobre erro.
        free(regioes); // Libera a memoria.
        return 1; // Encerra sem alterar o historico.
    }
    if (total > 0) { // Se houver dados anteriores, abre diretamente o menu.
        printf("%d bairro(s) recuperado(s).\n", total); // Informa a quantidade.
        if (!salvarRelatorio(regioes, total)) puts("Erro ao atualizar relatorio."); // Recria o resumo.
    }
    int primeiroCadastro = (total == 0); // Abre cadastro direto apenas se nao houver bairros.
    do { // Repete ate o usuario escolher sair.
        if (primeiroCadastro) { // Na primeira passagem, nao mostra o menu.
            opcao = 1; // Seleciona o cadastro automaticamente.
            primeiroCadastro = 0; // Nas proximas passagens, mostra o menu normalmente.
        } else { // Exibe o menu apos o primeiro cadastro.
        printf("\n=== MENU PRINCIPAL ===\n"); // Titulo.
        printf("Simulacao didatica - nao emite alertas reais.\n"); // Aviso de seguranca.
        printf("1 - Cadastrar bairro\n2 - Registrar chuva\n3 - Registrar nivel da agua\n"); // Opcoes 1 a 3.
        printf("4 - Avaliar risco\n5 - Listar regioes\n6 - Salvar relatorio\n7 - Ler relatorio salvo\n8 - Ajuda\n9 - Consultar historico\n0 - Sair\n"); // Demais opcoes.
        printf("Opcao (0 a 9): "); // Solicita escolha.
        int leitura = lerInteiro(&opcao); // Le a opcao.
        if (leitura == EOF) break; // Encerra se a entrada terminar.
        if (leitura != 1) { // Verifica erro de leitura.
            puts("Opcao invalida. Digite um numero de 0 a 9."); // Informa erro.
            continue; // Retorna ao menu.
        }
        } // Fim da escolha pelo menu.
        if (opcao == 1) { // Cadastro de nova regiao.
            Regiao nova; // Registro temporario.
            puts("\n=== CADASTRO DE BAIRRO ==="); // Identifica a etapa.
            for (int j = 0; j < 94; j++) { // Percorre os bairros oficiais.
                printf("%02d - %s\n", j + 1, bairros[j]); // Mostra numero e nome.
            }
            int codigo; // Guarda o numero escolhido.
            while (1) { // Repete ate uma escolha valida.
                printf("Digite o numero do bairro (1 a 94; 0 para voltar): "); // Solicita a escolha.
                int ok = lerInteiro(&codigo); // Le o numero por referencia.
                if (ok == EOF) { codigo = 0; break; } // Trata fim da entrada.
                if (ok == 1 && codigo >= 0 && codigo <= 94) break; // Valida intervalo.
                puts("Bairro invalido. Escolha um numero da lista."); // Orienta nova tentativa.
            }
            if (codigo == 0) continue; // Volta ao menu sem cadastrar.
            int existente = -1; // Indica que o bairro ainda nao foi encontrado.
            for (int j = 0; j < total; j++) { // Busca no vetor dinamico.
                if (regioes[j].codigo == codigo) existente = j; // Detecta duplicidade.
            }
            if (existente >= 0) { // Evita cadastrar o mesmo bairro duas vezes.
                puts("Bairro ja monitorado. Use as opcoes 2 ou 3 para atualizar."); // Orienta atualizacao.
                continue; // Retorna ao menu.
            }
            nova.codigo = codigo; // Guarda identificador fixo.
            strcpy(nova.nome, bairros[codigo - 1]); // Copia o nome escolhido do vetor.
            printf("Bairro selecionado: %s\n", nova.nome); // Confirma a escolha.
            if (!pedirNumero(&nova.chuva, 1)) break; // Le chuva com orientacao.
            if (!pedirNumero(&nova.nivel, 2)) break; // Le nivel com orientacao.
            Regiao *temp = realloc(regioes, (total + 1) * sizeof(Regiao)); // Amplia o vetor.
            if (temp == NULL) { puts("Falha de memoria."); continue; } // Preserva vetor anterior se falhar.
            regioes = temp; // Atualiza endereco do vetor.
            nova.data[0] = '\0'; // Inicializa o campo de horario antes de gravar.
            regioes[total] = nova; // Copia o novo registro.
            total++; // Incrementa a quantidade.
            puts("Bairro cadastrado com sucesso!"); // Confirma cadastro.
            orientar(nova); // Mostra risco imediatamente.
            salvarAutomatico(regioes, total, total-1); // Salva o novo cadastro.
        } else if (opcao >= 2 && opcao <= 4) { // Operacoes sobre uma regiao.
            if (total == 0) { puts("Cadastre uma regiao primeiro."); continue; } // Evita vetor vazio.
            for (int i = 0; i < total; i++) printf("%d - %s\n", i+1, regioes[i].nome); // Lista nomes.
            int i = escolher(total); // Obtem indice escolhido.
            if (i < 0) { puts("Regiao invalida."); continue; } // Evita acesso indevido.
            if (opcao == 2) { // Atualiza chuva.
                if (!pedirNumero(&regioes[i].chuva, 1)) break; // Atualiza chuva por referencia.
                puts("Chuva atualizada!"); // Confirma alteracao.
                orientar(regioes[i]); // Recalcula risco.
                salvarAutomatico(regioes, total, i); // Salva a atualizacao.
            } else if (opcao == 3) { // Atualiza nivel.
                if (!pedirNumero(&regioes[i].nivel, 2)) break; // Atualiza nivel por referencia.
                puts("Nivel atualizado!"); // Confirma alteracao.
                orientar(regioes[i]); // Recalcula risco.
                salvarAutomatico(regioes, total, i); // Salva a atualizacao.
            } else { // Consulta risco.
                mostrar(stdout, regioes[i], i+1); // Mostra dados.
                orientar(regioes[i]); // Mostra orientacao.
            }
        } else if (opcao == 5) { // Consulta todas as regioes.
            if (total == 0) puts("Nenhuma regiao cadastrada."); // Informa lista vazia.
            for (int i = 0; i < total; i++) mostrar(stdout, regioes[i], i+1); // Percorre o vetor.
        } else if (opcao == 6) { // Exporta relatorio textual.
            if (total == 0) { puts("Cadastre uma regiao antes de salvar."); continue; } // Evita apagar relatorio com lista vazia.
            if (salvarRelatorio(regioes, total)) puts("Relatorio salvo em relatorio.txt!"); // Atualiza resumo manualmente.
            else puts("Erro ao salvar relatorio."); // Informa falha.
        } else if (opcao == 7 || opcao == 9) { // Consulta relatorio ou historico.
            FILE *arq = fopen(opcao == 7 ? "relatorio.txt" : "historico.txt", "r"); // Seleciona o arquivo para leitura.
            if (arq == NULL) { puts("Nenhum arquivo encontrado."); continue; } // Verifica abertura.
            char linha[256]; // Buffer para cada linha.
            while (fgets(linha, sizeof linha, arq) != NULL) printf("%s", linha); // Le e mostra ate o fim.
            if (ferror(arq)) puts("Erro de leitura."); // Verifica erro de leitura.
            fclose(arq); // Fecha o arquivo.
        } else if (opcao == 8) ajuda(); // Exibe instrucoes.
        else if (opcao != 0) puts("Opcao invalida. Digite um numero de 0 a 9."); // Trata escolhas inexistentes.
    } while (opcao != 0); // Condicao de repeticao.
    free(regioes); // Libera toda a memoria dinamica.
    puts("Programa encerrado."); // Mensagem final.
    return 0; // Indica encerramento normal.
}
