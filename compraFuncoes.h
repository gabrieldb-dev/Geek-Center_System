#ifndef COMPRA_FUNCOES_H
#define COMPRA_FUNCOES_H

#include <stdio.h>
#include <string.h>
#include "structs.h"
#include "common.h"
#include "produtoFuncoes.h"
#include "clienteFuncoes.h"

int buscarCompra(int tam, Compra compras[tam], int indice_compra, const char *id) {
    int i;
    (void)tam;
    for (i = 0; i < indice_compra; i++) {
        if (strcmp(compras[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int inserirCompra(int tam, Compra compras[tam], int *indice_compra,
                  Cliente clientes[tam], int indice_cliente,
                  Produto produtos[tam], int indice_produto) {
    Compra c;

    if (*indice_compra >= tam) {
        printf("Limite de compras atingido.\n");
        return 0;
    }

    lerTexto("ID da compra (ate 4 caracteres): ", c.id, sizeof(c.id));
    if (buscarCompra(tam, compras, *indice_compra, c.id) >= 0) {
        printf("Ja existe uma compra cadastrada com esse ID.\n");
        return -1;
    }

    lerTexto("ID do cliente: ", c.id_cliente, sizeof(c.id_cliente));
    if (buscarCliente(tam, clientes, indice_cliente, c.id_cliente) < 0) {
        printf("Compra recusada: cliente nao encontrado ou inativo.\n");
        return -1;
    }

    lerTexto("ID do produto: ", c.id_produto, sizeof(c.id_produto));
    if (buscarProduto(tam, produtos, indice_produto, c.id_produto) < 0) {
        printf("Compra recusada: produto nao encontrado ou inativo.\n");
        return -1;
    }

    compras[*indice_compra] = c;
    (*indice_compra)++;
    printf("Compra registrada com sucesso.\n");
    return 1;
}

void relatorioProdutos(int tam, Produto produtos[tam], int indice_produto,
                       Compra compras[tam], int indice_compra) {
    int vendas_por_produto[tam];
    int indices[tam];
    int i, j, aux, posicao;

    for (i = 0; i < indice_produto; i++) {
        vendas_por_produto[i] = 0;
        indices[i] = i;
        for (j = 0; j < indice_compra; j++) {
            if (strcmp(produtos[i].id, compras[j].id_produto) == 0) {
                vendas_por_produto[i]++;
            }
        }
    }

    for (i = 0; i < indice_produto - 1; i++) {
        for (j = 0; j < indice_produto - 1 - i; j++) {
            if (vendas_por_produto[indices[j]] < vendas_por_produto[indices[j + 1]]) {
                aux = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = aux;
            }
        }
    }

    printf("\n=== PRODUTOS POR QUANTIDADE DE VENDAS ===\n");
    if (indice_produto == 0) {
        printf("Nenhum produto cadastrado.\n");
    }

    for (i = 0; i < indice_produto; i++) {
        posicao = indices[i];
        printf("\nID: %s | Nome: %s | Tipo: %s\n",
               produtos[posicao].id, produtos[posicao].nome,
               nomeTipoProduto(produtos[posicao].tipo));
        printf("Vendas: %d | Status: %s\n", vendas_por_produto[posicao],
               produtos[posicao].status == 1 ? "Ativo" : "Inativo");
    }
}

void relatorioClientes(int tam, Cliente clientes[tam], int indice_cliente,
                       Compra compras[tam], int indice_compra) {
    int compras_por_cliente[tam];
    int indices[tam];
    int i, j, aux, posicao;

    for (i = 0; i < indice_cliente; i++) {
        compras_por_cliente[i] = 0;
        indices[i] = i;
        for (j = 0; j < indice_compra; j++) {
            if (strcmp(clientes[i].id, compras[j].id_cliente) == 0) {
                compras_por_cliente[i]++;
            }
        }
    }

    for (i = 0; i < indice_cliente - 1; i++) {
        for (j = 0; j < indice_cliente - 1 - i; j++) {
            if (compras_por_cliente[indices[j]] < compras_por_cliente[indices[j + 1]]) {
                aux = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = aux;
            }
        }
    }

    printf("\n=== CLIENTES POR QUANTIDADE DE COMPRAS ===\n");
    if (indice_cliente == 0) {
        printf("Nenhum cliente cadastrado.\n");
    }

    for (i = 0; i < indice_cliente; i++) {
        posicao = indices[i];
        printf("\nID: %s | Nome: %s\n", clientes[posicao].id, clientes[posicao].nome);
        printf("Compras: %d | Status: %s\n", compras_por_cliente[posicao],
               clientes[posicao].status == 1 ? "Ativo" : "Inativo");
    }
}

/* Soma o preco de cada registro de compra, inclusive produtos hoje inativos. */
float valorTotal(int tam, Compra compras[tam], int indice_compra,
                 Produto produtos[tam], int indice_produto) {
    float total = 0.0f;
    int i, indiceP;

    for (i = 0; i < indice_compra; i++) {
        indiceP = buscarProdutoTodasSituacoes(tam, produtos, indice_produto,
                                              compras[i].id_produto);
        if (indiceP >= 0) {
            total += produtos[indiceP].valor;
        }
    }

    return total;
}

#endif
