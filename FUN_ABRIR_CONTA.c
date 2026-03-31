#include <stdlib.h>
#include <stdio.h>
#include "structs.h"
#include "interface.h"
#include "funcoes_sistema.h"
#define MAX_C_NOME 100 
#include <string.h>


#define A2(x) #x
#define A1(x) A2(x)
int gerar_numero_conta() { // RESPONSÁVEL POR GERAR OS NÚMEROS DE CONTA 
    
    ultimo_numero_conta++; 
    return ultimo_numero_conta; 
    
    
}

void abrir_conta(){
    
    const char ALDEIA_LOBO[] = "00654 - Aldeia Lobo";
    const char ALDEIA_RAPOSA[] = "00789 - Aldeia Raposa";
    const char ALDEIA_COELHO[] = "100234 - Aldeia Coelho";
    
    int AGENCIAS;
    
    CLIENTE novo_cliente; 
    FILE *lista_clientes; 
    
    novo_cliente.SALDO = 0.0;
    
    
    puts ("-- ABERTURA DA CONTA--\n\n");
    
    
   //PARTE RESPONSÁVEL POR PEGAR TODAS AS INFORMAÇÕES
    puts ("DIGITE O NOME COMPLETO:\n");
    fgets(novo_cliente.NOME, sizeof(novo_cliente.NOME), stdin);
    novo_cliente.NOME[strcspn(novo_cliente.NOME, "\n")] = '\0';
  
    puts ("\nDIGITE O CPF:\n");
    fgets(novo_cliente.CPF_CLIENTE, sizeof(novo_cliente.CPF_CLIENTE), stdin);
    novo_cliente.CPF_CLIENTE[strcspn(novo_cliente.CPF_CLIENTE, "\n")] = '\0';
    
   
    puts ("\nDIGITE O ENDEREÇO:\n");
    fgets(novo_cliente.ENDERECO, sizeof(novo_cliente.ENDERECO), stdin);
    novo_cliente.ENDERECO[strcspn(novo_cliente.ENDERECO, "\n")] = '\0';

   
    puts ("\nDIGITE O BAIRRO:\n");
    fgets(novo_cliente.BAIRRO, sizeof(novo_cliente.BAIRRO), stdin);
    novo_cliente.BAIRRO[strcspn(novo_cliente.BAIRRO, "\n")] = '\0';
    
    
    puts ("\nDIGITE A CIDADE:\n");
    fgets(novo_cliente.CIDADE, sizeof(novo_cliente.CIDADE), stdin);
    novo_cliente.CIDADE[strcspn(novo_cliente.CIDADE, "\n")] = '\0';
    
    
    puts ("\nDIGITE NUMERO DA CASA:\n");
    fgets(novo_cliente.NUMERO_DA_CASA, sizeof(novo_cliente.NUMERO_DA_CASA), stdin);
    novo_cliente.NUMERO_DA_CASA[strcspn(novo_cliente.NUMERO_DA_CASA, "\n")] = '\0';
    
    
    puts ("\nDIGITE O ESTADO:\n");
    fgets(novo_cliente.ESTADO, sizeof(novo_cliente.ESTADO), stdin);
    novo_cliente.ESTADO[strcspn(novo_cliente.ESTADO, "\n")] = '\0';

    puts ("\nDIGITE O CEP:\n");
    fgets(novo_cliente.CEP, sizeof(novo_cliente.CEP), stdin);
    novo_cliente.CEP[strcspn(novo_cliente.CEP, "\n")] = '\0';

  
    puts ("\nDIGITE O TELEFONE:\n");
    fgets(novo_cliente.TELEFONE, sizeof(novo_cliente.TELEFONE), stdin);
    novo_cliente.TELEFONE[strcspn(novo_cliente.TELEFONE, "\n")] = '\0';

   
    puts ("\nDIGITE A DATA DE NASCIMENTO:\n");
    fgets(novo_cliente.DATA_DE_NASCIMENTO, sizeof(novo_cliente.DATA_DE_NASCIMENTO), stdin);
    novo_cliente.DATA_DE_NASCIMENTO[strcspn(novo_cliente.DATA_DE_NASCIMENTO, "\n")] = '\0';
    
  
    puts ("\nSELECIONE A AGÊNCIA DE ABERTURA DA CONTA:\n");
    puts ("\n1 -- AGENCIA DA ALDEIA DO LOBO -- 00654 \n");
    puts ("2 -- AGENCIA DA ALDEIA DO RAPOSA -- 00789\n");
    puts ("3 -- AGENCIA DA ALDEIA DO COELHO -- 100234\n");
    scanf ("%d", &AGENCIAS);
    limpar_buffer();
    
    switch (AGENCIAS){
      case 1: 
        strcpy(novo_cliente.AGENCIA, ALDEIA_LOBO);
        break; 
      case 2: 
        strcpy(novo_cliente.AGENCIA, ALDEIA_RAPOSA);
        break; 
      case 3: 
        strcpy(novo_cliente.AGENCIA, ALDEIA_COELHO);
        break; 
      default:
        limpar_terminal();
        puts("Opcao invalida! Cadastro cancelado.");
        pausa(); 
        return; 
    }
    
    
do {
        puts("\nCRIE UMA SENHA DE NO MÁXIMO 12 DIGITOS:");
        fgets(novo_cliente.SENHA, sizeof(novo_cliente.SENHA), stdin);
        novo_cliente.SENHA[strcspn(novo_cliente.SENHA, "\n")] = '\0';

        puts("\nCONFIRME SUA SENHA:");
        fgets(novo_cliente.CONFIRMAR_SENHA, sizeof(novo_cliente.CONFIRMAR_SENHA), stdin);
        novo_cliente.CONFIRMAR_SENHA[strcspn(novo_cliente.CONFIRMAR_SENHA, "\n")] = '\0';

        if (strcmp(novo_cliente.SENHA, novo_cliente.CONFIRMAR_SENHA) != 0) {
            puts("\nAS SENHAS NAO CONFEREM! TENTE NOVAMENTE.\n");
        }

    } while (strcmp(novo_cliente.SENHA, novo_cliente.CONFIRMAR_SENHA) != 0);
    
    novo_cliente.NUMERO_DA_CONTA = gerar_numero_conta(); //USA A FUNÇÃO PRA DEFINIR O NUMERO DA CONTA
    
if (total_clientes >= capacidade_clientes) {
        capacidade_clientes *= 2; 
        if (capacidade_clientes == 0) capacidade_clientes = 10; 

        CLIENTE *novo_ponteiro = (CLIENTE*) realloc(CLIENTES_EM_MEMORIA, capacidade_clientes * sizeof(CLIENTE));
        
        if (novo_ponteiro == NULL) {
            puts("Falha ao expandir a memória para novos clientes!");
            return;
        }
        CLIENTES_EM_MEMORIA = novo_ponteiro;
    }
    
    
    novo_cliente.STATUS = 'A'; 
    CLIENTES_EM_MEMORIA[total_clientes] = novo_cliente;
    total_clientes++;
    
    
    salvar_todos_clientes(); // MESMA FUNÇÃO DO MAIN, SALVA JUSTAMENTE PARA QUE POSSA SER LOGADO DEPOIS SEM SAIR
    

    
    limpar_terminal();
    puts ("\nCONTA ABERTA COM SUCESSO");
    printf("Seu número de conta é: %d\n", novo_cliente.NUMERO_DA_CONTA);
    pausa();
    
}

