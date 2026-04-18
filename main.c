// Desenvolvido por: Alessandro João Brassanini
// Atualizado por: Maikon Liniker Araujo de Souza
// Data de desenvolvimento: 04 de Dezembro de 2023
// Data de atualização: 11 de Novembro de 2025
// Data de atualização: 16 de Abril de 2026

/*
Melhorias:
01 - Mudança no tamanho de 5x5 para 20x20
02 - Troca dos emojis de jogador, parede e saida
03 - Recursos de som
04 - Contador de passos e movimentos
05 - Sistema de pontos
06 - Armadilhas
07 - Uso de procedimentos e funções
08 - Coordenadas do jogador
09 - Cores no jogo
*/

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <windows.h>

#define N 20

#define COR_PADRAO 7
#define COR_JOGADOR 14
#define COR_PAREDE 12
#define COR_SAIDA 10
#define COR_BURACO 9
#define COR_TEXTO 1

// Exibe o labirinto com cores
void mostrarLabirinto(int labirinto[N][N], int x, int y)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            if (i == x && j == y)
            {
                SetConsoleTextAttribute(hConsole, COR_JOGADOR);
                printf("@ ");
            }
            else if (labirinto[i][j] == 1)
            {
                SetConsoleTextAttribute(hConsole, COR_PAREDE);
                printf("x ");
            }
            else if (labirinto[i][j] == -1)
            {
                SetConsoleTextAttribute(hConsole, COR_SAIDA);
                printf("O ");
            }
            else if (labirinto[i][j] == -2)
            {
                SetConsoleTextAttribute(hConsole, COR_BURACO);
                printf("# ");
            }
            else if (labirinto[i][j] == -3)
           {
             SetConsoleTextAttribute(hConsole, 10); // roxo
             printf("X ");
           }

            else
            {
                SetConsoleTextAttribute(hConsole, COR_PADRAO);
                printf(". ");
            }
        }
        printf("\n");
    }

    SetConsoleTextAttribute(hConsole, COR_PADRAO);
}

// Valida o movimento (1=caminho, 0=parede, -1=buraco)
int validarMovimento(int labirinto[N][N], int novoX, int novoY)
{
    if (novoX < 0 || novoX >= N || novoY < 0 || novoY >= N)
        return 0; // fora do mapa
    if (labirinto[novoX][novoY] == 1)
        return 0; // parede
    if (labirinto[novoX][novoY] == -2)
        return -1; // buraco
    return 1; // movimento válido
}

// Exibe informações do jogador
void mostrarInfo(int movimentos, int pontos, int x, int y)
{
    printf("=== Jogo do Labirinto 10x10 ===\n");
    printf("Use W/A/S/D para mover-se | Objetivo: 'O'\n");
    printf("------------------------------------------\n");
    printf("Movimentos: %d | Pontos: %d |\nPosicao: Linha %d  Coluna %d\n\n",
           movimentos, pontos, x + 1, y + 1);
}

// Efeitos sonoros
void tocarSom(int tipo)
{
    switch (tipo)
    {
    case 1: Beep(750, 100); break; // válido
    case 2: Beep(400, 300); break; // parede
    case 3: // vitória
        Beep(1000, 300); Beep(1500, 300); Beep(2000, 400);
        break;
   case 4: // bônus vitória estilo Ayrton Senna
{
    // Frequências aproximadas do Tema da Vitória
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
        Beep(600, 200); Beep(300, 200);
        break;
    }
}
int main()
{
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


    int x = 0, y = 0;
    char comando;
    int jogando = 1;
    int movimentos = 0;
    int pontos = 100;

    while (jogando)
    {
        system("cls");
        mostrarInfo(movimentos, pontos, x, y);
        mostrarLabirinto(labirinto, x, y);

        // Verifica vitória
        if (labirinto[x][y] == -1)
        {
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), COR_SAIDA);
            printf("\n Parabens! Voce encontrou a saida! \n");
            SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), COR_TEXTO);
            printf("Total de movimentos: %d\n", movimentos);
            printf("Pontuacao final: %d\n", pontos);

            // Vitória
            tocarSom(3);
            if (pontos >= 150)
            {
                printf("\n VITORIA PERFEITA! \n");
                tocarSom(4);
            }
            break;
        }
        if (labirinto[x][y] == -3)
{
    printf("\n Voce encontrou uma FALSA saída!\n");
    tocarSom(5);
    pontos = 0;
    break;
}

        printf("\nDigite seu movimento (W/A/S/D): ");
        scanf(" %c", &comando);
        comando = toupper(comando);

        int novoX = x, novoY = y;

        if      (comando == 'W') novoX--;
        else if (comando == 'S') novoX++;
        else if (comando == 'A') novoY--;
        else if (comando == 'D') novoY++;
        else
        {
            printf("Comando invalido!\n");
            tocarSom(2);
            continue;
        }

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

        if (pontos < 0) pontos = 0;
    }

    printf("\n=== Fim do jogo ===\n");
    printf("Movimentos: %d | Pontos: %d\n", movimentos, pontos);

    return 0;
}
