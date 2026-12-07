#ifndef CLIENTE_H
#define CLIENTE_H

/* Limites máximos do sistema */
#define MAX_CLIENTES 100
#define MAX_INTERACOES 500
#define MAX_LEMBRETES 100

typedef struct {
    int id;
    char nome[100];
    char email[100];
    char telefone[20];
    int ativo;
    int vip;
    char ultimaInteracao[20];
} Cliente;

typedef struct {
    int idCliente;
    char descricao[200];
    char data[20];
} Interacao;

typedef struct {
    char titulo[100];
    char data[20];
    int idCliente;
} Lembrete;

extern Cliente clientes[MAX_CLIENTES];
extern int totalClientes;

extern Interacao historico[MAX_INTERACOES];
extern int totalInteracoes;

extern Lembrete agenda[MAX_LEMBRETES];
extern int totalLembretes;

void cadastrarCliente(void);
void listarClientes(void);
void gerarEmail(char *modelo, char *nome);
void registrarInteracao(int idCliente,const char *descricao, const char *data);
void listarInteracoes(int idCliente);
void adicionarLembrete(const char *titulo, const char *data, int idCliente);
void listarAgenda(void);
void buscarClientePorId(int id);
void clientesParaCampanha(void);
void dashboard(void);
void relatorioInativos(void);
void carregarClientesDeArquivo(const char *arquivo);
void salvarClientesEmArquivo(const char *arquivo);
void carregarInteracoesDeArquivo(const char *arquivo);
void salvarInteracoesEmArquivo(const char *arquivo);
void carregarAgendaDeArquivo(const char *arquivo);
void salvarAgendaDeArquivo(const char *arquivo);

#endif