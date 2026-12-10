#include "bibliotecas.h"
#include "funcoes.h"

int main() {
    int op;

    carregar(); 
    do {
        printf("\n=========================================\n");
        printf("      CAMPEONATO DE FUTSAL - GESTAO      \n");
        printf("=========================================\n");
        printf("1. Cadastrar Time\n");
        printf("2. Registrar Resultado de Partida\n");
        printf("3. Exibir Tabela de Classificacao\n");
        printf("4. Excluir Time\n");
        printf("0. Sair\n");
        printf("=========================================\n");
        printf("Escolha uma opcao: ");

        int r = scanf("%d", &op);
        if (r == EOF) break;      
        if (r != 1) op = -1;      
        limparBuffer();            

        if (op == 1) cadastrar();
        else if (op == 2) registrarPartida();
        else if (op == 3) {
            if (qtd == 0) printf("\nNenhum time cadastrado ainda.\n");
            else { printf("\n"); tabela(stdout); }
        }
        else if (op == 4) excluir();
        else if (op == 0) printf("\nEncerrando o sistema...\n");
        else printf("\nOpcao invalida! Tente novamente.\n");
    } while (op != 0);

    return 0;
}
