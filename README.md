# 🕵️ Detective Quest - Exploração da Mansão

Este projeto foi desenvolvido como parte da disciplina de **Lógica e Programação em C**.  
O jogo **Detective Quest** simula a exploração de uma mansão misteriosa, representada por uma **árvore binária**.  
O jogador inicia no **Hall de Entrada** e deve escolher entre os caminhos à esquerda ou à direita até chegar ao fim do percurso.

---

## 🎮 Funcionalidades

-   Representação da mansão como uma **árvore binária**.
-   Cada sala possui um **nome**.
-   O jogador pode escolher o caminho a seguir:
    -   `(e)` Seguir para a esquerda
    -   `(d)` Seguir para a direita
    -   `(s)` Sair do jogo
-   A exploração continua até o jogador chegar a uma sala **sem saídas** (nó folha).

---

## 🛠️ Estrutura do Código

-   **`struct Sala`**  
    Representa cada sala da mansão, contendo:

    -   `nome`: string com o nome do cômodo
    -   `esquerda`: ponteiro para a sala à esquerda
    -   `direita`: ponteiro para a sala à direita

-   **`criarSala()`**  
    Função responsável por criar dinamicamente uma sala.

-   **`explorarSalas()`**  
    Função que permite a navegação interativa do jogador pela mansão.

-   **`main()`**  
    Monta a árvore binária (mansão) e inicia o jogo.

---

## 🏰 Estrutura da Mansão (Árvore Binária)

A árvore da mansão foi definida manualmente no código:
