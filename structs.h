#ifndef STRUCTS_H
#define STRUCTS_H

typedef struct {
    char id[5];
    char nome[30];
    int tipo;
    float valor;
    char descricao[100];
    int status;
} Produto;

typedef struct {
    char id[5];
    char nome[30];
    char endereco[100];
    int status;
} Cliente;

typedef struct {
    char id[5];
    char id_cliente[5];
    char id_produto[5];
} Compra;

#endif
