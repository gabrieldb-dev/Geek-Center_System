#ifndef PRODUTO_FUNCOES_H
#define PRODUTO_FUNCOES_H

#include <stdio.h>
#include <string.h>
#include "structs.h"
#include "common.h"

const char *nomeTipoProduto(int tipo) {
    switch (tipo) {
        case 1: return "Action Figure";
        case 2: return "HQ";
        case 3: return "Poster";
        case 4: return "Livro";
        case 5: return "Filme";
        default: return "Tipo desconhecido";
    }
}

/* Busca apenas produtos ativos. */
int buscarProduto(int tam, Produto produtos[tam], int indice_produto, const char *id) {
    int i;
    for (i = 0; i < indice_produto; i++) {
        if (produtos[i].status == 1 && strcmp(produtos[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

/* Busca tambem produtos inativos, para preservar o historico de vendas. */
int buscarProdutoTodasSituacoes(int tam, Produto produtos[tam], int indice_produto, const char *id) {
    int i;
    (void)tam;
    for (i = 0; i < indice_produto; i++) {
        if (strcmp(produtos[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

void exibirProduto(Produto produto) {
    printf("\nID: %s\n", produto.id);
    printf("Nome: %s\n", produto.nome);
    printf("Tipo: %s\n", nomeTipoProduto(produto.tipo));
    printf("Valor: R$ %.2f\n", produto.valor);
    printf("Descricao: %s\n", produto.descricao);
    printf("Status: %s\n", produto.status == 1 ? "Ativo" : "Inativo");
}

int inserirProduto(int tam, Produto produtos[tam], int *indice_produto) {
    Produto p;

    if (*indice_produto >= tam) {
        printf("Limite de produtos atingido.\n");
        return 0;
    }

    lerTexto("ID (ate 4 caracteres): ", p.id, sizeof(p.id));
    if (buscarProdutoTodasSituacoes(tam, produtos, *indice_produto, p.id) >= 0) {
        printf("Ja existe um produto cadastrado com esse ID.\n");
        return -1;
    }

    lerTexto("Nome: ", p.nome, sizeof(p.nome));
    p.tipo = lerInteiro("Tipo (1-Action Figure, 2-HQ, 3-Poster, 4-Livro, 5-Filme): ", 1, 5);
    p.valor = lerFloat("Valor (R$): ", 0.0f, 100000000.0f);
    lerTexto("Descricao: ", p.descricao, sizeof(p.descricao));
    p.status = 1;

    produtos[*indice_produto] = p;
    (*indice_produto)++;
    printf("Produto cadastrado com sucesso.\n");
    return 1;
}

int removerProduto(int tam, Produto produtos[tam], int indice_produto, const char *id) {
    int indice = buscarProduto(tam, produtos, indice_produto, id);

    if (indice < 0) {
        return 0;
    }

    produtos[indice].status = 0;
    return 1;
}

#endif
