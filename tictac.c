#include <stdio.h>

char tabuleiro[3][3]; // Declarar globalmente

void iniciacao_tabela()
{
    for(int i = 0; i < 3; i++)
    {
        for(int j = 0; j <3; j++)
        {
            tabuleiro[i][j] = ' ';
        }
    }
}

void mostrar_tabuleiro() {
    printf("\n");
    printf("    0   1   2\n");
    for(int i = 0; i < 3; i++) {
        printf("%d  ", i);
        for(int j = 0; j < 3; j++) {
            printf(" %c ", tabuleiro[i][j]);
            if(j < 2) printf("|");
        }
        printf("\n");
        if(i < 2) printf("   ---+---+---\n");
    }
    printf("\n");
}

int verificar_vitoria(char jogador)
{   
    // Linhas
    for(int i = 0; i < 3; i++)
    {
        if(tabuleiro[i][0] == jogador &&
           tabuleiro[i][1] == jogador &&
           tabuleiro[i][2] == jogador)
        {
            return 1;
        }
    }

    // Colunas
    for(int i = 0; i < 3; i++)
    {
        if(tabuleiro[0][i] == jogador &&
           tabuleiro[1][i] == jogador &&
           tabuleiro[2][i] == jogador)
        {
            return 1;
        }
    }

    // Diagonais
    if(tabuleiro[0][0] == jogador &&
       tabuleiro[1][1] == jogador &&
       tabuleiro[2][2] == jogador)
    {
        return 1;
    }

    if (tabuleiro[0][2] == jogador &&
        tabuleiro[1][1] == jogador &&
        tabuleiro[2][0] == jogador)
    {
        return 1;
    }

    return 0;
}

int verificar_empate()
{
    for(int i = 0; i <3; i++)
    {
        for(int j = 0; j < 3; j++)
        {
            if(tabuleiro[i][j] == ' ')
            {
                return 0;
            }
        }
    }
    return 1;
}

int main(int argc, char *argv[])
{
    if (argc < 3)
    {
        printf("Informe o nome dos jogadores!\n");
        printf("Ex: ./jogo Jogador1 Jogador2\n");
        return 1;
    }

    char *jogador_1 = argv[1];
    char *jogador_2 = argv[2];
    printf("Bem-vindos ao jogo, %s e %s\n", jogador_1, jogador_2);

    char simbolo = 'X';
    int linha, coluna;

    iniciacao_tabela();

    printf("Jogador 1: %s (X)\n", jogador_1);
    printf("Jogador 2: %s (O)\n\n", jogador_2);

    while(1)
    {
        mostrar_tabuleiro();

        char *nome_atual = (simbolo == 'X') ? jogador_1 : jogador_2;
        
        printf("%s (%c), digite linha e coluna: ", nome_atual, simbolo);
        scanf("%d %d", &linha, &coluna);

        if(linha < 0 || linha > 2 || coluna < 0 || coluna > 2)
        {
            printf("COORDENADAS INVÁLIDAS!\n");
            continue;
        }

        if(tabuleiro[linha][coluna] != ' ')
        {
            printf("POSIÇÃO JÁ OCUPADA!\n");
            continue;
        }

        tabuleiro[linha][coluna] = simbolo;

        if(verificar_vitoria(simbolo))
        {
            mostrar_tabuleiro();
            printf("%s venceu o jogo!\n", nome_atual);
            break;
        }

        if(verificar_empate())
        {
            mostrar_tabuleiro();
            printf("Deu velha!\n");
            break;
        }

        simbolo = (simbolo == 'X') ? 'O' : 'X';
    }
    return 0;
}
