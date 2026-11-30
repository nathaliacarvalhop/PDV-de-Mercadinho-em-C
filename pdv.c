#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_PRODUTOS 100
#define MAX_ITENS_VENDA 20
#define TAM_NOME 31
#define ESTOQUE_BAIXO 5

typedef struct {
    int codigo;
    char nome[TAM_NOME];
    double preco;
    int estoque;
    int quantidade_vendida;
} Produto;

typedef struct {
    int indice_produto;
    int quantidade;
} ItemVenda;

Produto produtos[MAX_PRODUTOS];
int total_produtos = 0;
int quantidade_vendas = 0;
double total_arrecadado = 0.0;

void ler_linha(char texto[], int tamanho) {
    if (fgets(texto, tamanho, stdin) != NULL) {
        size_t n = strlen(texto);
        if (n > 0 && texto[n - 1] == '\n') texto[n - 1] = '\0';
        else {
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
        }
    } else texto[0] = '\0';
}

int ler_inteiro(const char *mensagem, int minimo, int maximo) {
    char linha[100], *fim;
    long valor;
    while (1) {
        printf("%s", mensagem);
        ler_linha(linha, sizeof(linha));
        errno = 0;
        valor = strtol(linha, &fim, 10);
        if (linha[0] && *fim == '\0' && errno == 0 &&
            valor >= minimo && valor <= maximo) return (int)valor;
        printf("Entrada invalida. Digite um numero entre %d e %d.\n", minimo, maximo);
    }
}

double ler_valor(const char *mensagem) {
    char linha[100], *fim;
    double valor;
    while (1) {
        printf("%s", mensagem);
        ler_linha(linha, sizeof(linha));
        for (int i = 0; linha[i]; i++) if (linha[i] == ',') linha[i] = '.';
        errno = 0;
        valor = strtod(linha, &fim);
        if (linha[0] && *fim == '\0' && errno == 0 && valor >= 0.0) return valor;
        printf("Valor invalido. Digite um numero maior ou igual a zero.\n");
    }
}

int buscar_produto(int codigo) {
    for (int i = 0; i < total_produtos; i++)
        if (produtos[i].codigo == codigo) return i;
    return -1;
}

void cadastrar_produto(void) {
    Produto novo;
    if (total_produtos >= MAX_PRODUTOS) {
        printf("Limite de produtos atingido.\n");
        return;
    }
    printf("\n--- CADASTRO DE PRODUTO ---\n");
    novo.codigo = ler_inteiro("Codigo (1 a 999999): ", 1, 999999);
    if (buscar_produto(novo.codigo) != -1) {
        printf("Erro: ja existe um produto com esse codigo.\n");
        return;
    }
    printf("Nome do produto (ate 30 caracteres): ");
    do {
        ler_linha(novo.nome, sizeof(novo.nome));
        if (!strlen(novo.nome)) printf("Nome vazio. Digite novamente: ");
    } while (!strlen(novo.nome));
    novo.preco = ler_valor("Preco de venda (R$): ");
    novo.estoque = ler_inteiro("Quantidade inicial: ", 0, 100000000);
    novo.quantidade_vendida = 0;
    produtos[total_produtos++] = novo;
    printf("Produto cadastrado com sucesso!\n");
}

void entrada_estoque(void) {
    int codigo, quantidade, indice;
    printf("\n--- ENTRADA EM ESTOQUE ---\n");
    codigo = ler_inteiro("Codigo do produto: ", 1, 999999);
    indice = buscar_produto(codigo);
    if (indice == -1) {
        printf("Produto nao encontrado.\n");
        return;
    }
    quantidade = ler_inteiro("Quantidade recebida: ", 1, 100000000);
    produtos[indice].estoque += quantidade;
    printf("Entrada registrada. Estoque atual: %d unidade(s).\n", produtos[indice].estoque);
}

void listar_estoque(void) {
    printf("\n--- ESTOQUE ---\n");
    if (!total_produtos) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }
    printf("%-8s %-30s %12s %10s  Situacao\n", "CODIGO", "PRODUTO", "PRECO (R$)", "ESTOQUE");
    for (int i = 0; i < total_produtos; i++) {
        printf("%-8d %-30s %12.2f %10d", produtos[i].codigo, produtos[i].nome,
               produtos[i].preco, produtos[i].estoque);
        if (produtos[i].estoque < ESTOQUE_BAIXO) printf("  ESTOQUE BAIXO!");
        printf("\n");
    }
}

void consultar_produto(void) {
    int codigo, indice;
    printf("\n--- CONSULTA DE PRODUTO ---\n");
    codigo = ler_inteiro("Digite o codigo: ", 1, 999999);
    indice = buscar_produto(codigo);
    if (indice == -1) {
        printf("Produto nao encontrado.\n");
        return;
    }
    printf("Codigo: %d\nNome: %s\nPreco: R$ %.2f\nEstoque: %d\nQuantidade vendida: %d\n",
           produtos[indice].codigo, produtos[indice].nome, produtos[indice].preco,
           produtos[indice].estoque, produtos[indice].quantidade_vendida);
}

