#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
typedef struct{
    int y, x, h, w;
} botao;
int main(){
    int modo;
    botao B0, B1, B2, B3, B4, B5, B6, B7, B8, B9;
    B0.
    printf("Qual modo de jogo voce quer jogar?\n");
    printf("Usuario x Usuario digite 1\n");
    printf("Usuario x Maquina digite 0\n");
    scanf("%d", &modo);
    if(modo == 1)
        MODO1();
    else if(modo == 0)
        printf("Qual dificuldade: Facil(1); Medio(2); Dificil(3): ");
        scanf("%d", &modo);
        MODO2(modo);
    else
        printf("Modo de jogo invalido");
    return 0;
}