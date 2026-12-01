void preencherCliente(Cliente* cliente){
    
    printf("ID: ");
    scanf("%s", cliente->id);
    getchar();

    printf("Nome: ");
    scanf("%s", cliente->nome);
    getchar();

    printf("Endereço: ");
    scanf("%s", cliente->endereco);
    getchar();

    cliente->status = 1;
}

int buscarCliente(int tam, Cliente clientes[tam], int indice_cliente, char* id){
    for(int i = 0; i < indice_cliente; i++){
        if((strcmp(clientes[i].id, id) == 0) && (clientes[i].status == 1)){
            return i;
        }
    }
    return -1;
}

int inserirCliente(int tam, Cliente clientes[tam], int* indice_cliente){
    Cliente c;
    preencherCliente(&c);

    int indiceExiste = buscarCliente(tam, clientes, *indice_cliente, c.id);

    if(indiceExiste == -1){
        clientes[*indice_cliente] = c;
        (*indice_cliente)++;

        return 1;
    }
    else{
        return -1;
    }
}

void removerCliente(int tam, Cliente clientes[tam], int indice_cliente, char* id){
    int indiceExiste = buscarCliente(tam, clientes, indice_cliente, id);
    if(indiceExiste >= 0){
        clientes[indiceExiste].status = 0;
    }
}

int tipoMaisComprado(int tam, Cliente clientes[tam], char* id, int indice_cliente, Compra compras[tam], int indice_compra, Produto produtos[tam], int indice_produto){
    int indiceExiste = buscarCliente(tam, clientes, indice_cliente, id);
    int comprasTipo[5] = {0};
    if(indiceExiste >= 0){
        for(int i = 0; i < indice_compra; i++){
            if(strcmp(compras[i].id_cliente, id) == 0){
                int indiceP = buscarProduto(tam, produtos, indice_produto, compras[i].id_produto);
                if(indiceP >= 0){
                    int produto = produtos[indiceP].tipo;
                    comprasTipo[produto - 1] ++;
                }
            }  
        }

    int maior = comprasTipo[0];
    int tipoMaisComprado = 1;

        for(int i = 1; i < 5; i++){
            if(comprasTipo[i] > maior){
                maior = comprasTipo[i];
                tipoMaisComprado = i + 1;
            }
        }

        if(maior == 0){
            return -1;
        }else{
            return tipoMaisComprado;
        }
    }
    return -1;
}

int recomendaProduto(int tam, Cliente clientes[tam], char* id, int indice_cliente, Compra compras[tam], int indice_compra, Produto produtos[tam], int indice_produto){
    tipoFavorito = tipoMaisComprado(tam, clientes, id, indice_cliente, compras, indice_compra, produtos, indice_produto);
    if (tipoFavorito >= 1){
        int vendas[indice_produto];
        for(int i = 0; i < indice_produto; i++){
            vendas[i] = 0;
        }
        for(int i = 0; i < indice_produto; i++){
            if(produtos[i].tipo == tipoFavorito){
                for(int j = 0; j < indice_compra; j++){
                    if(strcmp(produtos[i].id, compras[j].id_produto) == 0){
                        vendas[i]++;
                    }
                }
            }
        }

        int maior = -1;
        int indice_recomendado = -1;

        for(int i = 0; i < indice_produto; i++){
            if(produtos[i].tipo == tipoFavorito){
                if(vendas[i] > maior){
                    maior = vendas[i];
                    indice_recomendado = i;
                }
            }
        }

        if(maior == 0){
            return -1;
        }
        else{
            return indice_recomendado;
        }
    }

    return -1;
}
