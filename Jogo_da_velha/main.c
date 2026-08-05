#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include "logicas.h"
#include "usuario.h"
#include "maquina.h"
typedef struct{
    int y, x;
} botao;
int main(){
    int modo;
    srand(time(NULL));
    printf("Qual modo de jogo voce quer jogar?\n");
    printf("Usuario x Usuario digite 1\n");
    printf("Usuario x Maquina digite 0\n");
    scanf("%d", &modo);
    if(modo == 1)
        MODO1();
    else if(modo == 0){
        printf("Qual dificuldade: Facil(1); Medio(2); Dificil(3); Impossivel(4): ");
        scanf("%d", &modo);
        MODO2(modo);
    }
    else
        printf("Modo de jogo invalido");
    return 0;
}