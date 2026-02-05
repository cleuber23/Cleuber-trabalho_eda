#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura para Cliente
typedef struct Cliente {
    char cpf[12]; // CPF como string para simplicidade
    char nome[50];
    char email[50];
    char telefone[15];
    char data_nascimento[11]; // Formato DD/MM/YYYY
    struct Cliente *prox;
} Cliente;

// Estrutura para Produto
typedef struct Produto {
    int codigo; // Código único como int
    char nome[50];
    float preco;
    int quantidade;
    struct Produto *prox;
} Produto;

// Estrutura para Item do Carrinho
typedef struct CarrinhoItem {
    int codigo_produto;
    int quantidade;
    struct CarrinhoItem *prox;
} CarrinhoItem;

// Estrutura para Carrinho (associado a um cliente via CPF)
typedef struct Carrinho {
    char cpf_cliente[12];
    CarrinhoItem *itens;
    struct Carrinho *prox;
} Carrinho;

// Funções auxiliares para listas

// Inserir cliente no início da lista
Cliente* inserir_cliente(Cliente *lista, char *cpf, char *nome, char *email, char *telefone, char *data_nasc) {
    Cliente *novo = (Cliente*)malloc(sizeof(Cliente));
    strcpy(novo->cpf, cpf);
    strcpy(novo->nome, nome);
    strcpy(novo->email, email);
    strcpy(novo->telefone, telefone);
    strcpy(novo->data_nascimento, data_nasc);
    novo->prox = lista;
    return novo;
}

// Listar clientes
void listar_clientes(Cliente *lista) {
    Cliente *atual = lista;
    while (atual != NULL) {
        printf("CPF: %s, Nome: %s, Email: %s, Telefone: %s, Nascimento: %s\n",
               atual->cpf, atual->nome, atual->email, atual->telefone, atual->data_nascimento);
        atual = atual->prox;
    }
}

// Buscar cliente por CPF
Cliente* buscar_cliente(Cliente *lista, char *cpf) {
    Cliente *atual = lista;
    while (atual != NULL) {
        if (strcmp(atual->cpf, cpf) == 0) return atual;
        atual = atual->prox;
    }
    return NULL;
}

// Editar cliente
void editar_cliente(Cliente *cliente, char *nome, char *email, char *telefone, char *data_nasc) {
    strcpy(cliente->nome, nome);
    strcpy(cliente->email, email);
    strcpy(cliente->telefone, telefone);
    strcpy(cliente->data_nascimento, data_nasc);
}

// Remover cliente
Cliente* remover_cliente(Cliente *lista, char *cpf) {
    Cliente *atual = lista, *anterior = NULL;
    while (atual != NULL) {
        if (strcmp(atual->cpf, cpf) == 0) {
            if (anterior == NULL) {
                lista = atual->prox;
            } else {
                anterior->prox = atual->prox;
            }
            free(atual);
            return lista;
        }
        anterior = atual;
        atual = atual->prox;
    }
    return lista;
}

// Funções para Produtos (análogas)
Produto* inserir_produto(Produto *lista, int codigo, char *nome, float preco, int quantidade) {
    Produto *novo = (Produto*)malloc(sizeof(Produto));
    novo->codigo = codigo;
    strcpy(novo->nome, nome);
    novo->preco = preco;
    novo->quantidade = quantidade;
    novo->prox = lista;
    return novo;
}

void listar_produtos(Produto *lista) {
    Produto *atual = lista;
    while (atual != NULL) {
        printf("Código: %d, Nome: %s, Preço: %.2f, Quantidade: %d\n",
               atual->codigo, atual->nome, atual->preco, atual->quantidade);
        atual = atual->prox;
    }
}

Produto* buscar_produto(Produto *lista, int codigo) {
    Produto *atual = lista;
    while (atual != NULL) {
        if (atual->codigo == codigo) return atual;
        atual = atual->prox;
    }
    return NULL;
}

void editar_produto(Produto *produto, char *nome, float preco, int quantidade) {
    strcpy(produto->nome, nome);
    produto->preco = preco;
    produto->quantidade = quantidade;
}

