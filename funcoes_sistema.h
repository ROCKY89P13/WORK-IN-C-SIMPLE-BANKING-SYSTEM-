#ifndef FUNCOES_SISTEMA_H
#define FUNCOES_SISTEMA_H
#include "structs.h"

/////////////////////////////////////////////////////////

void abrir_conta(void);
int entrar_conta(void);
int gerar_numero_conta(void);
extern CLIENTE USUARIO_LOGADO; // GLOBAL
void salvar_dados(void);
void depositar(void);
void consultar_saldo(void);
void sacar(void);
void transferir(void);
CLIENTE buscar_cliente_por_conta(int num_conta); // GLOBAL
void consultar_informacoes(void);
void alterar_dados_contato(void);
void encerrar_conta(void);
void listar_contas(void);
int verificar_senha_ADM(void);
extern CLIENTE *CLIENTES_EM_MEMORIA; // GLOBAL
extern int total_clientes;          // GLOBAL
extern int capacidade_clientes;     // GLOBAL 
void carregar_clientes(void);
void salvar_todos_clientes(void);
extern int ultimo_numero_conta;     // GLOBAL
void pesquisar_por_conta(void);
/////////////////////////////////////////////////////////
#endif 