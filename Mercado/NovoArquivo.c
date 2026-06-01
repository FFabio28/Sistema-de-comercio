#include <stdio.h>
#include <string.h>

#define MAX_PRODUTOS 100

struct Produto {
    char nome[50];
    int quantidade;
    float preco;
};

struct Produto estoque[MAX_PRODUTOS];
int total_produtos = 0;

void ler_nome(char dest[]) {
    int i = 0;
    char c;
    /* descarta tudo ate achar uma letra de verdade */
    while ((c = getchar()) == '\n' || c == '\r');
    dest[i++] = c;
    /* le o resto ate o Enter */
    while ((c = getchar()) != '\n' && c != '\r' && i < 49) {
        dest[i++] = c;
    }
    dest[i] = '\0';
}

void adicionar_produto() {
    if (total_produtos >= MAX_PRODUTOS) {
        printf("\nEstoque cheio! Nao e possivel adicionar mais produtos.\n");
        return;
    }

    printf("\n--- ADICIONAR PRODUTO ---\n");

    printf("Nome do produto: ");
    ler_nome(estoque[total_produtos].nome);

    printf("Quantidade: ");
    scanf("%d", &estoque[total_produtos].quantidade);

    printf("Preco (R$): ");
    scanf("%f", &estoque[total_produtos].preco);

    total_produtos++;

    printf("\nProduto adicionado com sucesso!\n");
}

void visualizar_estoque() {
    int i;

    printf("\n--- ESTOQUE ---\n");

    if (total_produtos == 0) {
        printf("Nenhum produto cadastrado ainda.\n");
        return;
    }

    printf("ID  | Nome                | Qtd  | Preco\n");
    printf("--------------------------------------------\n");

    for (i = 0; i < total_produtos; i++) {
        printf("%d   | %s | %d | R$ %.2f\n",
               i + 1,
               estoque[i].nome,
               estoque[i].quantidade,
               estoque[i].preco);
    }
}

void alterar_produto() {
    int id, indice, opcao;

    if (total_produtos == 0) {
        printf("\nNenhum produto cadastrado para alterar.\n");
        return;
    }

    printf("\n--- ALTERAR PRODUTO ---\n");
    visualizar_estoque();

    printf("\nDigite o ID do produto que deseja alterar: ");
    scanf("%d", &id);

    if (id < 1 || id > total_produtos) {
        printf("\nID invalido!\n");
        return;
    }

    indice = id - 1;

    printf("\nO que deseja alterar?\n");
    printf("1 - Nome\n");
    printf("2 - Quantidade\n");
    printf("3 - Preco\n");
    printf("Escolha: ");
    scanf("%d", &opcao);

    switch (opcao) {
        case 1:
            printf("Novo nome: ");
            ler_nome(estoque[indice].nome);
            printf("Nome alterado com sucesso!\n");
            break;

        case 2:
            printf("Nova quantidade: ");
            scanf("%d", &estoque[indice].quantidade);
            printf("Quantidade alterada com sucesso!\n");
            break;

        case 3:
            printf("Novo preco (R$): ");
            scanf("%f", &estoque[indice].preco);
            printf("Preco alterado com sucesso!\n");
            break;

        default:
            printf("Opcao invalida!\n");
    }
}

int main() {
    int opcao;

    printf("=================================\n");
    printf("   BEM-VINDO AO SISTEMA MERCADO  \n");
    printf("=================================\n");

    do {
        printf("\n--- MENU PRINCIPAL ---\n");
        printf("1 - Adicionar produto\n");
        printf("2 - Visualizar estoque\n");
        printf("3 - Alterar produto\n");
        printf("4 - Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                adicionar_produto();
                break;

            case 2:
                visualizar_estoque();
                break;

            case 3:
                alterar_produto();
                break;

            case 4:
                printf("\nSaindo do sistema... Ate logo!\n");
                break;

            default:
                printf("\nOpcao invalida! Tente novamente.\n");
        }

    } while (opcao != 4);

    return 0;
}