#include <stdio.h>
#include <ncurses.h>
char *LX[];
char *tab[];
char *tabv[];
char *LO[];
typedef struct{
    int y, x;
} botao;
botao B1, B2, B3, B4, B5, B6, B7, B8, B9;
int mat[][3] = {
    {1, 2, 1},
    {0, 0, 2},
    {2, 1, 0}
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
int main(){
    initscr();
    int LC = LINES / 2, CC = COLS / 2;
    B1.y = LC - 8; B1.x = CC - 8; B2.y = LC - 8; B2.x = CC - 2; B3.y = LC - 8; B3.x = CC + 4;
    B4.y = LC - 2; B4.x = CC - 8; B5.y = LC - 2; B5.x = CC - 2; B6.y = LC - 2; B6.x = CC + 4;
    B7.y = LC + 4; B7.x = CC - 8; B8.y = LC + 4; B8.x = CC - 2; B9.y = LC + 4; B9.x = CC + 4;
    printw("%d %d", LINES, COLS);
    desenhartab(mat, LC, CC);
    refresh();
    getch();
    endwin();
}

int botoes(int y, int x){
    if(y >= B1.y && y < B1.y + 5 && x >= B1.x && x < B1.x + 5)
        return 1;
    if(y >= B2.y && y < B2.y + 5 && x >= B2.x && x < B2.x + 5)
        return 2;
    if(y >= B3.y && y < B3.y + 5 && x >= B3.x && x < B3.x + 5)
        return 3;
    if(y >= B4.y && y < B4.y + 5 && x >= B4.x && x < B4.x + 5)
        return 4;
    if(y >= B5.y && y < B5.y + 5 && x >= B5.x && x < B5.x + 5)
        return 5;
    if(y >= B6.y && y < B6.y + 5 && x >= B6.x && x < B6.x + 5)
        return 6;
    if(y >= B7.y && y < B7.y + 5 && x >= B7.x && x < B7.x + 5)
        return 7;
    if(y >= B8.y && y < B8.y + 5 && x >= B8.x && x < B8.x + 5)
        return 8;
    if(y >= B9.y && y < B9.y + 5 && x >= B9.x && x < B9.x + 5)
        return 9;
    return 0;
}
char *tab[] = {
    "===================",
    "|00000|00000|00000|",
    "|00000|00000|00000|",
    "|00000|00000|00000|",
    "|00000|00000|00000|",
    "|00000|00000|00000|",
    "|-----|-----|-----|",
    "|00000|00000|00000|",
    "|00000|00000|00000|",
    "|00000|00000|00000|", 
    "|00000|00000|00000|",
    "|00000|00000|00000|",
    "|-----|-----|-----|",
    "|00000|00000|00000|",
    "|00000|00000|00000|",
    "|00000|00000|00000|",
    "|00000|00000|00000|",
    "|00000|00000|00000|",
    "==================="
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
/*i = 0, j = 0; i = 0, c = 1; i = 0, j = 2;
LC - 8, CC - 8; LC - 8, CC - 2, LC - 8, CC + 4;
LC - 2, CC - 8; LC - 2, CC - 2; LC - 2, CC + 4;
LC + 4, CC - 8; LC + 4, CC - 2; LC + 4, CC + 4;

f(x) = ax + b;
-8 = a * 0 + b;
b = - 8
-2 = a * 1 + b;
a = 6
4 = a * 2 + b;
f(x) = 6 * x - 8*/