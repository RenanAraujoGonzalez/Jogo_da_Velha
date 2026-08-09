#include <stdio.h>
#include "logicas.h"
#include <ncurses.h>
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
int mat[][3] = {
    {0, 0, 0},
    {0, 0, 0},
    {0, 0, 0}
};
int coords[] = {0, 0};
botao B1, B2, B3, B4, B5, B6, B7, B8, B9;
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
    int vitoria;
    for(int i = 0; i < 3; i++){ //Verificação horizontal
        vitoria = 1;
        for(int j = 0; j < 3; j++){
            if(tab[i][j] != jog){
                vitoria = 0;
                break;
            }
        }
        if(vitoria) return 1;
    }
    for(int i = 0; i < 3; i++){ //Verificação horizontal
        vitoria = 1;
        for(int j = 0; j < 3; j++){
            if(tab[j][i] != jog){
                vitoria = 0;
                break;
            }
        }
        if(vitoria) return 1;
    }
    vitoria = 1;
    for(int i = 0; i < 3; i++){ // Diagonal Principal
        if(tab[i][i] != jog){
            vitoria = 0;
            break;
        }
    }
    if(vitoria) return 1;
    vitoria = 1;
    for(int i = 0; i < 3; i++){ // Diagonal Secundaria
        if(tab[i][2 - i] != jog){
            vitoria = 0;
            break;
        }
    }
    if(vitoria) return 1;
    return 0;
}
int verf_empate(int tab[3][3]){
    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if(tab[i][j] == 0)
                return 0;
        }
    }
    return 1;
}
void criarbotoes(int LC, int CC){
    B1.y = LC - 8; B1.x = CC - 8; B2.y = LC - 8; B2.x = CC - 2; B3.y = LC - 8; B3.x = CC + 4;
    B4.y = LC - 2; B4.x = CC - 8; B5.y = LC - 2; B5.x = CC - 2; B6.y = LC - 2; B6.x = CC + 4;
    B7.y = LC + 4; B7.x = CC - 8; B8.y = LC + 4; B8.x = CC - 2; B9.y = LC + 4; B9.x = CC + 4;
}
int botoes(int y, int x){
    if(y >= B1.y && y < B1.y + 5 && x >= B1.x && x < B1.x + 5){
        coords[0] = 0; coords[1] = 0; return 1;
    }
    if(y >= B2.y && y < B2.y + 5 && x >= B2.x && x < B2.x + 5){
        coords[0] = 0; coords[1] = 1; return 1;
    }
    if(y >= B3.y && y < B3.y + 5 && x >= B3.x && x < B3.x + 5){
        coords[0] = 0; coords[1] = 2; return 1;
    }
    if(y >= B4.y && y < B4.y + 5 && x >= B4.x && x < B4.x + 5){
        coords[0] = 1; coords[1] = 0; return 1;
    }
    if(y >= B5.y && y < B5.y + 5 && x >= B5.x && x < B5.x + 5){
        coords[0] = 1; coords[1] = 1; return 1;
    }
    if(y >= B6.y && y < B6.y + 5 && x >= B6.x && x < B6.x + 5){
        coords[0] = 1; coords[1] = 2; return 1;
    }
    if(y >= B7.y && y < B7.y + 5 && x >= B7.x && x < B7.x + 5){
        coords[0] = 2; coords[1] = 0; return 1;
    }
    if(y >= B8.y && y < B8.y + 5 && x >= B8.x && x < B8.x + 5){
        coords[0] = 2; coords[1] = 1; return 1;
    }
    if(y >= B9.y && y < B9.y + 5 && x >= B9.x && x < B9.x + 5){
        coords[0] = 2; coords[1] = 2; return 1;
    }
    return 0;
}
int modtab(int mat[3][3], int jogador, int coords[]){
    int i = coords[0], j = coords[1];
    if(mat[i][j] != 0){
        return 0;
    }
    else{
        mat[i][j] = jogador;
        return 1;
    }
}
