#ifndef STRUCTS_H
#define STRUCTS_H

typedef struct {
    char DATA_DE_NASCIMENTO[12];
    char CPF_CLIENTE[20];
    char TELEFONE[20]; 
    char NUMERO_DA_CASA[10]; 
    char CEP[10];
    char NOME[100];
    char ENDERECO[120];
    char BAIRRO[100];
    char CIDADE[30];
    char ESTADO[5];
    ///////////////////////////////////////////////////////////////////////////////////////////////
        char SENHA[20];
        char CONFIRMAR_SENHA[20];
        int NUMERO_DA_CONTA; 
        char AGENCIA[50];
        double SALDO;
        char STATUS;
} CLIENTE;
#endif