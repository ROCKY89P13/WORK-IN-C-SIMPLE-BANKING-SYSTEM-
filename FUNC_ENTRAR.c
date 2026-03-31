#include <stdlib.h>
#include <stdio.h>
#include "structs.h"
#include "interface.h"
#define MAX_C_NOME 100 
#include <string.h>
#include "funcoes_sistema.h"
CLIENTE *CLIENTES_EM_MEMORIA = NULL; 
int total_clientes = 0;
int capacidade_clientes = 0;
int ultimo_numero_conta = 1000000;

CLIENTE USUARIO_LOGADO;


int entrar_conta(void) {
    char cpf_digitado[20];
    char senha_digitada[20];
    
    limpar_terminal();
    puts("===============================");
    puts("        ACESSAR CONTA          ");
    puts("===============================\n");
    puts("DIGITE O CPF:");
    fgets(cpf_digitado, sizeof(cpf_digitado), stdin);
    cpf_digitado[strcspn(cpf_digitado, "\n")] = '\0'; 
    
    puts("DIGITE A SENHA:");
    fgets(senha_digitada, sizeof(senha_digitada), stdin);
    senha_digitada[strcspn(senha_digitada, "\n")] = '\0';
    
    
    for (int i = 0; i < total_clientes; i++) {
        
       
        if (strcmp(CLIENTES_EM_MEMORIA[i].CPF_CLIENTE, cpf_digitado) == 0) { //PRIMEIRA VERIFICAÇÃO DE CONDIÇÕES
            
          
            if (strcmp(CLIENTES_EM_MEMORIA[i].SENHA, senha_digitada) == 0) { //SEGUNDA VERIFICAÇÃO DE CONDIÇÕES
                
               
                if (CLIENTES_EM_MEMORIA[i].STATUS == 'E') {  //VERIFICA SE A CONTA ESTÁ ATIVA
                    
                    int opcao_reabrir;
                    
                    limpar_terminal();
                    puts("\n=============================================");
                    puts(">>> AVISO: ESTA CONTA ESTÁ ENCERRADA! <<<");
                    puts("=============================================");
                    
                    puts("\nDeseja reabrir a conta?");
                    puts("1 - SIM");
                    puts("2 - NAO");
                    
                    opcao_reabrir = scan_numero("Selecione a opção:");
                    
                    if (opcao_reabrir == 1) { 
                        limpar_terminal();
                        puts("--- REABERTURA DE CONTA (ADMIN) ---\n"); // FUNÇÃO DE ADMINISTRADOR SENHA 9999
                        
                        if (verificar_senha_ADM() != 0) {
                            
                           
                            CLIENTES_EM_MEMORIA[i].STATUS = 'A'; 
                            USUARIO_LOGADO = CLIENTES_EM_MEMORIA[i]; 
                            
                            salvar_todos_clientes(); 
                            
                            limpar_terminal();
                            puts("\nSUCESSO: Conta reaberta e login realizado!"); // CASO REABERTA A CONTA, LOGIN É FEITO NORMALMENTE
                            pausa();
                            return 1; 
                            
                        } else {
                            puts("\n>>> SENHA DO ADMINISTRADOR INCORRETA! Reabertura cancelada. <<<");
                            pausa();
                            return 0; 
                        }
                    } else { 
                        puts("\nEntrada cancelada. Conta Encerrada.");
                        pausa();
                        return 0; 
                    }
                } 
                
                
                USUARIO_LOGADO = CLIENTES_EM_MEMORIA[i]; 
                return 1; 
                
            } else {
                puts("\n>>> SENHA INCORRETA! <<<");
                pausa();
                return 0; 
            }
        }
    }

    
    puts("\n>>> CPF NAO ENCONTRADO! <<<");
    pausa();
    return 0;
}


void salvar_dados(void) { //FUNÇÃO RESPONSÁVEL POR SALVAR OS DADOS NO FINAL DE TUDO NO MAIN.C
   
    for (int i = 0; i < total_clientes; i++) {
        
      
        if (strcmp(CLIENTES_EM_MEMORIA[i].CPF_CLIENTE, USUARIO_LOGADO.CPF_CLIENTE) == 0) { // VERIFICA SE ACHA O CPF.
            
            
            CLIENTES_EM_MEMORIA[i] = USUARIO_LOGADO;
            
           
            salvar_todos_clientes();
            
            return; 
        }
    }
    
    puts("\nERRO INTERNO: O cliente logado não foi encontrado na lista em memória para salvar."); //RESULTADO DO RETORNO DIFERENTE DE 0 (NÃO ACHOU)
}

