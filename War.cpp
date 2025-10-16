#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TERRITORIOS 5

// Estrutura de um território
struct Territorio {
    char nome[50];
    char cor[10];
    int quantidade_tropas;
};

// ---------- PROTÓTIPOS DAS FUNÇÕES ----------
struct Territorio* cadastrarTerritorios(int quantidade);
void exibirMapa(struct Territorio* mapa, int quantidade);
void faseDeAtaque(struct Territorio* mapa, int quantidade);
void liberarMemoria(struct Territorio* mapa);

// ---------- FUNÇÃO PRINCIPAL ----------
int main() {
    srand(time(NULL));
    int quantidadeTerritorios;

    printf("Quantos territorios voce deseja cadastrar? ");
    scanf("%d", &quantidadeTerritorios);

    struct Territorio* mapa = cadastrarTerritorios(quantidadeTerritorios);

    printf("\n============================\n");
    printf("MAPA DO MUNDO - ESTADO ATUAL\n");
    printf("============================\n");
    exibirMapa(mapa, quantidadeTerritorios);

    faseDeAtaque(mapa, quantidadeTerritorios);

    printf("\n----- ESTADO FINAL DO MAPA -----\n");
    exibirMapa(mapa, quantidadeTerritorios);

    liberarMemoria(mapa);
    printf("\nMemoria liberada. Encerrando o programa.\n");

    return 0;
}

// ---------- FUNÇÃO PARA CADASTRAR TERRITÓRIOS ----------
struct Territorio* cadastrarTerritorios(int quantidade) {
    struct Territorio* mapa = (struct Territorio*) malloc(quantidade * sizeof(struct Territorio));
    if (mapa == NULL) {
        printf("Erro ao alocar memoria!\n");
        exit(1);
    }

    printf("\n============================================================\n");
    printf("     Vamos cadastrar os %d territorios iniciais\n", quantidade);
    printf("============================================================\n");

    for (int i = 0; i < quantidade; i++) {
        printf("\n----- Cadastrando Territorio %d -----\n", i + 1);
        printf("Nome do Territorio: ");
        scanf(" %[^\n]", mapa[i].nome);
        printf("Cor do Exercito (ex: Azul, Verde): ");
        scanf(" %[^\n]", mapa[i].cor);
        printf("Quantidade de tropas: ");
        scanf("%d", &mapa[i].quantidade_tropas);
    }

    return mapa;
}

// ---------- FUNÇÃO PARA EXIBIR O MAPA ----------
void exibirMapa(struct Territorio* mapa, int quantidade) {
    for (int i = 0; i < quantidade; i++) {
        printf("%d. %s (%s, Tropas: %d)\n",
               i + 1,
               mapa[i].nome,
               mapa[i].cor,
               mapa[i].quantidade_tropas);
    }
}

// ---------- FUNÇÃO PARA EXECUTAR A FASE DE ATAQUE ----------
void faseDeAtaque(struct Territorio* mapa, int quantidade) {
    int atacante, defensor;
    char vencedor[50], perdedor[50];

    do {
        printf("\n---- Fase de Ataque ----\n");
        printf("Escolha o territorio atacante (1 a %d, ou 0 para sair): ", quantidade);
        scanf("%d", &atacante);

        if (atacante == 0)
            break;

        printf("Escolha o territorio defensor (1 a %d): ", quantidade);
        scanf("%d", &defensor);

        int dado1 = 1 + (rand() % 6);
        int dado2 = 1 + (rand() % 6);
        while (dado1 == dado2) {
            dado2 = 1 + (rand() % 6);
        }

        if (dado1 > dado2) {
            mapa[atacante - 1].quantidade_tropas++;
            mapa[defensor - 1].quantidade_tropas--;
            strcpy(vencedor, mapa[atacante - 1].nome);
            strcpy(perdedor, mapa[defensor - 1].nome);
        } else {
            mapa[atacante - 1].quantidade_tropas--;
            mapa[defensor - 1].quantidade_tropas++;
            strcpy(vencedor, mapa[defensor - 1].nome);
            strcpy(perdedor, mapa[atacante - 1].nome);
        }

        printf("\n========== Resultado da Batalha ==========\n");
        printf("O atacante %s rolou: %d\n", mapa[atacante - 1].nome, dado1);
        printf("O defensor %s rolou: %d\n", mapa[defensor - 1].nome, dado2);
        printf("VITORIA de %s! %s perdeu uma tropa.\n", vencedor, perdedor);

    } while (atacante != 0);
}

// ---------- FUNÇÃO PARA LIBERAR A MEMÓRIA ----------
void liberarMemoria(struct Territorio* mapa) {
    free(mapa);
}
