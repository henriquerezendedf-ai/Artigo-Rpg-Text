#include <stdio.h>
#include <stdlib.h>

// Struct principal
typedef struct {
    char nome[50];
    int vida;
    int ataque;
    int defesa;
} Personagem;

// Função para cadastrar personagem
void cadastrar(Personagem *p) {
    printf("Nome: ");
    scanf(" %[^\n]", p->nome);

    printf("Vida: ");
    scanf("%d", &p->vida);

    printf("Ataque: ");
    scanf("%d", &p->ataque);

    printf("Defesa: ");
    scanf("%d", &p->defesa);
}

// Função para exibir status
void mostrarStatus(Personagem *p) {
    printf("\nNome: %s\n", p->nome);
    printf("Vida: %d\n", p->vida);
    printf("Ataque: %d\n", p->ataque);
    printf("Defesa: %d\n", p->defesa);
}

// Função de ataque
void atacar(Personagem *atacante, Personagem *defensor) {
    int dano = atacante->ataque - defensor->defesa;

    if (dano <= 0) {
        dano = 1;
    }

    defensor->vida -= dano;

    printf("\n%s atacou %s causando %d de dano!\n",
           atacante->nome, defensor->nome, dano);
}

// Função de batalha
void batalha(Personagem *h, Personagem *i) {
    printf("\n=== BATALHA INICIADA ===\n");

    while (h->vida > 0 && i->vida > 0) {
        atacar(h, i);

        if (i->vida <= 0) {
            printf("\n%s venceu!\n", h->nome);
            break;
        }

        atacar(i, h);

        if (h->vida <= 0) {
            printf("\n%s venceu!\n", i->nome);
            break;
        }

        printf("\nStatus atual:\n");
        mostrarStatus(h);
        mostrarStatus(i);
    }
}

int main() {
    Personagem *heroi;
    Personagem *inimigo;

    // Alocação dinâmica
    heroi = (Personagem *) malloc(sizeof(Personagem));
    inimigo = (Personagem *) malloc(sizeof(Personagem));

    if (heroi == NULL || inimigo == NULL) {
        printf("Erro de memoria!\n");
        return 1;
    }

    int opcao;

    do {
        printf("\n=== MENU ===\n");
        printf("1 - Cadastrar Heroi\n");
        printf("2 - Cadastrar Inimigo\n");
        printf("3 - Iniciar Batalha\n");
        printf("4 - Mostrar Personagens\n");
        printf("5 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        switch (opcao) {
            case 1:
                cadastrar(heroi);
                break;

            case 2:
                cadastrar(inimigo);
                break;

            case 3:
                batalha(heroi, inimigo);
                break;

            case 4:
                printf("\n--- HEROI ---\n");
                mostrarStatus(heroi);
                printf("\n--- INIMIGO ---\n");
                mostrarStatus(inimigo);
                break;

            case 5:
                printf("Saindo...\n");
                break;

            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 5);

    // Liberar memória
    free(heroi);
    free(inimigo);

    return 0;
}