int quantidade_no_carrinho(ItemVenda carrinho[], int total_itens, int indice) {
    int quantidade = 0;
    for (int i = 0; i < total_itens; i++)
        if (carrinho[i].indice_produto == indice) quantidade += carrinho[i].quantidade;
    return quantidade;
}

void realizar_venda(void) {
    ItemVenda carrinho[MAX_ITENS_VENDA];
    int total_itens = 0, codigo, quantidade, indice;
    char resposta[10] = "s";
    double total = 0.0, pagamento, troco;

    if (!total_produtos) {
        printf("Cadastre produtos antes de realizar uma venda.\n");
        return;
    }
    printf("\n--- NOVA VENDA ---\n");
    while (1) {
        codigo = ler_inteiro("Codigo do produto (0 para finalizar itens): ", 0, 999999);
        if (codigo == 0) break;
        indice = buscar_produto(codigo);
        if (indice == -1) {
            printf("Produto nao encontrado. Tente novamente.\n");
            continue;
        }
        quantidade = ler_inteiro("Quantidade desejada: ", 1, 100000000);
        int ja_adicionada = quantidade_no_carrinho(carrinho, total_itens, indice);
        if (quantidade + ja_adicionada > produtos[indice].estoque) {
            printf("Estoque insuficiente. Disponivel: %d unidade(s).\n",
                   produtos[indice].estoque - ja_adicionada);
            continue;
        }
        int posicao = -1;
        for (int i = 0; i < total_itens; i++)
            if (carrinho[i].indice_produto == indice) posicao = i;
        if (posicao >= 0) carrinho[posicao].quantidade += quantidade;
        else if (total_itens < MAX_ITENS_VENDA) {
            carrinho[total_itens].indice_produto = indice;
            carrinho[total_itens].quantidade = quantidade;
            total_itens++;
        } else {
            printf("Limite de itens diferentes por venda atingido.\n");
            continue;
        }
        printf("Item adicionado: %s x %d.\n", produtos[indice].nome, quantidade);
        printf("Deseja adicionar outro item? (s/n): ");
        ler_linha(resposta, sizeof(resposta));
        if (resposta[0] != 's' && resposta[0] != 'S') break;
    }
    if (!total_itens) {
        printf("Venda cancelada: nenhum item foi adicionado.\n");
        return;
    }

    printf("\n----------- RESUMO DA COMPRA -----------\n");
    for (int i = 0; i < total_itens; i++) {
        indice = carrinho[i].indice_produto;
        double subtotal = produtos[indice].preco * carrinho[i].quantidade;
        total += subtotal;
        printf("%-30s %3d x R$ %8.2f = R$ %8.2f\n", produtos[indice].nome,
               carrinho[i].quantidade, produtos[indice].preco, subtotal);
    }
    printf("TOTAL: R$ %.2f\n", total);
    do {
        pagamento = ler_valor("Valor pago pelo cliente (R$): ");
        if (pagamento < total) printf("Valor insuficiente. Faltam R$ %.2f.\n", total - pagamento);
    } while (pagamento < total);

    troco = pagamento - total;
    for (int i = 0; i < total_itens; i++) {
        indice = carrinho[i].indice_produto;
        produtos[indice].estoque -= carrinho[i].quantidade;
        produtos[indice].quantidade_vendida += carrinho[i].quantidade;
    }
    quantidade_vendas++;
    total_arrecadado += total;
    printf("Venda finalizada com sucesso!\nTroco: R$ %.2f\n", troco);
}

void relatorio_do_dia(void) {
    int mais_vendido = -1;
    printf("\n--- RELATORIO DO DIA ---\n");
    printf("Quantidade de vendas realizadas: %d\n", quantidade_vendas);
    printf("Valor total arrecadado: R$ %.2f\n", total_arrecadado);
    for (int i = 0; i < total_produtos; i++)
        if (mais_vendido == -1 || produtos[i].quantidade_vendida >
            produtos[mais_vendido].quantidade_vendida) mais_vendido = i;
    if (mais_vendido == -1 || produtos[mais_vendido].quantidade_vendida == 0)
        printf("Produto mais vendido: ainda nao ha vendas.\n");
    else
        printf("Produto mais vendido: %s (%d unidade(s)).\n",
               produtos[mais_vendido].nome, produtos[mais_vendido].quantidade_vendida);
}

void exibir_menu(void) {
    printf("\n========== PDV MERCADINHO ==========\n");
    printf("1 - Cadastrar produto\n2 - Dar entrada em estoque\n3 - Listar estoque\n");
    printf("4 - Consultar produto\n5 - Realizar venda\n6 - Relatorio do dia\n7 - Sair\n");
}

int main(void) {
    int opcao;
    do {
        exibir_menu();
        opcao = ler_inteiro("Escolha uma opcao: ", 1, 7);
        switch (opcao) {
            case 1: cadastrar_produto(); break;
            case 2: entrada_estoque(); break;
            case 3: listar_estoque(); break;
            case 4: consultar_produto(); break;
            case 5: realizar_venda(); break;
            case 6: relatorio_do_dia(); break;
            case 7: printf("Sistema encerrado. Ate logo!\n"); break;
        }
    } while (opcao != 7);
    return 0;
}
