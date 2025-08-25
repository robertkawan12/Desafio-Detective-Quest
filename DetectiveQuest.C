#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 10

// ========================
// Estruturas
// ========================

// Estrutura que representa uma sala da mansão
typedef struct Sala
{
    char nome[50];
    char pista[100]; // pista associada ao cômodo
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// Estrutura da árvore BST de pistas
typedef struct PistaNode
{
    char pista[100];
    struct PistaNode *esquerda;
    struct PistaNode *direita;
} PistaNode;

// Estrutura para tabela hash (pista -> suspeito)
typedef struct HashNode
{
    char pista[100];
    char suspeito[50];
    struct HashNode *prox;
} HashNode;

// ========================
// Funções para Salas
// ========================

/**
 * criarSala()
 * -----------
 * Cria dinamicamente uma sala da mansão com nome e pista associada.
 */
Sala *criarSala(const char *nome, const char *pista)
{
    Sala *novaSala = (Sala *)malloc(sizeof(Sala));
    if (novaSala == NULL)
    {
        printf("Erro ao alocar memória.\n");
        exit(1);
    }
    strcpy(novaSala->nome, nome);
    strcpy(novaSala->pista, pista);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    return novaSala;
}

// ========================
// Funções para BST de Pistas
// ========================

/**
 * inserirPista()
 * --------------
 * Insere uma pista na árvore BST em ordem alfabética.
 */
PistaNode *inserirPista(PistaNode *raiz, const char *pista)
{
    if (pista[0] == '\0')
        return raiz; // ignora pistas vazias

    if (raiz == NULL)
    {
        PistaNode *novo = (PistaNode *)malloc(sizeof(PistaNode));
        strcpy(novo->pista, pista);
        novo->esquerda = novo->direita = NULL;
        return novo;
    }

    if (strcmp(pista, raiz->pista) < 0)
    {
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    }
    else if (strcmp(pista, raiz->pista) > 0)
    {
        raiz->direita = inserirPista(raiz->direita, pista);
    }
    return raiz;
}

/**
 * exibirPistas()
 * --------------
 * Exibe as pistas coletadas em ordem alfabética (in-order traversal).
 */
void exibirPistas(PistaNode *raiz)
{
    if (raiz != NULL)
    {
        exibirPistas(raiz->esquerda);
        printf("- %s\n", raiz->pista);
        exibirPistas(raiz->direita);
    }
}

// ========================
// Funções para Tabela Hash
// ========================

int hashFunction(const char *str)
{
    int soma = 0;
    for (int i = 0; str[i] != '\0'; i++)
    {
        soma += str[i];
    }
    return soma % HASH_SIZE;
}

/**
 * inserirNaHash()
 * ---------------
 * Associa uma pista a um suspeito na tabela hash.
 */
void inserirNaHash(HashNode *tabela[], const char *pista, const char *suspeito)
{
    int index = hashFunction(pista);
    HashNode *novo = (HashNode *)malloc(sizeof(HashNode));
    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);
    novo->prox = tabela[index];
    tabela[index] = novo;
}

/**
 * encontrarSuspeito()
 * -------------------
 * Retorna o suspeito associado a uma pista.
 */
const char *encontrarSuspeito(HashNode *tabela[], const char *pista)
{
    int index = hashFunction(pista);
    HashNode *atual = tabela[index];
    while (atual != NULL)
    {
        if (strcmp(atual->pista, pista) == 0)
        {
            return atual->suspeito;
        }
        atual = atual->prox;
    }
    return NULL;
}

// ========================
// Exploração da Mansão
// ========================

/**
 * explorarSalas()
 * ---------------
 * Permite navegar pela mansão e coletar pistas, armazenando-as na BST.
 */
