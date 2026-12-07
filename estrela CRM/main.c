#include <stdio.h>
#include "cliente.h"

int main() {
    char modelo[] = "Olá [Nome],\n\nObrigado pela sua atenção.\n\nAtenciosamente,\nEquipe.";
    carregarClientesDeArquivo("clientes.txt");

    int opcao;
    do {
        printf("\n*****MINI CRM DE CLIENTES - Estrela CRM *****\n");
        printf("1 - Cadastrar cliente\n");
        printf("2 - Listar clientes\n");
        printf("3 - Buscar cliente por ID\n");
        printf("4 - Ver clientes para campanha (>60 dias)\n");
        printf("5 - Gerar e-mail de Template para cliente\n");
        printf("6 - Ver dashboard e funil de vendas\n");
        printf("7 - Ver Agenda de Tarefas\n");
        printf("8 - Relatórios de clientes inativos (>120 dias)\n");
        printf("9 - Registrar interação com clientes\n");
        printf("10 - Listar histórico de interação de cliente\n");
        printf("11 - Adicionar lembrete na agenda\n");
        printf("12 - Sair\n");
        printf("\nEscolha: ");
        scanf("%d", &opcao);
        getchar();

        switch(opcao) {
            case 1:
                cadastrarCliente();
                 salvarClientesEmArquivo("clientes.txt");
                break;

            case 2:
                listarClientes();
                break;

            case 3: {
                int id;
                printf("Digite o ID do cliente: ");
                scanf("%d", &id);
                buscarClientePorId(id);
                break;
            }

            case 4:
                clientesParaCampanha();
                break;

            case 5:
                if (totalClientes > 0) {
                    int id;
                    printf("Digite o ID do cliente para gerar o e-mail: ");
                    scanf("%d", &id);
                    getchar();
                    if (id > 0 && id <= totalClientes) {
                        gerarEmail(modelo, clientes[id - 1].nome);
                    } else {
                        printf("ID inválido. Nenhum cliente encontrado com esse ID.\n");
                    }
                } else {
                    printf("Nenhum cliente cadastrado para gerar e-mail.\n");
                }
                break;

            case 6:
                dashboard();
                break;

            case 7:
                listarAgenda();
                break;

            case 8:
                relatorioInativos();
                break;

            case 9: {
                int id;
                char descricao[200], data[20];
                printf("Digite o ID do cliente: ");
                scanf("%d", &id);
                getchar();
                printf("Descrição da interação: ");
                scanf(" %199[^\n]", descricao);
                printf("Data da interação (dd/mm/aaaa): ");
                scanf(" %19[^\n]", data);
                registrarInteracao(id, descricao, data);
                break;
            }

            case 10: {
                int id;
                printf("Digite ID do cliente para listar histórico de interações: ");
                scanf("%d", &id);
                listarInteracoes(id);
                break;
            }

            case 11: {
                char titulo[100], data[20];
                int id;
                printf("Título do lembrete: ");
                scanf(" %99[^\n]", titulo);
                printf("Data do lembrete (dd/mm/aaaa): ");
                scanf(" %19[^\n]", data);
                printf("Digite o ID do cliente para adicionar o lembrete: ");
                scanf("%d", &id);
                adicionarLembrete(titulo, data, id);
                break;
            }

            case 12:
            salvarClientesEmArquivo("clientes.txt");
                printf("Encerrando programa...\n");
                break;

            default:
                printf("Opção inválida!\n");
        }
    } while(opcao != 12);

    return 0;
}