void consultar_saldo(){
    limpar_terminal();
    printf("Saldo atual: R$ %.2f\n", USUARIO_LOGADO.SALDO);
    pausa();
}

void sacar(void) {
    double valor_saque;

    limpar_terminal();
    printf("--- SACAR ---\n");
    printf("Saldo atual: R$ %.2f\n", USUARIO_LOGADO.SALDO);
    
    printf("Digite o valor do saque: R$ ");
    
    if (scanf("%lf", &valor_saque) != 1) {
        puts("Erro na leitura. Digite apenas numeros.");
        limpar_buffer(); 
        pausa();
        return;
    }
    limpar_buffer(); 

    
    if (valor_saque <= 0.0) {
        puts("O valor deve ser positivo.");
        pausa();
        return;
    }
    
    
    if (valor_saque > USUARIO_LOGADO.SALDO) {
        puts("\nSaldo insuficiente para realizar este saque.");
        pausa();
        return;
    }
    
    
    USUARIO_LOGADO.SALDO -= valor_saque; 

   
    salvar_dados(); 

    printf("\nSaque de R$ %.2f realizado com sucesso.\n", valor_saque);
    printf("Novo saldo: R$ %.2f\n", USUARIO_LOGADO.SALDO);
    pausa();
}

CLIENTE buscar_cliente_por_conta(int num_conta) {
   
    for (int i = 0; i < total_clientes; i++) {
        if (CLIENTES_EM_MEMORIA[i].NUMERO_DA_CONTA == num_conta) {
            return CLIENTES_EM_MEMORIA[i]; 
        }
    }

    
    return (CLIENTE){0}; 
}

void transferir(void) {
    int conta_destino;
    double valor_transferencia;
    CLIENTE cliente_destino;

    limpar_terminal();
    printf("--- TRANSFERÊNCIA ---\n");
    printf("Saldo atual: R$ %.2f\n", USUARIO_LOGADO.SALDO);
    
   
    printf("\nDigite o numero da conta de destino: ");
    if (scanf("%d", &conta_destino) != 1) {
        puts("Erro na leitura. Digite apenas numeros.");
        limpar_buffer();
        pausa();
        return;
    }
    limpar_buffer();
    
    
    cliente_destino = buscar_cliente_por_conta(conta_destino);
    
    
    if (cliente_destino.NUMERO_DA_CONTA == 0) {
        puts("\nERRO: Conta de destino nao encontrada.");
        pausa();
        return;
    }
    if (cliente_destino.NUMERO_DA_CONTA == USUARIO_LOGADO.NUMERO_DA_CONTA) {
        puts("\nERRO: Nao e possivel transferir para sua propria conta.");
        pausa();
        return;
    }
    
   
    printf("Digite o valor da transferencia para %s (Conta %d): R$ ", cliente_destino.NOME, cliente_destino.NUMERO_DA_CONTA);
    
    if (scanf("%lf", &valor_transferencia) != 1) {
        puts("Erro na leitura. Digite apenas numeros.");
        limpar_buffer();
        pausa();
        return;
    }
    limpar_buffer();
    
    
    if (valor_transferencia <= 0.0) {
        puts("O valor deve ser positivo.");
        pausa();
        return;
    }
    if (valor_transferencia > USUARIO_LOGADO.SALDO) {
        puts("\nERRO: Saldo insuficiente para realizar esta transferencia.");
        pausa();
        return;
    }
    
  
    USUARIO_LOGADO.SALDO -= valor_transferencia;
    
    
    cliente_destino.SALDO += valor_transferencia;
    
    
    
    
    salvar_dados(); 
    
    
    for (int i = 0; i < total_clientes; i++) {
        if (CLIENTES_EM_MEMORIA[i].NUMERO_DA_CONTA == cliente_destino.NUMERO_DA_CONTA) {
            CLIENTES_EM_MEMORIA[i] = cliente_destino; 
            break;
        }
    }
    
  
    salvar_todos_clientes(); 
    
   

    printf("\nTransferencia de R$ %.2f para %s realizada com sucesso.\n", 
           valor_transferencia, cliente_destino.NOME);
    printf("Novo saldo: R$ %.2f\n", USUARIO_LOGADO.SALDO);
    pausa();
}
void consultar_informacoes(void) {
    
    limpar_terminal();
    printf("==========================================\n");
    printf("         INFORMAÇÕES DA CONTA             \n");
    printf("==========================================\n");
    
    
    printf("\n--- DADOS DA CONTA ---\n");
    printf("Numero da Conta: %d\n", USUARIO_LOGADO.NUMERO_DA_CONTA);
    printf("Agência: %s\n", USUARIO_LOGADO.AGENCIA);
    printf("Saldo Atual: R$ %.2f\n", USUARIO_LOGADO.SALDO);
    
    
    printf("\n--- DADOS PESSOAIS ---\n");
    printf("Nome Completo: %s\n", USUARIO_LOGADO.NOME);
    printf("CPF: %s\n", USUARIO_LOGADO.CPF_CLIENTE);
    printf("Data de Nascimento: %s\n", USUARIO_LOGADO.DATA_DE_NASCIMENTO);
    printf("Telefone: %s\n", USUARIO_LOGADO.TELEFONE);
    
    
    printf("\n--- ENDEREÇO ---\n");
    printf("Endereço: %s\n", USUARIO_LOGADO.ENDERECO);
    printf("Numero da Casa: %s\n", USUARIO_LOGADO.NUMERO_DA_CASA);
    printf("Bairro: %s\n", USUARIO_LOGADO.BAIRRO);
    printf("Cidade: %s\n", USUARIO_LOGADO.CIDADE);
    printf("Estado: %s\n", USUARIO_LOGADO.ESTADO);
   

    printf("==========================================\n");
    
    pausa();
}

