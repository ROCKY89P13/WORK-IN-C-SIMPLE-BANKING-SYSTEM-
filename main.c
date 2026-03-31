#include <stdlib.h>
#include <stdio.h>
#include "interface.h"
#include "funcoes_sistema.h"

int main (void){
    carregar_clientes(); //CARREGAMENTO UNICO
int opcao_menu_p;
    do{
    limpar_terminal();
    int numero; 
    
    menu_principal();
   opcao_menu_p =  scan_numero("Selecione uma das opções"); 

   switch (opcao_menu_p)
   {
   case 1:
   limpar_terminal();
 
   abrir_conta();
    break;

   case 2: if (entrar_conta() == 1) {

    int opcao_entrada;
    do{
            limpar_terminal();
            puts("\nLOGIN REALIZADO COM SUCESSO!");
            puts("Bem-vindo ao sistema.\n\n");
         
              menu_de_entrada();
              
              opcao_entrada = scan_numero ("Escolha uma das opções abaixo:");
              
              switch (opcao_entrada){
                  
                  case 1: depositar(); break;
                  case 2: consultar_saldo(); break;
                  case 3: sacar(); break;
                  case 4: transferir(); break;
                  case 5: consultar_informacoes(); break;  
                  case 6: alterar_dados_contato(); break;
                  case 7: encerrar_conta(); 
                  return 0;
                  break;
                  case 8: break;
                  default:
                  puts("OPÇÃO INVÁLIDA! DIGITE UMA DAS OPÇÃO ");
                  pausa(); 
                  break;
            }
                  
              } while (opcao_entrada != 8);
        
   }break; 

    case 3: listar_contas(); break;
    case 4: pesquisar_por_conta(); break;
    case 5: break;

   default: break;
   }
    }
    while (opcao_menu_p != 5);

    salvar_todos_clientes(); 
    
  
    if (CLIENTES_EM_MEMORIA != NULL) {
        free(CLIENTES_EM_MEMORIA); // SOMENTE IRÁ SALVAR AS INFORMAÇÕES APÓS O PROGRAMA RODAR POR COMPLEXO
    }

    return 0;
}