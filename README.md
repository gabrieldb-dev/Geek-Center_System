# Geek-Center_System
Desenvolvimento de um mini-sistema de gestão em linguagem C (indicado pelo uso de vetores de char e tipos primitivos como int e Float) para a loja Geek Center.

## Estruturas de Dados e Entidades
### Produto
ID: Char[5]
Nome: Char[30]
Tipo: int (valores possíveis: Action Figure, HQ, Poster, Livro, Filme)
Valor: Float
Descrição: Char[100]
Status: int

Regra de estoque: um produto recém-inserido possui estoque infinito (não há campo de quantidade de itens).

### Cliente
ID: Char[5]
Nome: Char[30]
Endereço: Char[100]
Status: int

### Compra
ID: Char[5]
ID Cliente: Char[5]
ID Produto: Char[5]   

### Funcionalidades Obrigatórias
- Gestão de Produtos: inserir, remover e buscar produtos.
- Gestão de Clientes: inserir, remover e buscar clientes.
- Gestão de Compras: inserir e buscar compras realizadas.
- Recomendação de Produto para Cliente: Identificar o Tipo de produto que o cliente específico mais comprou. Selecionar, entre os produtos mais vendidos no geral (considerando todos os clientes), o produto que corresponde a esse mesmo Tipo.
- Relatório: imprimir:
    - Produtos ordenados por quantidade de vendas realizadas.
    - Clientes ordenados por quantidade de compras realizadas.
    - Valor total vendido.   