void alterar_dados_contato(void) {
    
   
    const char ALDEIA_LOBO[] = "00654 - Aldeia Lobo";
    const char ALDEIA_RAPOSA[] = "00789 - Aldeia Raposa";
    const char ALDEIA_COELHO[] = "100234 - Aldeia Coelho";
    
    int AGENCIAS;
    
    limpar_terminal();
    printf("==========================================\n");
    printf("     ALTERAR TELEFONE E AGÊNCIA             \n");
    printf("==========================================\n");
    
 
    
   
    printf("\nTELEFONE ATUAL: %s\n", USUARIO_LOGADO.TELEFONE);
    puts("DIGITE O NOVO TELEFONE:\n");
    fgets(USUARIO_LOGADO.TELEFONE, sizeof(USUARIO_LOGADO.TELEFONE), stdin);
    USUARIO_LOGADO.TELEFONE[strcspn(USUARIO_LOGADO.TELEFONE, "\n")] = '\0';
    
    
    printf("\nAGÊNCIA ATUAL: %s\n", USUARIO_LOGADO.AGENCIA);
    puts("\nSELECIONE A NOVA AGÊNCIA:\n");
    puts("1 -- AGENCIA DA ALDEIA DO LOBO -- 00654 \n");
    puts("2 -- AGENCIA DA ALDEIA DO RAPOSA -- 00789\n");
    puts("3 -- AGENCIA DA ALDEIA DO COELHO -- 100234\n");
    
   
    AGENCIAS = scan_numero("Escolha a nova agência"); 
    
    
    switch (AGENCIAS){
      case 1: 
        strcpy(USUARIO_LOGADO.AGENCIA, ALDEIA_LOBO);
        break; 
      case 2: 
        strcpy(USUARIO_LOGADO.AGENCIA, ALDEIA_RAPOSA);
        break; 
      case 3: 
        strcpy(USUARIO_LOGADO.AGENCIA, ALDEIA_COELHO);
        break; 
      default:
        
        limpar_terminal();
        printf("Opcao de agência invalida! A agencia permaneceu: %s.\n", USUARIO_LOGADO.AGENCIA);
        pausa();
        return; 
    }
    
    
    salvar_dados();
    
    limpar_terminal();
    puts("\nDADOS DE CONTATO ALTERADOS COM SUCESSO!");
    printf("Novo Telefone: %s\n", USUARIO_LOGADO.TELEFONE);
    printf("Nova Agência: %s\n", USUARIO_LOGADO.AGENCIA);
    pausa();
}
void depositar(void) {
    double valor_deposito;

    limpar_terminal();
    printf("--- DEPOSITAR ---\n");
    printf("Saldo atual: R$ %.2f\n", USUARIO_LOGADO.SALDO);

    printf("Digite o valor do deposito: R$ ");
    
   
    if (scanf("%lf", &valor_deposito) != 1) {
        puts("Erro na leitura. Digite apenas numeros.");
        limpar_buffer(); 
        pausa();
        return;
    }
    limpar_buffer(); 

    
    if (valor_deposito <= 0.0) {
        puts("O valor deve ser positivo.");
        pausa();
        return;
    }
    
  
    USUARIO_LOGADO.SALDO += valor_deposito; 

   
    salvar_dados(); 

    printf("\nDeposito de R$ %.2f realizado com sucesso.\n", valor_deposito);
    printf("Novo saldo: R$ %.2f\n", USUARIO_LOGADO.SALDO);
    pausa();
}
void encerrar_conta(void) {
    int opcao_confirmacao; 
    
    limpar_terminal();
    puts("--- ENCERRAR CONTA ---");
    printf("Saldo atual: R$ %.2f\n", USUARIO_LOGADO.SALDO);

    
    if (USUARIO_LOGADO.SALDO != 0.0) {
        puts("\nERRO: A conta precisa estar com saldo zero (R$ 0.00) para ser encerrada.");
        puts("Por favor, retire ou transfira o saldo restante.");
        pausa();
        return;
    }

    
    puts("\nTem certeza que deseja encerrar a conta?");
    puts("1 - SIM");
    puts("2 - NAO");
    
    
    opcao_confirmacao = scan_numero("Selecione a opção de confirmação:");

    if (opcao_confirmacao == 2) {
        puts("\nOperação de encerramento cancelada.");
        pausa();
        return;
    }
    
    if (opcao_confirmacao != 1) {
     
        puts("\nOpção inválida. Operação de encerramento cancelada.");
        pausa();
        return;
    }
    
    
    
    USUARIO_LOGADO.STATUS = 'E';

  
    salvar_dados(); 

    puts("\nA conta foi marcada como ENCERRADA no sistema.");
    pausa();
}

