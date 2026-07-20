#include <stdio.h>
#include <ncurses.h>
void view(char tab[][3], int n){
    printf("=======");
    for(int i = 0; i < n; i++){
        for(int j = 0; j < 3; j++)
            printf("|%c", tab[i][j]);
        printf("|\n");
    }
    printf("=======");
}
char *LX[] = {
    "X   X",
    " X X ",
    "  X  ",
    " X X ",
    "X   X"
};
char *LO[] = {
    " OOO ",
    "Oo oO",
    "O   O",
    "Oo oO",
    " OOO "
};
void desenhar(int x, int y, char jogador){
    if(jogador == 'X'){
        mvaddch(y + 0, x + 0, 'X');
    }
}




