#include <stdio.h>
#include "structs.h"
#include "produtoFuncoes.h"
#include "clienteFuncoes.h"
#include "compraFuncoes.h"

#define TAM 100

void menuProdutos(int tam, Produto produtos[tam], int *indice_produto) {
    int opcao, indice;
    char id[5];

    do {
        printf("\n--- GESTAO DE PRODUTOS ---\n");
        printf("1 - Inserir produto\n");
        printf("2 - Buscar produto\n");
        printf("3 - Remover produto\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Opcao: ", 0, 3);

        switch (opcao) {
            case 1:
                inserirProduto(tam, produtos, indice_produto);
                break;
            case 2:
                lerTexto("ID do produto: ", id, sizeof(id));
                indice = buscarProduto(tam, produtos, *indice_produto, id);
                if (indice >= 0) exibirProduto(produtos[indice]);
                else printf("Produto nao encontrado ou inativo.\n");
                break;
            case 3:
                lerTexto("ID do produto: ", id, sizeof(id));
                if (removerProduto(tam, produtos, *indice_produto, id))
                    printf("Produto removido (inativado) com sucesso.\n");
                else
                    printf("Produto nao encontrado ou ja inativo.\n");
                break;
        }
    } while (opcao != 0);
}

void menuClientes(int tam, Cliente clientes[tam], int *indice_cliente) {
    int opcao, indice;
    char id[5];

    do {
        printf("\n--- GESTAO DE CLIENTES ---\n");
        printf("1 - Inserir cliente\n");
        printf("2 - Buscar cliente\n");
        printf("3 - Remover cliente\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Opcao: ", 0, 3);

        switch (opcao) {
            case 1:
                inserirCliente(tam, clientes, indice_cliente);
                break;
            case 2:
                lerTexto("ID do cliente: ", id, sizeof(id));
                indice = buscarCliente(tam, clientes, *indice_cliente, id);
                if (indice >= 0) exibirCliente(clientes[indice]);
                else printf("Cliente nao encontrado ou inativo.\n");
                break;
            case 3:
                lerTexto("ID do cliente: ", id, sizeof(id));
                if (removerCliente(tam, clientes, *indice_cliente, id))
                    printf("Cliente removido (inativado) com sucesso.\n");
                else
                    printf("Cliente nao encontrado ou ja inativo.\n");
                break;
        }
    } while (opcao != 0);
}

void menuCompras(int tam, Compra compras[tam], int *indice_compra,
                 Cliente clientes[tam], int indice_cliente,
                 Produto produtos[tam], int indice_produto) {
    int opcao, indice;
    char id[5];

    do {
        printf("\n--- GESTAO DE COMPRAS ---\n");
        printf("1 - Registrar compra\n");
        printf("2 - Buscar compra\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Opcao: ", 0, 2);

        switch (opcao) {
            case 1:
                inserirCompra(tam, compras, indice_compra, clientes, indice_cliente,
                              produtos, indice_produto);
                break;
            case 2:
                lerTexto("ID da compra: ", id, sizeof(id));
                indice = buscarCompra(tam, compras, *indice_compra, id);
                if (indice >= 0) {
                    printf("\nCompra: %s\nCliente: %s\nProduto: %s\n",
                           compras[indice].id, compras[indice].id_cliente,
                           compras[indice].id_produto);
                } else {
                    printf("Compra nao encontrada.\n");
                }
                break;
        }
    } while (opcao != 0);
}

void menuRelatorios(int tam, Produto produtos[tam], int indice_produto,
                    Cliente clientes[tam], int indice_cliente,
                    Compra compras[tam], int indice_compra) {
    int opcao;

    do {
        printf("\n--- RELATORIOS ---\n");
        printf("1 - Produtos por vendas\n");
        printf("2 - Clientes por compras\n");
        printf("3 - Valor total vendido\n");
        printf("0 - Voltar\n");
        opcao = lerInteiro("Opcao: ", 0, 3);

        switch (opcao) {
            case 1:
                relatorioProdutos(tam, produtos, indice_produto, compras, indice_compra);
                break;
            case 2:
                relatorioClientes(tam, clientes, indice_cliente, compras, indice_compra);
                break;
            case 3:
                printf("Valor total vendido: R$ %.2f\n",
                       valorTotal(tam, compras, indice_compra, produtos, indice_produto));
                break;
        }
    } while (opcao != 0);
}

int main(void) {
    int indice_produto = 0;
    int indice_cliente = 0;
    int indice_compra = 0;
    int opcao;
    char id[5];
    int indice;

    Produto produtos[TAM];
    Cliente clientes[TAM];
    Compra compras[TAM];

    do {
        printf("\n========================================\n");
        printf("              GEEK CENTER\n");
        printf("          SISTEMA DE GESTAO\n");
        printf("========================================\n");
        printf("1 - Gestao de produtos\n");
        printf("2 - Gestao de clientes\n");
        printf("3 - Gestao de compras\n");
        printf("4 - Recomendar produto para cliente\n");
        printf("5 - Relatorios\n");
        printf("0 - Encerrar sistema\n");
        opcao = lerInteiro("Escolha uma opcao: ", 0, 5);

        switch (opcao) {
            case 1:
                menuProdutos(TAM, produtos, &indice_produto);
                break;
            case 2:
                menuClientes(TAM, clientes, &indice_cliente);
                break;
            case 3:
                menuCompras(TAM, compras, &indice_compra, clientes, indice_cliente,
                            produtos, indice_produto);
                break;
            case 4:
                lerTexto("ID do cliente: ", id, sizeof(id));
                indice = recomendaProduto(TAM, clientes, id, indice_cliente,
                                          compras, indice_compra, produtos, indice_produto);
                if (indice >= 0) {
                    printf("\nProduto recomendado para o cliente %s:\n", id);
                    exibirProduto(produtos[indice]);
                } else {
                    printf("Nao foi possivel recomendar: cliente sem compras validas "
                           "ou nenhum produto ativo vendido do tipo favorito.\n");
                }
                break;
            case 5:
                menuRelatorios(TAM, produtos, indice_produto, clientes, indice_cliente,
                               compras, indice_compra);
                break;
            case 0:
                printf("Sistema encerrado.\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
