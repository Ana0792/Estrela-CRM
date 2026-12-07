#include <stdio.h>
#include <string.h>
#include "cliente.h"

Cliente clientes[MAX_CLIENTES];
int totalClientes = 0;

Interacao historico[MAX_INTERACOES];
int totalInteracoes = 0;

Lembrete agenda[MAX_LEMBRETES];
int totalLembretes = 0;

void cadastrarCliente(void) {

    if (totalClientes >= MAX_CLIENTES) {
        printf("Limite de clientes atingido.\n");
        return;
    }

    Cliente *novo = &clientes[totalClientes];

    novo->id = totalClientes + 1;

    printf("\nNome: ");
    scanf(" %[^\n]", novo->nome);

    printf("E-mail: ");
    scanf(" %[^\n]", novo->email);

    printf("Telefone: ");
    scanf(" %[^\n]", novo->telefone);

    novo->ativo = 1;
    novo->vip = 0;

    totalClientes++;

    printf("\nCliente cadastrado com sucesso!\n");
}

void listarClientes(void) {

    if (totalClientes == 0) {
        printf("\nNenhum cliente cadastrado.\n");
        return;
    }

    printf("\n--- Clientes ---\n");

    Cliente *ptr = clientes;

    for (int i = 0; i < totalClientes; i++, ptr++) {

        printf("\nID: %d\n", ptr->id);
        printf("Nome: %s\n", ptr->nome);
        printf("E-mail: %s\n", ptr->email);
        printf("Telefone: %s\n", ptr->telefone);
        printf("Status: %s\n",
               ptr->ativo ? "Ativo" : "Inativo");
        printf("VIP: %s\n",
               ptr->vip ? "Sim" : "Nao");
    }
}

void gerarEmail(char *modelo, char *nome) {

    char resultado[500];

    char *posicao = strstr(modelo, "[Nome]");

    if (posicao != NULL) {

        int antes = (int)(posicao - modelo);

        strncpy(resultado, modelo, antes);

        resultado[antes] = '\0';

        strcat(resultado, nome);

        strcat(resultado, posicao + 6);

        printf("\n--- E-mail ---\n%s\n", resultado);

    } else {

        printf("\n--- E-mail ---\n%s\n", modelo);
    }
}

void registrarInteracao(int idCliente,
                        const char *descricao,
                        const char *data) {

    if (totalInteracoes >= MAX_INTERACOES) {
        printf("Limite de interacoes atingido.\n");
        return;
    }

    Interacao *nova = &historico[totalInteracoes];

    nova->idCliente = idCliente;

    strcpy(nova->descricao, descricao);
    strcpy(nova->data, data);

    totalInteracoes++;

    printf("Interacao registrada com sucesso!\n");
}

void listarInteracoes(int idCliente) {

    int encontrou = 0;

    printf("\n--- Historico de Interacoes do Cliente ID %d ---\n",
           idCliente);

    Interacao *ptr = historico;

    for (int i = 0; i < totalInteracoes; i++, ptr++) {

        if (ptr->idCliente == idCliente) {

            printf("\nDescricao: %s\n", ptr->descricao);
            printf("Data: %s\n", ptr->data);

            encontrou = 1;
        }
    }

    if (!encontrou) {
        printf("\nNenhuma interacao encontrada para este cliente.\n");
    }
}

void adicionarLembrete(const char *titulo,
                       const char *data,
                       int idCliente) {

    if (totalLembretes >= MAX_LEMBRETES) {
        printf("\nLimite de lembretes atingido.\n");
        return;
    }

    Lembrete *novo = &agenda[totalLembretes];

    strcpy(novo->titulo, titulo);
    strcpy(novo->data, data);

    novo->idCliente = idCliente;

    totalLembretes++;

    printf("\nLembrete adicionado com sucesso!\n");
}