void carregar_clientes(void) {
   
    FILE *contador_arquivo = fopen("contas.dat", "rb"); 
    if (contador_arquivo != NULL) {
        fread(&ultimo_numero_conta, sizeof(int), 1, contador_arquivo);
        fclose(contador_arquivo);
    }
    
   
    FILE *arquivo = fopen("CONTA.dat", "rb"); 
    CLIENTE temp_cliente;
    
    total_clientes = 0;
    
   
    if (arquivo == NULL) {
        capacidade_clientes = 10; 
        CLIENTES_EM_MEMORIA = (CLIENTE*) malloc(capacidade_clientes * sizeof(CLIENTE));
        if (CLIENTES_EM_MEMORIA == NULL) {
            puts("Falha ao alocar memória inicial para clientes.");
            exit(1); 
        }
        return;
    }

   
    while (fread(&temp_cliente, sizeof(CLIENTE), 1, arquivo) == 1) {
        total_clientes++;
    }
    
   
    capacidade_clientes = total_clientes + 10;
    CLIENTES_EM_MEMORIA = (CLIENTE*) malloc(capacidade_clientes * sizeof(CLIENTE));
    
    if (CLIENTES_EM_MEMORIA == NULL) {
        puts("ERRO FATAL: Falha ao alocar memória para carregar clientes.");
        exit(1);
    }
    
   
    rewind(arquivo); 

    fread(CLIENTES_EM_MEMORIA, sizeof(CLIENTE), total_clientes, arquivo);

    fclose(arquivo);
}
void salvar_todos_clientes(void) {
    
    
    if (CLIENTES_EM_MEMORIA != NULL && total_clientes > 0) {
        
        FILE *arquivo = fopen("CONTA.dat", "wb"); 
        
        if (arquivo == NULL) {
            puts("\nERRO: Nao foi possivel abrir o arquivo CONTA.dat para salvar todos os dados.");
        } else {
           
            fwrite(CLIENTES_EM_MEMORIA, sizeof(CLIENTE), total_clientes, arquivo);
            fclose(arquivo);
        }
    }
   
 
    FILE *contador_arquivo = fopen("contas.dat", "wb"); 
    if (contador_arquivo != NULL) {
        fwrite(&ultimo_numero_conta, sizeof(int), 1, contador_arquivo);
        fclose(contador_arquivo);
    } else {
        puts("\nERRO: Nao foi possivel salvar o contador de contas.");
    }
}