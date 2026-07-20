#include <stdio.h>
#include <ncurses.h>
typedef struct{
    int y, x, h, w;
} botao;
botao B0, B1, B2, B3, B4, B5, B6, B7, B8, B9;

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
// O == 0, X == 1
int verf_vitoria(int tab[3][3], int jog){
    int vitoria = 1;
    for(int i = 0; i < 3; i++){ //linha
        for(int j = 0; j < 3; j++){
            if(tab[i][j] != jog){
                vitoria = 0;
                break;
            }
        }
        if(vitoria) return 1;
    }
    vitoria = 1;
    for(int i = 0; i < 3; i++){ //linha
        for(int j = 0; j < 3; j++){
            if(tab[j][i] != jog){
                vitoria = 0;
                break;
            }
        }
        if(vitoria) return 1;
    }
    vitoria = 1;
    for(int i = 0; i < 3; i++){
        if(tab[i][i] != jog){
            vitoria = 0;
            break;
        }
    }
    if(vitoria) return 1;
    vitoria = 1;
    for(int i = 0; i < 3; i++){
        if(tab[i][2 - i] != jog){
            vitoria = 0;
            break;
        }
    }
    if(vitoria) return 1;
    return 0;
}
void partida(void){

}


