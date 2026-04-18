// Desenvolvido por: Alessandro João Brassanini
// Atualizado por: Maikon Liniker Araujo de Souza
// Datas:
// - 04/12/2023 (criação)
// - 11/11/2025 (atualização)
// - 16/04/2026 (última atualização)

/*
==================== MELHORIAS IMPLEMENTADAS ====================
01 - Labirinto expandido de 5x5 para 20x20
02 - Substituição de símbolos por caracteres mais visuais
03 - Adição de efeitos sonoros
04 - Contador de movimentos e passos
05 - Sistema de pontuação
06 - Inclusão de armadilhas (buracos)
07 - Uso de funções para organização do código
08 - Exibição de coordenadas do jogador
09 - Uso de cores no terminal
================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <windows.h>

// Tamanho do labirinto (20x20)
#define N 20

// Definição de cores no console (Windows)
#define COR_PADRAO 7
#define COR_JOGADOR 14
#define COR_PAREDE 12
#define COR_SAIDA 10
#define COR_BURACO 9
#define COR_TEXTO 1

/*
=========================================================
FUNÇÃO: mostrarLabirinto
OBJETIVO: Exibir o labirinto com cores e símbolos
=========================================================
*/
void mostrarLabirinto(int labirinto[N][N], int x, int y)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            // Jogador
            if (i == x && j == y)
            {
                SetConsoleTextAttribute(hConsole, COR_JOGADOR);
                printf("@ ");
            }
            // Parede
            else if (labirinto[i][j] == 1)
            {
                SetConsoleTextAttribute(hConsole, COR_PAREDE);
                printf("x ");
            }
            // Saída verdadeira
            else if (labirinto[i][j] == -1)
            {
                SetConsoleTextAttribute(hConsole, COR_SAIDA);
                printf("O ");
            }
            // Buraco (armadilha)
            else if (labirinto[i][j] == -2)
            {
                SetConsoleTextAttribute(hConsole, COR_BURACO);
                printf("# ");
            }
            // Saída falsa
            else if (labirinto[i][j] == -3)
            {
                SetConsoleTextAttribute(hConsole, 10); // cor destacada
                printf("X ");
            }
            // Caminho livre
            else
            {
                SetConsoleTextAttribute(hConsole, COR_PADRAO);
                printf(". ");
            }
        }
        printf("\n");
    }

    // Restaura cor padrão
    SetConsoleTextAttribute(hConsole, COR_PADRAO);
}

/*
=========================================================
FUNÇÃO: validarMovimento
OBJETIVO: Verificar se o jogador pode se mover
RETORNO:
  1  -> movimento válido
  0  -> parede ou fora do mapa
 -1  -> buraco (armadilha)
=========================================================
*/
int validarMovimento(int labirinto[N][N], int novoX, int novoY)
{
    // Fora dos limites
    if (novoX < 0 || novoX >= N || novoY < 0 || novoY >= N)
        return 0;

    // Parede
    if (labirinto[novoX][novoY] == 1)
        return 0;

    // Buraco
    if (labirinto[novoX][novoY] == -2)
        return -1;

    // Movimento permitido
    return 1;
}

/*
=========================================================
FUNÇÃO: mostrarInfo
OBJETIVO: Mostrar HUD (informações do jogador)
=========================================================
*/
void mostrarInfo(int movimentos, int pontos, int x, int y)
{
    printf("=== Jogo do Labirinto 10x10 ===\n");
    printf("Use W/A/S/D para mover-se | Objetivo: 'O'\n");
    printf("------------------------------------------\n");
    printf("Movimentos: %d | Pontos: %d |\nPosicao: Linha %d  Coluna %d\n\n",
           movimentos, pontos, x + 1, y + 1);
}

/*
=========================================================
FUNÇÃO: tocarSom
OBJETIVO: Reproduzir efeitos sonoros do jogo
TIPOS:
1 - Movimento válido
2 - Erro (parede)
3 - Vitória simples
4 - Vitória perfeita (melodia estilo "tema da vitória")
5 - Armadilha
=========================================================
*/
void tocarSom(int tipo)
{
    switch (tipo)
    {
    case 1:
        Beep(750, 100);
        break;

    case 2:
        Beep(400, 300);
        break;

    case 3: // vitória simples
        Beep(1000, 300);
        Beep(1500, 300);
        Beep(2000, 400);
        break;

    case 4: // melodia especial
    {
        int notas[] = {
            659, 659, 698, 784,
            784, 698, 659, 587,
            523, 523, 587, 659,
            659, 587, 587
        };

        int duracao[] = {
            200, 200, 200, 300,
            200, 200, 200, 300,
            200, 200, 200, 300,
            200, 200, 400
        };

        int tamanho = sizeof(notas) / sizeof(notas[0]);

        for (int i = 0; i < tamanho; i++) {
            Beep(notas[i], duracao[i]);
            Sleep(50);
        }

        break;
    }

    case 5: // armadilha
        Beep(600, 200);
        Beep(300, 200);
        break;
    }
}