Produto* remover_produto(Produto *lista, int codigo) {
    Produto *atual = lista, *anterior = NULL;
    while (atual != NULL) {
        if (atual->codigo == codigo) {
            if (anterior == NULL) {
                lista = atual->prox;
            } else {
                anterior->prox = atual->prox;
            }
            free(atual);
            return lista;
        }
        anterior = atual;
        atual = atual->prox;
    }
    return lista;
}

// Funções para Carrinho
Carrinho* buscar_carrinho(Carrinho *lista, char *cpf) {
    Carrinho *atual = lista;
    while (atual != NULL) {
        if (strcmp(atual->cpf_cliente, cpf) == 0) return atual;
        atual = atual->prox;
    }
    return NULL;
}

Carrinho* criar_carrinho(Carrinho *lista, char *cpf) {
    Carrinho *novo = (Carrinho*)malloc(sizeof(Carrinho));
    strcpy(novo->cpf_cliente, cpf);
    novo->itens = NULL;
    novo->prox = lista;
    return novo;
}

void adicionar_ao_carrinho(Carrinho *carrinho, int codigo, int qtd) {
    CarrinhoItem *novo = (CarrinhoItem*)malloc(sizeof(CarrinhoItem));
    novo->codigo_produto = codigo;
    novo->quantidade = qtd;
    novo->prox = carrinho->itens;
    carrinho->itens = novo;
}

void listar_carrinho(Carrinho *carrinho, Produto *produtos) {
    CarrinhoItem *atual = carrinho->itens;
    float total = 0;
    int itens = 0;
    while (atual != NULL) {
        Produto *prod = buscar_produto(produtos, atual->codigo_produto);
        if (prod) {
            printf("Produto: %s, Quantidade: %d, Subtotal: %.2f\n",
                   prod->nome, atual->quantidade, prod->preco * atual->quantidade);
            total += prod->preco * atual->quantidade;
            itens += atual->quantidade;
        }
        atual = atual->prox;
    }
    printf("Total de itens: %d, Valor total: %.2f\n", itens, total);
}

void remover_do_carrinho(Carrinho *carrinho, int codigo) {
    CarrinhoItem *atual = carrinho->itens, *anterior = NULL;
    while (atual != NULL) {
        if (atual->codigo_produto == codigo) {
            if (anterior == NULL) {
                carrinho->itens = atual->prox;
            } else {
                anterior->prox = atual->prox;
            }
            free(atual);
            return;
        }
        anterior = atual;
        atual = atual->prox;
    }
}

// Menus
void menu_clientes(Cliente **clientes) {
    int op;
    do {
        printf("\n--- Gerenciamento de Clientes ---\n");
        printf("1. Cadastrar\n2. Listar\n3. Buscar\n4. Editar\n5. Remover\n0. Voltar\n");
        scanf("%d", &op);
        if (op == 1) {
            char cpf[12], nome[50], email[50], tel[15], nasc[11];
            printf("CPF: "); scanf("%s", cpf);
            printf("Nome: "); scanf("%s", nome);
            printf("Email: "); scanf("%s", email);
            printf("Telefone: "); scanf("%s", tel);
            printf("Nascimento: "); scanf("%s", nasc);
            *clientes = inserir_cliente(*clientes, cpf, nome, email, tel, nasc);
        } else if (op == 2) {
            listar_clientes(*clientes);
        } else if (op == 3) {
            char cpf[12];
            printf("CPF: "); scanf("%s", cpf);
            Cliente *c = buscar_cliente(*clientes, cpf);
            if (c) printf("Encontrado: %s\n", c->nome);
            else printf("Não encontrado\n");
        } else if (op == 4) {
            char cpf[12], nome[50], email[50], tel[15], nasc[11];
            printf("CPF: "); scanf("%s", cpf);
            Cliente *c = buscar_cliente(*clientes, cpf);
            if (c) {
                printf("Novo nome: "); scanf("%s", nome);
                printf("Novo email: "); scanf("%s", email);
                printf("Novo telefone: "); scanf("%s", tel);
                printf("Novo nascimento: "); scanf("%s", nasc);
                editar_cliente(c, nome, email, tel, nasc);
            }
        } else if (op == 5) {
            char cpf[12];
            printf("CPF: "); scanf("%s", cpf);
            *clientes = remover_cliente(*clientes, cpf);
        }
    } while (op != 0);
}

