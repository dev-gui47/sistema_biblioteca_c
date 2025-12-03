#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//-----constantes globais---------
#define MAX_LIVROS 50 // definindo maximo de livros
#define MAX_EMPRESTIMOS 100 // definindo maximo de emprestimos
#define MAX_STRING 100 // definindo tamanho maximo de strings = caracteres


struct livro {  // estrutura de dados para armazenar informacoes dos livros
    char titulo[MAX_STRING];
    char autor[MAX_STRING];
    char editora[MAX_STRING];
    int edicao;
    int disponivel; // 1 = disponivel, 0 = emprestado
};

struct Emprestimo {
    int idLivro;  // ID do livro emprestado
    char nomeUsuario[MAX_STRING];  // Nome do usuario que fez o emprestimo
};

// ----- prototipos de funcoes ---------
void limparBufferEntrada();
void exibirMenu();
void cadastrarLivro(struct livro *biblioteca, int *totalLivros);
void listarLivros(const struct livro *biblioteca, int totalLivros);
void realizarEmprestimo(struct livro *biblioteca, struct Emprestimo *emprestimos, int *totalEmprestimos, int totalLivros);
void listarEmprestimos(const struct livro *biblioteca, const struct Emprestimo *emprestimos, int totalEmprestimos   );
void liberarMemoria(struct livro *biblioteca, struct Emprestimo *emprestimos);




int main() {
    struct livro *biblioteca = (struct livro *) calloc(MAX_LIVROS, sizeof(struct livro)); // aloca memoria para os livros
    struct Emprestimo *emprestimos = (struct Emprestimo *) malloc(MAX_EMPRESTIMOS * sizeof(struct Emprestimo)); // aloca memoria para os emprestimos
    
    // verifica se a alocacao de memoria foi bem sucedida
    if (biblioteca == NULL || emprestimos == NULL) {
        printf("Erro ao alocar memoria.\n");
        return 1;
    }

    // variaveis para controlar total de livros e emprestimos
    int totalLivros = 0;
    int totalEmprestimos = 0;
    int opcao;

    do  {
        exibirMenu();
        scanf("%d", &opcao);
        limparBufferEntrada(); // Limpa o buffer do teclado



        switch (opcao) {  // estrutura de decisao para tratar as opcoes do menu
            case 1:
                cadastrarLivro(biblioteca, &totalLivros);
                break;
            case 2:
                listarLivros(biblioteca, totalLivros);
                break;
            case 3:
                realizarEmprestimo(biblioteca, emprestimos, &totalEmprestimos, totalLivros);
                break;
            case 4:
                listarEmprestimos(biblioteca, emprestimos, totalEmprestimos);
                break;
            case 0:
                printf("Saindo do programa.\n");
                break;
            default: // caso de opcao invalida
                printf("Opcao invalida. Pressione Enter para tentar novamente.\n");
                getchar(); // Espera o usuário pressionar Enter
                break;
        }
    } while (opcao != 0); // continua o loop ate o usuario escolher sair

    liberarMemoria(biblioteca, emprestimos);
    return 0; // indica que o programa terminou com sucesso
}

void limparBufferEntrada() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Exibe o menu principal do sistema
void exibirMenu() {
    printf("\n--- Sistema de Biblioteca ---\n");
    printf("1. Cadastrar livro\n");
    printf("2. Listar livros\n");
    printf("3. Realizar emprestimo\n");
    printf("4. Listar emprestimos\n");
    printf("0. Sair\n");
    printf("Escolha uma opcao: ");
}

/**
* @brief Cadastra um novo livro na biblioteca 
* @param biblioteca Array de livros
* @param totalLivros Ponteiro para o total de livros cadastrados
*/

void cadastrarLivro(struct livro *biblioteca, int *totalLivros) { // funcao para cadastrar um novo livro
    printf("\n--- Cadastro de novo livro ---\n");   

    if (*totalLivros< MAX_LIVROS) { // verifica se ainda ha espaco para cadastrar mais livros
        int indice = *totalLivros;

        printf("Digite o titulo do livro: ");
        fgets(biblioteca[indice].titulo, MAX_STRING, stdin);

        printf("Digite o autor do livro: ");
        fgets(biblioteca[indice].autor, MAX_STRING, stdin);

        printf("Digite a editora do livro: ");
        fgets(biblioteca[indice].editora, MAX_STRING, stdin);

        
        biblioteca[indice].titulo[strcspn(biblioteca[indice].titulo, "\n")] = 0; // Remove newline
        biblioteca[indice].autor[strcspn(biblioteca[indice].autor, "\n")] = 0; // Remove newline
        biblioteca[indice].editora[strcspn(biblioteca[indice].editora, "\n")] = 0; // Remove newline

        printf("Digite a edicao do livro: ");
        scanf("%d", &biblioteca[indice].edicao);
        limparBufferEntrada(); // Limpa o buffer do teclado

        biblioteca[indice].disponivel = 1; // livro disponivel por padrao

        (*totalLivros)++;
        printf("\n Livro cadastrado com sucesso!\n");
    } else {
        printf("Biblioteca cheia!.\n");
    }
    printf("Pressione Enter para continuar...");
    getchar();
}

