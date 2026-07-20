#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
int main(){
    int modo;
    printf("Qual modo de jogo voce quer jogar?\n");
    printf("Usuario x Usuario digite 1\n");
    printf("Usuario x Maquina digite 0\n");
    scanf("%d", &modo);
    if(modo == 1)
        MODO1();
    else if(modo == 0)
        MODO2();
    else
        printf("Modo de jogo invalido");
    return 0;
}