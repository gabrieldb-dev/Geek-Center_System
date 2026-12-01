void preencherCompra(Compra* compra){
    
    printf("ID: ");
    scanf("%s", compra->id);
    getchar();

    printf("ID do Cliente: ");
    scanf("%s", compra->id_cliente);
    getchar();

    printf("ID do Produto: ");
    scanf("%s", compra->id_produto);
    getchar();

    printf("Quantidade: ");
    scanf("%i", compra->quantidade);
    getchar();
}

int buscarCompra(int tam, Compra compras[tam], int indice_compra, char* id){
    for(int i = 0; i < indice_compra; i++){
        if(strcmp(compras[i].id, id) == 0){
            return i;
        }
    }
    return -1;
}

int inserirCompra(int tam, Compra compras[tam], int* indice_compra){
    Compra c;
    preencherCompra(&c);

    int indiceExiste = buscarCompra(tam, compras, *indice_compra, c.id);

    if(indiceExiste == -1){
        compras[*indice_compra] = c;
        (*indice_compra)++;

        return 1;
    }
    else{
        return -1;
    }
}

void relatorioProdutos(int tam, Produto produtos[tam], int indice_produto, Compra compras[tam], int indice_compra){
    int vendas_por_produto[indice_produto];
    int indices[indice_produto];
    
    for(int i = 0; i < indice_produto; i++){
        vendas_por_produto[i] = 0;
    }
    for(int i = 0; i < indice_produto; i++){
        indices[i] = i;
    }

    for(int i = 0; i < indice_produto; i++){
        for(int j = 0; j < indice_compra; j++){
            if(strcmp(produtos[i].id, compras[j].id_produto) == 0){
                vendas_por_produto[i] ++;
            }
        }
    }

    for(int i = 0; i < indice_produto - 1; i++){
        for(int j = 0; j < indice_produto - 1 - i; j++){
            if(vendas_por_produto[indices[j]] < vendas_por_produto[indices[j + 1]]){
                int aux = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = aux;
            }
        }
    }

    for(int i = 0; i < indice_produto; i++){
        int posicao = indices[i];
        printf("Produto: %s\n", produtos[posicao].id);
        printf("Nome: %s\n", produtos[posicao].nome);
        printf("Quantidade de vendas: %d\n",vendas_por_produto[posicao]);
    }

}

void relatorioClientes(int tam, Cliente clientes[tam], int indice_cliente, Compra compras[tam], int indice_compra){
    int vendas_por_cliente[indice_cliente];
    int indices[indice_cliente];
    
    for(int i = 0; i < indice_cliente; i++){
        vendas_por_cliente[i] = 0;
    }
    for(int i = 0; i < indice_cliente; i++){
        indices[i] = i;
    }

    for(int i = 0; i < indice_cliente; i++){
        for(int j = 0; j < indice_compra; j++){
            if(strcmp(clientes[i].id, compras[j].id_cliente) == 0){
                vendas_por_cliente[i] ++;
            }
        }
    }

    for(int i = 0; i < indice_cliente - 1; i++){
        for(int j = 0; j < indice_cliente - 1 - i; j++){
            if(vendas_por_cliente[indices[j]] < vendas_por_cliente[indices[j + 1]]){
                int aux = indices[j];
                indices[j] = indices[j + 1];
                indices[j + 1] = aux;
            }
        }
    }

    for(int i = 0; i < indice_cliente; i++){
        int posicao = indices[i];
        printf("Cliente: %s\n", clientes[posicao].id);
        printf("Nome: %s\n", clientes[posicao].nome);
        printf("Quantidade de Compras: %d\n",vendas_por_cliente[posicao]);
    }

}

float valorTotal(int tam, Compra compras[tam], int indice_compra, Produto produtos[tam], int* indice_produto){
    float valorTotal = 0;
    for(int i = 0; i < indice_compra; i++){
        indiceP = buscarProduto(tam, produtos, *indice_produto, compras[i].id_produto);
        if(indiceP >= 0){
            valorTotal = valorTotal + (produtos[indiceP].valor * compras[i].quantidade);
        }
    }
    return valorTotal;
}