void listar_contas(void) {

    limpar_terminal();

    if (verificar_senha_ADM() != 1) {
        puts ("SENHA INCORRETA!");
        pausa();
        return; 
    } 
   
    limpar_terminal();
    puts("==================================================");
    puts("        LISTA DE TODAS AS CONTAS CADASTRADAS      ");
    puts("==================================================\n");

    if (total_clientes == 0) {
        puts("Nenhuma conta cadastrada na memória.");
        pausa();
        return;
    }

    printf("%-20s | %-30s | %-10s\n", "NUMERO DA CONTA", "NOME DO CLIENTE", "STATUS");
    puts("---------------------|--------------------------------|-----------");

    
    for (int i = 0; i < total_clientes; i++) {
        printf("%-20d | %-30s | %-10c\n", 
               CLIENTES_EM_MEMORIA[i].NUMERO_DA_CONTA, 
               CLIENTES_EM_MEMORIA[i].NOME, 
               CLIENTES_EM_MEMORIA[i].STATUS);
    }
    
    puts("\n--------------------------------------------------");
    printf("Total de contas encontradas: %d\n", total_clientes);
    puts("==================================================");
    pausa();
}

void pesquisar_por_conta(void) {
    
    limpar_terminal();
    if (verificar_senha_ADM() != 1) {
        puts("SENHA INCORRETA! ACESSO NEGADO.");
        pausa();
        return; 
    } 

    int num_conta_pesquisa;
    CLIENTE cliente_encontrado;

    limpar_terminal();
    puts("--- PESQUISAR CLIENTE POR NÚMERO DE CONTA ---\n");
    
   
    num_conta_pesquisa = scan_numero("Digite o número da conta que deseja pesquisar:");
    
    
    
    cliente_encontrado = buscar_cliente_por_conta(num_conta_pesquisa);
    
 
    if (cliente_encontrado.NUMERO_DA_CONTA != 0) {
        
        
        printf("\n==========================================\n");
        printf("         RESULTADO DA PESQUISA            \n");
        printf("==========================================\n");
        
        printf("\n--- DADOS PESSOAIS ---\n");
        printf("Nome: %s\n", cliente_encontrado.NOME);
        printf("CPF: %s\n", cliente_encontrado.CPF_CLIENTE);
        printf("Telefone: %s\n", cliente_encontrado.TELEFONE);
        printf("Data de Nascimento: %s\n", cliente_encontrado.DATA_DE_NASCIMENTO);
        
        printf("\n--- DADOS BANCÁRIOS ---\n");
        printf("Número da Conta: %d\n", cliente_encontrado.NUMERO_DA_CONTA);
        printf("Agência: %s\n", cliente_encontrado.AGENCIA);
        printf("Status: %c\n", cliente_encontrado.STATUS);
        printf("Saldo Atual: R$ %.2f\n", cliente_encontrado.SALDO);
        
        printf("\n--- ENDEREÇO ---\n");
        printf("Endereço: %s, %s\n", cliente_encontrado.ENDERECO, cliente_encontrado.NUMERO_DA_CASA);
        printf("Bairro: %s\n", cliente_encontrado.BAIRRO);
        printf("Cidade/Estado: %s/%s\n", cliente_encontrado.CIDADE, cliente_encontrado.ESTADO);
        printf("CEP: %s\n", cliente_encontrado.CEP);
        
        printf("==========================================\n");
        
    } else {
        puts("\nERRO: Nenhuma conta encontrada com este número.");
    }
    
    pausa();
}