#include <stdlib.h>
#include <stdio.h>
#include "interface.h"
///////////////////////////////////////////////////////////////////////////////////////
int scan_numero (const char* mensagem){
    int entrada_numeros;
    int entrada_scan_num;
    do{
        puts (mensagem);
        entrada_scan_num = scanf ("%d", &entrada_numeros);
        
        if (entrada_scan_num != 1){
            puts ("ERRO! Digite somente números!");
           
            while (getchar() != '\n'); 
        } else {
          
            while (getchar() != '\n' && getchar() != EOF); 
        }
    } while (entrada_scan_num != 1);
    
    return entrada_numeros;
}
///////////////////////////////////////////////////////////////////////////////////////
void limpar_terminal(void) {
    #ifdef _WIN32
        
        system("cls");
    #else
       
        system("clear");
    #endif
}
///////////////////////////////////////////////////////////////////////////////////////
void menu_principal(void){
    puts ("1 --ABRIR CONTA\n");
    puts ("2 --ENTRAR\n");
    puts ("3 --LISTAR CONTAS (ADMINISTRADOR)\n");
    puts ("4 --PROCURAR POR Nº DE CONTA\n");
    puts  ("5 --SAIR\n");
}
///////////////////////////////////////////////////////////////////////////////////////
void pausa(void) {
    printf("\nPressione Enter para continuar...");
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
///////////////////////////////////////////////////////////////////////////////////////
void limpar_buffer(void){
    
 int c;
    while ((c = getchar()) != '\n' && c != EOF);   
    
    
}
///////////////////////////////////////////////////////////////////////////////////////
void menu_de_entrada(void){
    puts ("1 --DEPOSITAR\n");
    puts ("2 --CONSULTAR SALDO\n");
    puts ("3 --SACAR\n");
    puts ("4 --TRANSFERIR\n");
    puts ("5 --DADOS DA CONTA\n");
    puts ("6 --ALTERAR TELEFONE E/OU AGÊNCIA\n");
    puts ("7 --ENCERRAR CONTA\n");
    puts ("8 --SAIR\n");
}

int verificar_senha_ADM(){
const int SENHA_ADMIN = 9999;
int senha_digitada;

puts ("VOCÊ ESTÁ ACESSANDO UMA FUNÇÃO DE ADMINISTRADOR\n");
senha_digitada = scan_numero ("DIGITE A SENHA");


if (senha_digitada == SENHA_ADMIN) {
        return 1;
    }
    return 0;

}