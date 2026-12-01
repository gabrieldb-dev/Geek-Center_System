#ifndef CLIENTE_FUNCOES_H
#define CLIENTE_FUNCOES_H

#include <stdio.h>
#include <string.h>
#include "structs.h"
#include "common.h"
#include "produtoFuncoes.h"

/* Busca apenas clientes ativos. */
int buscarCliente(int tam, Cliente clientes[tam], int indice_cliente, const char *id) {
    int i;
    (void)tam;
    for (i = 0; i < indice_cliente; i++) {
        if (clientes[i].status == 1 && strcmp(clientes[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

/* Busca tambem clientes inativos, para impedir reutilizacao de IDs historicos. */
int buscarClienteTodasSituacoes(int tam, Cliente clientes[tam], int indice_cliente, const char *id) {
    int i;
    (void)tam;
    for (i = 0; i < indice_cliente; i++) {
        if (strcmp(clientes[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

void exibirCliente(Cliente cliente) {
    printf("\nID: %s\n", cliente.id);
    printf("Nome: %s\n", cliente.nome);
    printf("Endereco: %s\n", cliente.endereco);
    printf("Status: %s\n", cliente.status == 1 ? "Ativo" : "Inativo");
}

int inserirCliente(int tam, Cliente clientes[tam], int *indice_cliente) {
    Cliente c;

    if (*indice_cliente >= tam) {
        printf("Limite de clientes atingido.\n");
        return 0;
    }

    lerTexto("ID (ate 4 caracteres): ", c.id, sizeof(c.id));
    if (buscarClienteTodasSituacoes(tam, clientes, *indice_cliente, c.id) >= 0) {
        printf("Ja existe um cliente cadastrado com esse ID.\n");
        return -1;
    }

    lerTexto("Nome: ", c.nome, sizeof(c.nome));
    lerTexto("Endereco: ", c.endereco, sizeof(c.endereco));
    c.status = 1;

    clientes[*indice_cliente] = c;
    (*indice_cliente)++;
    printf("Cliente cadastrado com sucesso.\n");
    return 1;
}

int removerCliente(int tam, Cliente clientes[tam], int indice_cliente, const char *id) {
    int indice = buscarCliente(tam, clientes, indice_cliente, id);

    if (indice < 0) {
        return 0;
    }

    clientes[indice].status = 0;
    return 1;
}

/* Retorna o tipo mais comprado pelo cliente; em empate, fica com o menor codigo. */
int tipoMaisComprado(int tam, Cliente clientes[tam], const char *id,
                     int indice_cliente, Compra compras[tam], int indice_compra,
                     Produto produtos[tam], int indice_produto) {
    int comprasTipo[5] = {0, 0, 0, 0, 0};
    int indiceC, indiceP, tipo, i;

    indiceC = buscarCliente(tam, clientes, indice_cliente, id);
    if (indiceC < 0) {
        return -1;
    }

    for (i = 0; i < indice_compra; i++) {
        if (strcmp(compras[i].id_cliente, id) == 0) {
            indiceP = buscarProdutoTodasSituacoes(tam, produtos, indice_produto,
                                                  compras[i].id_produto);
            if (indiceP >= 0) {
                tipo = produtos[indiceP].tipo;
                if (tipo >= 1 && tipo <= 5) {
                    comprasTipo[tipo - 1]++;
                }
            }
        }
    }

    tipo = 1;
    for (i = 1; i < 5; i++) {
        if (comprasTipo[i] > comprasTipo[tipo - 1]) {
            tipo = i + 1;
        }
    }

    return comprasTipo[tipo - 1] > 0 ? tipo : -1;
}

/* Recomenda o produto ativo mais vendido do tipo favorito do cliente. */
int recomendaProduto(int tam, Cliente clientes[tam], const char *id,
                     int indice_cliente, Compra compras[tam], int indice_compra,
                     Produto produtos[tam], int indice_produto) {
    int tipoFavorito;
    int indiceRecomendado = -1;
    int maior = 0;
    int i, j, vendas;

    tipoFavorito = tipoMaisComprado(tam, clientes, id, indice_cliente,
                                    compras, indice_compra, produtos, indice_produto);
    if (tipoFavorito < 1) {
        return -1;
    }

    for (i = 0; i < indice_produto; i++) {
        if (produtos[i].status == 1 && produtos[i].tipo == tipoFavorito) {
            vendas = 0;
            for (j = 0; j < indice_compra; j++) {
                if (strcmp(produtos[i].id, compras[j].id_produto) == 0) {
                    vendas++;
                }
            }

            if (vendas > maior) {
                maior = vendas;
                indiceRecomendado = i;
            }
        }
    }

    return indiceRecomendado;
}

#endif