void listarAgenda(void) {

    if (totalLembretes == 0) {
        printf("\nNenhum lembrete cadastrado.\n");
        return;
    }

    printf("\n--- Agenda de tarefas ---\n");

    Lembrete *ptr = agenda;

    for (int i = 0; i < totalLembretes; i++, ptr++) {

        printf("\nTitulo: %s\n", ptr->titulo);
        printf("Data: %s\n", ptr->data);
        printf("ID do Cliente: %d\n", ptr->idCliente);
    }
}

void buscarClientePorId(int id) {

    Cliente *ptr = clientes;

    for (int i = 0; i < totalClientes; i++, ptr++) {

        if (ptr->id == id) {

            printf("\nCliente encontrado!\n");

            printf("ID: %d\n", ptr->id);
            printf("Nome: %s\n", ptr->nome);
            printf("Email: %s\n", ptr->email);
            printf("Telefone: %s\n", ptr->telefone);

            return;
        }
    }

    printf("\nCliente nao encontrado.\n");
}

void clientesParaCampanha(void) {

    printf("\n--- Clientes para campanha (>60 dias sem interação) ---\n");

    Cliente *ptr = clientes;

    for (int i = 0; i < totalClientes; i++, ptr++) {

        printf("ID: %d | Nome: %s\n",
               ptr->id,
               ptr->nome);
    }
}

void dashboard(void) {

    int ativos = 0;
    int inativos = 0;
    int vip = 0;

    Cliente *ptr = clientes;

    for (int i = 0; i < totalClientes; i++, ptr++) {

        if (ptr->ativo)
            ativos++;
        else
            inativos++;

        if (ptr->vip)
            vip++;
    }

    printf("\n+----------------------------------+\n");
    printf("|        DASHBOARD CLIENTES        |\n");
    printf("+----------------------------------+\n");
    printf("| Total de clientes: %-11d |\n",
           totalClientes);
    printf("| Clientes ativos:   %-11d |\n",
           ativos);
    printf("| Clientes VIP:      %-11d |\n",
           vip);
    printf("| Clientes inativos: %-11d |\n",
           inativos);
    printf("+----------------------------------+\n");
}

void relatorioInativos(void) {

    printf("\n--- Relatório de clientes inativos (>120 dias) ---\n");

    Cliente *ptr = clientes;

    for (int i = 0; i < totalClientes; i++, ptr++) {

        printf("ID: %d | Nome: %s\n",
               ptr->id,
               ptr->nome);
    }
}

void salvarClientesEmArquivo(const char *nomeArquivo) {

    FILE *arquivo = fopen(nomeArquivo, "w");

    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo para escrita.\n");
        return;
    }

    Cliente *ptr = clientes;

    for (int i = 0; i < totalClientes; i++, ptr++) {

        fprintf(arquivo,
                "%d;%s;%s;%s;%d;%d\n",
                ptr->id,
                ptr->nome,
                ptr->email,
                ptr->telefone,
                ptr->ativo,
                ptr->vip);
    }

    fclose(arquivo);

    printf("Clientes salvos em %s com sucesso!\n",
           nomeArquivo);
}

void carregarClientesDeArquivo(const char *nomeArquivo) {

    FILE *arquivo = fopen(nomeArquivo, "r");

    if (arquivo == NULL) {

        printf("Arquivo não encontrado. Nenhum cliente carregado.\n");

        return;
    }

    totalClientes = 0;

    while (fscanf(arquivo,
                  "%d;%99[^;];%99[^;];%19[^;];%d;%d\n",
                  &clientes[totalClientes].id,
                  clientes[totalClientes].nome,
                  clientes[totalClientes].email,
                  clientes[totalClientes].telefone,
                  &clientes[totalClientes].ativo,
                  &clientes[totalClientes].vip) == 6) {

        totalClientes++;
    }

    fclose(arquivo);

    printf("Clientes carregados de %s com sucesso!\n",
           nomeArquivo);
}