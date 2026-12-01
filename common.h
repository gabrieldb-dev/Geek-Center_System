#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

/* Le uma linha completa, preservando espacos e evitando estouro do vetor. */
void lerTexto(const char *mensagem, char destino[], int tamanho) {
    size_t comprimento;
    int caractere;

    while (1) {
        printf("%s", mensagem);

        if (fgets(destino, tamanho, stdin) == NULL) {
            destino[0] = '\0';
            return;
        }

        comprimento = 0;
        while (destino[comprimento] != '\0') {
            comprimento++;
        }

        if (comprimento > 0 && destino[comprimento - 1] == '\n') {
            destino[comprimento - 1] = '\0';
        } else if (!feof(stdin)) {
            while ((caractere = getchar()) != '\n' && caractere != EOF) {
                /* descarta o restante da linha */
            }
            printf("Texto muito longo. Limite: %d caracteres. Tente novamente.\n", tamanho - 1);
            continue;
        }

        if (destino[0] == '\0') {
            printf("O campo nao pode ficar vazio.\n");
            continue;
        }

        return;
    }
}

int lerInteiro(const char *mensagem, int minimo, int maximo) {
    char linha[100];
    char *fim;
    long valor;
    char *inicio;

    while (1) {
        printf("%s", mensagem);

        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            return minimo;
        }

        inicio = linha;
        while (isspace((unsigned char)*inicio)) {
            inicio++;
        }

        valor = strtol(inicio, &fim, 10);
        while (isspace((unsigned char)*fim)) {
            fim++;
        }

        if (inicio != fim && *fim == '\0' && valor >= minimo && valor <= maximo) {
            return (int)valor;
        }

        printf("Entrada invalida. Informe um numero entre %d e %d.\n", minimo, maximo);
    }
}

float lerFloat(const char *mensagem, float minimo, float maximo) {
    char linha[100];
    char *fim;
    char *inicio;
    float valor;

    while (1) {
        printf("%s", mensagem);

        if (fgets(linha, sizeof(linha), stdin) == NULL) {
            return minimo;
        }

        inicio = linha;
        while (isspace((unsigned char)*inicio)) {
            inicio++;
        }

        valor = strtof(inicio, &fim);
        while (isspace((unsigned char)*fim)) {
            fim++;
        }

        if (inicio != fim && *fim == '\0' && valor == valor &&
            valor >= minimo && valor <= maximo) {
            return valor;
        }

        printf("Valor invalido. Informe um numero entre %.2f e %.2f.\n", minimo, maximo);
    }
}

#endif