/**
 * @brief Lista todos os livros cadastrados na biblioteca
 * @param biblioteca O array (ponteiros constante, apenas para leitura).
 * @param totalLivros O numero de livros (passagem por valor).
 */
 
 void listarLivros(const struct livro *biblioteca, int totalLivros) { // funcao para listar todos os livros cadastrados
    printf("\n----- Lista de livros Cadastrados -----\n\n");
    if (totalLivros == 0) {
        printf("Nenhum livro cadastrado.\n\n");
    } else {
        for (int i = 0; i < totalLivros; i++) {
            printf("----------------------------------\n");
            printf("Livro %d:\n", i + 1);
            printf("Titulo: %s\n", biblioteca[i].titulo);
            printf("Autor: %s\n", biblioteca[i].autor);
            printf("status: %s\n", biblioteca[i].disponivel ? "Disponivel" : "Emprestado");
        }
        printf("----------------------------------\n");
    }
    printf("Pressione Enter para voltar para continuar...");
    getchar(); // Espera o usuário pressionar Enter
}

/**
 * @brief Realiza o emprestimo de um livro
 * @param biblioteca Array de livros
 * @param totalLivros Total de livros cadastrados
 * @param emprestimos Array de emprestimos
 * @param totalEmprestimos Ponteiro para o total de emprestimos realizados
 */ 
 
 void realizarEmprestimo(struct livro *biblioteca, struct Emprestimo *emprestimos, int *totalEmprestimos, int totalLivros) { // funcao para realizar o emprestimo de um livro
    printf("\n--- Realizar emprestimo ---\n");
    if (*totalEmprestimos >= MAX_EMPRESTIMOS) { // verifica se atingiu o limite de emprestimos
        printf("Limite de emprestimos atingido.\n");
    } else {
        printf("Livros disponiveis:\n");
        int disponiveis = 0;
        for (int i = 0; i < totalLivros; i++) {
            if (biblioteca[i].disponivel) {
                printf("%d - %s\n", i + 1, biblioteca[i].titulo);
                disponiveis++;
            }
        }

        if (disponiveis == 0) {
            printf("Nenhum livro disponivel para emprestimo.\n");
        } else {
            printf("\nDigite o numero do livro que deseja emprestar: ");
            int numLivro;
            scanf("%d", &numLivro);
            limparBufferEntrada();

            int indice = numLivro - 1;

            if (indice >= 0 && indice < totalLivros && biblioteca[indice].disponivel) { // verifica se o livro esta disponivel
                printf("Digite o nome do usuario que esta pegando o livro: \n");
                fgets(emprestimos[*totalEmprestimos].nomeUsuario, MAX_STRING, stdin);
                emprestimos[*totalEmprestimos].nomeUsuario[strcspn(emprestimos[*totalEmprestimos].nomeUsuario, "\n")] = 0; // Remove newline

                emprestimos[*totalEmprestimos].idLivro = indice; //registra o id do livro emprestado
                biblioteca[indice].disponivel = 0; // marca o livro como emprestado

                (*totalEmprestimos)++;
                printf("\nEmprestimo realizado com sucesso!\n");
            } else {
                printf("Livro indisponivel ou numero invalido.\n");
            }
        }
    }
    printf("Pressione Enter para continuar...");
    getchar();
}
/**
 * @brief Lista todos os emprestimos realizados
 * @param biblioteca Array de livros
 * @param emprestimos Array de emprestimos
 * @param totalEmprestimos Total de emprestimos realizados
 */

void listarEmprestimos(const struct livro *biblioteca, const struct Emprestimo *emprestimos, int totalEmprestimos) { // funcao para listar todos os emprestimos realizados
    printf("\n--- Lista de emprestimos realizados ---\n");
    if (totalEmprestimos == 0) {
        printf("Nenhum emprestimo realizado.\n");
    } else {
        for (int i = 0; i < totalEmprestimos; i++) { 
            int idLivro = emprestimos[i].idLivro;
            printf("----------------------------------\n");
            printf("Emprestimo %d:\n", i + 1);
            printf("Livro: %s\n", biblioteca[idLivro].titulo);
            printf("Usuario: %s\n", emprestimos[i].nomeUsuario);
        }
        printf("----------------------------------\n");
    }
    printf("Pressione Enter para continuar...");
    getchar();
}

/**
 * @brief Libera a memoria alocada para a biblioteca e emprestimos
 */
void liberarMemoria(struct livro *biblioteca, struct Emprestimo *emprestimos) { // funcao para liberar a memoria alocada
    free(biblioteca);
    free(emprestimos);
}












  
                    
                   
        
        






                        
                        