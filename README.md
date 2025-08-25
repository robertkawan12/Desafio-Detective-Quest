# 🕵️ Detective Quest - Nível Aventureiro

Este projeto é uma evolução do **Nível Novato**, agora com o recurso de **coleta de pistas**.  
O jogador explora a mansão (representada como uma **árvore binária**) e coleta pistas espalhadas pelos cômodos.  
As pistas são armazenadas em uma **árvore binária de busca (BST)** e exibidas em **ordem alfabética** ao final da exploração.

---

## 🎮 Funcionalidades

-   Mansão representada como uma **árvore binária fixa**.
-   Cada cômodo pode conter uma **pista**.
-   Durante a exploração:
    -   `(e)` Seguir para a esquerda
    -   `(d)` Seguir para a direita
    -   `(s)` Sair da exploração
-   Pistas encontradas são automaticamente adicionadas à **BST**.
-   Ao final, o programa exibe todas as pistas coletadas em **ordem alfabética**.
