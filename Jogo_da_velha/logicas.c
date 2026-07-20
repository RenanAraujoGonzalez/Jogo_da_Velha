#include <stdio.h>
#include <ncurses.h>
typedef struct{
    int y, x, h, w;
} botao;
botao B0, B1, B2, B3, B4, B5, B6, B7, B8, B9;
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
char *tabv[] = {
    "===================",
    "|     |     |     |",
    "|     |     |     |",
    "|     |     |     |",
    "|     |     |     |",
    "|     |     |     |",
    "|-----|-----|-----|",
    "|     |     |     |",
    "|     |     |     |",
    "|     |     |     |",
    "|     |     |     |",
    "|     |     |     |",
    "|-----|-----|-----|",
    "|     |     |     |",
    "|     |     |     |",
    "|     |     |     |",
    "|     |     |     |",
    "|     |     |     |",
    "==================="
};
void desenhar(int y, int x, int n, char *fig[]){
    for(int i = 0; i < n; i++){
        mvprintw(y + i, x, "%s", fig[i]);
    }
}
void desenhartab(int mat[3][3], int LC, int CC){
    int y, x;
    desenhar(LC - 9, CC - 9, 19, tabv);
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if(mat[i][j] == 1){
                y = 6 * i - 8;
                x = 6 * j - 8;
                desenhar(LC + y, CC + x, 5, LO);
            }
            if(mat[i][j] == 2){
                y = 6 * i - 8;
                x = 6 * j - 8;
                desenhar(LC + y, CC + x, 5, LX);
            }
        }
    }
}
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