void explorarSalas(Sala *atual, PistaNode **arvorePistas)
{
    char escolha;

    while (atual != NULL)
    {
        printf("\nVocê está em: %s\n", atual->nome);

        // Coletar pista
        if (strlen(atual->pista) > 0)
        {
            printf("Você encontrou uma pista: \"%s\"\n", atual->pista);
            *arvorePistas = inserirPista(*arvorePistas, atual->pista);
        }
        else
        {
            printf("Não há pistas neste cômodo.\n");
        }

        // Menu
        printf("\nEscolha o caminho:\n");
        if (atual->esquerda != NULL)
            printf("  (e) Ir para a esquerda -> %s\n", atual->esquerda->nome);
        if (atual->direita != NULL)
            printf("  (d) Ir para a direita  -> %s\n", atual->direita->nome);
        printf("  (s) Sair da exploração\n");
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
            printf("\nVocê decidiu encerrar a exploração.\n");
            break;
        }
        else
        {
            printf("Opção inválida! Tente novamente.\n");
        }
    }
}

// ========================
// Julgamento Final
// ========================

/**
 * contarPistasSuspeito()
 * ----------------------
 * Conta quantas pistas de um suspeito aparecem na BST.
 */
int contarPistasSuspeito(PistaNode *raiz, HashNode *tabela[], const char *suspeito)
{
    if (raiz == NULL)
        return 0;

    int count = contarPistasSuspeito(raiz->esquerda, tabela, suspeito);

    const char *suspeitoRelacionado = encontrarSuspeito(tabela, raiz->pista);
    if (suspeitoRelacionado != NULL && strcmp(suspeitoRelacionado, suspeito) == 0)
    {
        count++;
    }

    count += contarPistasSuspeito(raiz->direita, tabela, suspeito);
    return count;
}

/**
 * verificarSuspeitoFinal()
 * ------------------------
 * Pergunta ao jogador quem ele acha que é o culpado e valida
 * se há pelo menos duas pistas contra ele.
 */
void verificarSuspeitoFinal(PistaNode *arvorePistas, HashNode *tabela[])
{
    char suspeito[50];
    printf("\n=== Julgamento Final ===\n");
    printf("Digite o nome do suspeito que deseja acusar: ");
    scanf(" %[^\n]", suspeito);

    int qtd = contarPistasSuspeito(arvorePistas, tabela, suspeito);

    if (qtd >= 2)
    {
        printf("\n✅ Acusação confirmada! %s foi considerado CULPADO com base em %d pistas.\n", suspeito, qtd);
    }
    else
    {
        printf("\n❌ Acusação insuficiente! %s NÃO pode ser condenado. Apenas %d pista(s) encontrada(s).\n", suspeito, qtd);
    }
}

// ========================
// Função Principal
// ========================

int main()
{
    // Mansão (árvore binária fixa)
    Sala *hall = criarSala("Hall de Entrada", "Pegada de sapato");
    Sala *salaEstar = criarSala("Sala de Estar", "");
    Sala *cozinha = criarSala("Cozinha", "Copo quebrado");
    Sala *biblioteca = criarSala("Biblioteca", "Livro rasgado");
    Sala *jardim = criarSala("Jardim", "");
    Sala *escritorio = criarSala("Escritório", "Carta suspeita");

    hall->esquerda = salaEstar;
    hall->direita = cozinha;
    salaEstar->esquerda = biblioteca;
    salaEstar->direita = jardim;
    cozinha->direita = escritorio;

    // Árvore BST para armazenar pistas
    PistaNode *arvorePistas = NULL;

    // Tabela Hash (pista -> suspeito)
    HashNode *tabela[HASH_SIZE] = {NULL};

    // Definição estática das pistas e suspeitos
    inserirNaHash(tabela, "Pegada de sapato", "Sr. Black");
    inserirNaHash(tabela, "Copo quebrado", "Sra. White");
    inserirNaHash(tabela, "Livro rasgado", "Srta. Green");
    inserirNaHash(tabela, "Carta suspeita", "Sr. Black");

    printf("=== Detective Quest: Nível Mestre ===\n");
    explorarSalas(hall, &arvorePistas);

    printf("\n📜 Pistas coletadas (ordem alfabética):\n");
    exibirPistas(arvorePistas);

    verificarSuspeitoFinal(arvorePistas, tabela);

    return 0;
}