/*
=========================================================
FUNÇÃO PRINCIPAL
=========================================================
*/
int main()
{
    // Mapa do labirinto
    // 0 = caminho
    // 1 = parede
    // -1 = saída verdadeira
    // -2 = buraco
    // -3 = saída falsa
    int labirinto[N][N] =
    {
        {0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
        {1,0,0,0,1,0,0,0,0,1,1,0,0,0,1,0,0,0,0,1},
        {1,1,1,0,1,0,1,1,0,1,-2,0,1,0,1,0,1,1,0,1},
        {1,0,0,0,1,0,1,-2,0,0,0,0,1,0,0,0,1,0,0,1},
        {1,0,1,1,1,0,1,1,1,1,1,0,1,1,1,0,1,0,1,1},
        {1,0,0,0,0,0,0,0,-2,0,1,0,0,0,1,0,1,0,0,0},
        {1,1,1,1,1,1,1,0,1,0,1,1,1,0,1,0,1,1,1,0},
        {1,0,0,0,0,0,1,0,1,0,0,0,1,0,1,0,0,0,1,0},
        {1,0,1,1,1,0,1,0,1,1,1,0,1,0,1,1,1,0,1,0},
        {1,0,1,-2,0,0,1,0,0,0,1,0,0,0,0,-2,1,0,1,0},
        {1,0,1,1,1,0,1,1,1,0,1,1,1,1,0,1,1,0,1,0},
        {1,0,0,0,1,0,0,0,1,0,0,0,0,1,0,0,0,0,1,0},
        {1,1,1,0,1,1,1,0,1,1,1,-2,0,1,1,1,1,0,1,0},
        {1,0,0,0,0,0,1,0,0,0,1,0,0,0,0,0,1,0,0,0},
        {1,0,1,1,1,0,1,1,1,0,1,0,1,1,1,0,1,1,1,1},
        {1,0,1,0,0,0,0,0,1,0,1,0,1,-2,1,0,0,0,0,-3},
        {1,0,1,1,1,1,1,0,1,0,1,0,1,1,1,1,1,1,0,1},
        {1,0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,1,0,1},
        {1,1,1,1,1,0,1,0,1,1,1,1,1,1,1,1,0,1,0,1},
        {1,1,1,1,1,0,0,0,0,0,0,-2,0,0,0,0,0,0,0,-1}
    };

    // Posição inicial do jogador
    int x = 0, y = 0;

    char comando;
    int jogando = 1;

    int movimentos = 0;
    int pontos = 100;

    // LOOP PRINCIPAL DO JOGO
    while (jogando)
    {
        system("cls"); // limpa tela

        mostrarInfo(movimentos, pontos, x, y);
        mostrarLabirinto(labirinto, x, y);

        // VERIFICA SE CHEGOU NA SAÍDA
        if (labirinto[x][y] == -1)
        {
            printf("\n Parabens! Voce encontrou a saida! \n");
            printf("Total de movimentos: %d\n", movimentos);
            printf("Pontuacao final: %d\n", pontos);

            tocarSom(3);

            if (pontos >= 150)
            {
                printf("\n VITORIA PERFEITA! \n");
                tocarSom(4);
            }
            break;
        }

        // SAÍDA FALSA
        if (labirinto[x][y] == -3)
        {
            printf("\n Voce encontrou uma FALSA saída!\n");
            tocarSom(5);
            pontos = 0;
            break;
        }

        // Entrada do jogador
        printf("\nDigite seu movimento (W/A/S/D): ");
        scanf(" %c", &comando);
        comando = toupper(comando);

        int novoX = x, novoY = y;

        // Define direção
        if (comando == 'W') novoX--;
        else if (comando == 'S') novoX++;
        else if (comando == 'A') novoY--;
        else if (comando == 'D') novoY++;
        else
        {
            printf("Comando invalido!\n");
            tocarSom(2);
            continue;
        }

        // Valida movimento
        int resultado = validarMovimento(labirinto, novoX, novoY);

        if (resultado == 1)
        {
            x = novoX;
            y = novoY;
            movimentos++;
            pontos += 5;
            tocarSom(1);
        }
        else if (resultado == -1)
        {
            printf("\n Voce caiu em um buraco! -10 pontos!\n");
            x = novoX;
            y = novoY;
            movimentos++;
            pontos -= 10;
            tocarSom(5);
            Sleep(500);
        }
        else
        {
            printf("Movimento invalido! Parede ou fora dos limites!\n");
            pontos -= 5;
            tocarSom(2);
            Sleep(500);
        }

        // Impede pontuação negativa
        if (pontos < 0) pontos = 0;
    }

    printf("\n=== Fim do jogo ===\n");
    printf("Movimentos: %d | Pontos: %d\n", movimentos, pontos);

    return 0;
}
