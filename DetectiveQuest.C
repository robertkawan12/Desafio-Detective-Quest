#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Estrutura que representa uma sala da mansão
typedef struct Sala
{
    char nome[50];
    struct Sala *esquerda; // Caminho para a esquerda
    struct Sala *direita;  // Caminho para a direita
} Sala;

/**
 * Função: criarSala
 * -----------------
 * Cria dinamicamente uma nova sala da mansão
 *
 * nome: nome da sala
 *
 * retorna: ponteiro para a sala criada
 */
Sala *criarSala(const char *nome)
{
    Sala *novaSala = (Sala *)malloc(sizeof(Sala));
    if (novaSala == NULL)
    {
        printf("Erro ao alocar memoria.\n");
        exit(1);
    }
    strcpy(novaSala->nome, nome);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    return novaSala;
}

/**
 * Função: explorarSalas
 * ---------------------
 * Permite a exploração interativa da mansão a partir de uma sala.
 *
 * atual: ponteiro para a sala atual
 */
void explorarSalas(Sala *atual)
{
    char escolha;

    while (atual != NULL)
    {
        printf("\nVocê está em: %s\n", atual->nome);

        // Se for uma sala folha, acaba a exploração
        if (atual->esquerda == NULL && atual->direita == NULL)
        {
            printf("Não há mais caminhos a seguir. Fim da exploração!\n");
            break;
        }

        printf("Escolha o caminho:\n");
        if (atual->esquerda != NULL)
            printf("  (e) Ir para a esquerda -> %s\n", atual->esquerda->nome);
        if (atual->direita != NULL)
            printf("  (d) Ir para a direita  -> %s\n", atual->direita->nome);
        printf("  (s) Sair do jogo\n");
        printf("Opção: ");
        scanf(" %c", &escolha);

        if (escolha == 'e' && atual->esquerda != NULL)
        {
            atual = atual->esquerda;
        }
        else if (escolha == 'd' && atual->direita != NULL)
        {
            atual = atual->direita;
        }
        else if (escolha == 's')
        {
            printf("Você decidiu encerrar a exploração.\n");
            break;
        }
        else
        {
            printf("Opção inválida! Tente novamente.\n");
        }
    }
}

/**
 * Função: main
 * ------------
 * Monta o mapa da mansão e inicia a exploração.
 */
int main()
{
    // Criação manual da árvore (mansão)
    Sala *hall = criarSala("Hall de Entrada");
    Sala *salaEstar = criarSala("Sala de Estar");
    Sala *cozinha = criarSala("Cozinha");
    Sala *biblioteca = criarSala("Biblioteca");
    Sala *jardim = criarSala("Jardim");
    Sala *escritorio = criarSala("Escritório");

    // Conexões da árvore (mansão)
    hall->esquerda = salaEstar;
    hall->direita = cozinha;
    salaEstar->esquerda = biblioteca;
    salaEstar->direita = jardim;
    cozinha->direita = escritorio;

    printf("=== Detective Quest: Explorando a Mansão ===\n");
    explorarSalas(hall);

    return 0;
}