void menu_produtos(Produto **produtos) {
    int op;
    do {
        printf("\n--- Gerenciamento de Produtos ---\n");
        printf("1. Cadastrar\n2. Listar\n3. Buscar\n4. Editar\n5. Remover\n0. Voltar\n");
        scanf("%d", &op);
        if (op == 1) {
            int cod, qtd;
            char nome[50];
            float preco;
            printf("Código: "); scanf("%d", &cod);
            printf("Nome: "); scanf("%s", nome);
            printf("Preço: "); scanf("%f", &preco);
            printf("Quantidade: "); scanf("%d", &qtd);
            *produtos = inserir_produto(*produtos, cod, nome, preco, qtd);
        } else if (op == 2) {
            listar_produtos(*produtos);
        } else if (op == 3) {
            int cod;
            printf("Código: "); scanf("%d", &cod);
            Produto *p = buscar_produto(*produtos, cod);
            if (p) printf("Encontrado: %s\n", p->nome);
            else printf("Não encontrado\n");
        } else if (op == 4) {
            int cod, qtd;
            char nome[50];
            float preco;
            printf("Código: "); scanf("%d", &cod);
            Produto *p = buscar_produto(*produtos, cod);
            if (p) {
                printf("Novo nome: "); scanf("%s", nome);
                printf("Novo preço: "); scanf("%f", &preco);
                printf("Nova quantidade: "); scanf("%d", &qtd);
                editar_produto(p, nome, preco, qtd);
            }
        } else if (op == 5) {
            int cod;
            printf("Código: "); scanf("%d", &cod);
            *produtos = remover_produto(*produtos, cod);
        }
    } while (op != 0);
}

void menu_compra(Cliente *clientes, Produto *produtos, Carrinho **carrinhos) {
    int op;
    char cpf[12];
    printf("CPF do cliente: "); scanf("%s", cpf);
    Cliente *cli = buscar_cliente(clientes, cpf);
    if (!cli) {
        printf("Cliente não encontrado\n");
        return;
    }
    Carrinho *carr = buscar_carrinho(*carrinhos, cpf);
    if (!carr) {
        *carrinhos = criar_carrinho(*carrinhos, cpf);
        carr = *carrinhos;
    }
    do {
        printf("\n--- Modo Compra ---\n");
        printf("1. Adicionar produto\n2. Listar carrinho\n3. Remover produto\n0. Voltar\n");
        scanf("%d", &op);
        if (op == 1) {
            int cod, qtd;
            printf("Código do produto: "); scanf("%d", &cod);
            Produto *p = buscar_produto(produtos, cod);
            if (p) {
                printf("Quantidade: "); scanf("%d", &qtd);
                adicionar_ao_carrinho(carr, cod, qtd);
            } else printf("Produto não encontrado\n");
        } else if (op == 2) {
            listar_carrinho(carr, produtos);
        } else if (op == 3) {
            int cod;
            printf("Código do produto: "); scanf("%d", &cod);
            remover_do_carrinho(carr, cod);
        }
    } while (op != 0);
}

int main() {
    Cliente *clientes = NULL;
    Produto *produtos = NULL;
    Carrinho *carrinhos = NULL;
    int op;
    do {
        printf("\n--- Menu Principal ---\n");
        printf("1. Gerenciamento de Clientes\n2. Gerenciamento de Produtos\n3. Modo Compra\n0. Sair\n");
        scanf("%d", &op);
        if (op == 1) menu_clientes(&clientes);
        else if (op == 2) menu_produtos(&produtos);
        else if (op == 3) menu_compra(clientes, produtos, &carrinhos);
    } while (op != 0);
    // Liberar memória (simplificado, em produção faria recursivamente)
    return 0;
}