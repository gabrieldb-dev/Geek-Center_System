void preencherProduto(Produto* produto){
    
    printf("ID: ");
    scanf("%s", produto->id);
    getchar();

    printf("Nome: ");
    scanf("%s", produto->nome);
    getchar();

    printf("Tipo (1 - AF, 2- HQ, 3 - Poster, 4 - Livro, 5 - Filme): ");
    scanf("%i", produto->tipo);
    getchar();

    printf("Valor: ");
    scanf("%f", produto->valor);
    getchar();

    printf("Descrição: ");
    scanf("%s", produto->descricao);
    getchar();

    produto->status = 1;
}

int buscarProduto(int tam, Produto produtos[tam], int indice_produto, char* id){
    for(int i = 0; i < indice_produto; i++){
        if((strcmp(produtos[i].id, id) == 0) && (produtos[i].status == 1)){
            return i;
        }
    }
    return -1;
}

int inserirProduto(int tam, Produto produtos[tam], int* indice_produto){
    Produto p;
    preencherProduto(&p);

    int indiceExiste = buscarProduto(tam, produtos, *indice_produto, p.id);

    if(indiceExiste == -1){
        produtos[*indice_produto] = p;
        (*indice_produto)++;

        return 1;
    }
    else{
        return -1;
    }
}

void removerProduto(int tam, Produto produtos[tam], int indice_produto, char* id){
    int indiceExiste = buscarProduto(tam, produtos, indice_produto, id);
    if(indiceExiste >= 0){
        produtos[indiceExiste].status = 0;
    }
}
