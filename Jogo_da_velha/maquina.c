#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include "logicas.h"
#include "usuario.h"
void MODO2(int dificuldade){
    int JA, MJ;
    if(dificuldade == 1){
        JA = 70; MJ = 30;
    }
    else if(dificuldade == 2){
        JA = 50; MJ = 50;
    }
    else{
        JA = 30; MJ = 70;
    }

}
int finalizarvencendo(int tab[][3], int jogador){ //Melhor jogada
    int LinVazia, ColVazia, cont = 0, i, j;
    for(i = 0; i < 3; i++){ //Verificação Horizontal
        for(j = 0; j < 3; j++){
            if(tab[i][j] == 0){
                cont++;
                LinVazia = i;
                ColVazia = j;
            }
            if(tab[i][j] != 0 && tab[i][j] != jogador){
                cont = 0;
                goto PULA;
            }
        }
        if(cont == 1){
            tab[LinVazia][ColVazia] = jogador;
            return 1;
        }
        PULA:
    }
    cont = 0;
    for(i = 0; i < 3; i++){ // Verificação Vertical
        for(j = 0; j < 3; j++){
            if(tab[j][i] == 0){
                cont++;
                LinVazia = j;
                ColVazia = i;
            }
            if(tab[j][i] != 0 && tab[j][i] != jogador){
                cont = 0;
                goto PULA;
            }
        }
        if(cont == 1){
            tab[LinVazia][ColVazia] = jogador;
            return 1;
        }
        PULA:
    }
    cont = 0;

    for(i = 0; i < 3; i++){ // Verificação Diagonal Principal
        if(tab[i][i] == 0){
            cont++;
            LinVazia = i;
            ColVazia = i;
        }
        if(tab[i][i] != 0 && tab[i][i] != jogador){
            cont = 0;
            goto PULA;
        }
    }
    if(cont == 1){
        tab[LinVazia][ColVazia] = jogador;
        return 1;
    }
    PULA:
    cont = 0;
    for(i = 0; i < 3; i++){ // Verifficação Diagonal Secundaria
        if(tab[i][2 - i] == 0){
            cont++;
            LinVazia = i;
            ColVazia = 2 - i;
        }
        if(tab[i][2 - i] != 0 && tab[i][2 - i] != jogador){
            cont = 0;
            goto PULA;
        }
    }
    if(cont == 1){
        tab[LinVazia][ColVazia] = jogador;
        return 1;
    }
    PULA:
    return 0;
}
int BloquearVitoria(int tab[][3], int jogador){ //Melhor jogada
    int LinVazia, ColVazia, cont = 0, i, j, jogadver;
    jogadver = (jogador == 1) ? 2 : 1;
    for(i = 0; i < 3; i++){ //Verificação Horizontal
        for(j = 0; j < 3; j++){
            if(tab[i][j] == 0){
                cont++;
                LinVazia = i;
                ColVazia = j;
            }
            if(tab[i][j] != 0 && tab[i][j] != jogadver){
                cont = 0;
                goto PULA;
            }
        }
        if(cont == 1){
            tab[LinVazia][ColVazia] = jogador;
            return 1;
        }
        PULA:
    }
    cont = 0;
    for(i = 0; i < 3; i++){ // Verificação Vertical
        for(j = 0; j < 3; j++){
            if(tab[j][i] == 0){
                cont++;
                LinVazia = j;
                ColVazia = i;
            }
            if(tab[j][i] != 0 && tab[j][i] != jogadver){
                cont = 0;
                goto PULA;
            }
        }
        if(cont == 1){
            tab[LinVazia][ColVazia] = jogador;
            return 1;
        }
        PULA:
    }
    cont = 0;

    for(i = 0; i < 3; i++){ // Verificação Diagonal Principal
        if(tab[i][i] == 0){
            cont++;
            LinVazia = i;
            ColVazia = i;
        }
        if(tab[i][i] != 0 && tab[i][i] != jogadver){
            cont = 0;
            goto PULA;
        }
    }
    if(cont == 1){
        tab[LinVazia][ColVazia] = jogador;
        return 1;
    }
    PULA:
    cont = 0;
    for(i = 0; i < 3; i++){ // Verifficação Diagonal Secundaria
        if(tab[i][2 - i] == 0){
            cont++;
            LinVazia = i;
            ColVazia = 2 - i;
        }
        if(tab[i][2 - i] != 0 && tab[i][2 - i] != jogadver){
            cont = 0;
            goto PULA;
        }
    }
    if(cont == 1){
        tab[LinVazia][ColVazia] = jogador;
        return 1;
    }
    PULA:
    return 0;
}
int melhoresjogadas(void){
    if(finalizarvencendo) return 1;
    if(BloquearVitoria) return 1;
}
int MaquinaComeca(int tab[][3], int maquina){ // Melhor Jogada
    int canto = rand() % 4;
    switch (canto){
    case 0:
        tab[0][0] = maquina;
        break;
    case 1:
        tab[0][2] = maquina;
        break;
    case 2:
        tab[2][0] = maquina;
        break;
    case 3:
        tab[2][2] = maquina;
        break;   
    default:
        break;
    }
    return 1;
}
int VerJogIniUSU(int tab[][3], int maquina){
    int jogador = (maquina == 1) ? 2 : 1;
    int Lmaq, Cmaq, Ljog, Cjog, i, j;
    for(i = 0;  i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == maquina){
                Lmaq = i;
                Cmaq = j;
            }
            if(tab[i][j] == jogador){
                Ljog = i;
                Cjog = j;
            }
        }
    }
    if(Ljog == 1 && Cjog == 1)
        return 13;
    if(Lmaq == 0 && Cmaq == 0){
        if((Ljog == 0 && Cjog == 1) || (Ljog == 1 && Cjog == 0))
            return 1;
        if((Ljog == 0 && Cjog == 2) || (Ljog == 2 && Cjog == 0))
            return 5;
        if(Ljog == 2 && Cjog == 2)
            return 9;
    }
    if(Lmaq == 0 && Cmaq == 2){
        if((Ljog == 0 && Cjog == 1) || (Ljog == 1 && Cjog == 2))
            return 2;
        if((Ljog == 0 && Cjog == 0) || (Ljog == 2 && Cjog == 2))
            return 6;
        if(Ljog == 2 && Cjog == 0)
            return 10;
    }
    if(Lmaq == 2 && Cmaq == 0){
        if((Ljog == 2 && Cjog == 1) || (Ljog == 1 && Cjog == 0))
            return 3;
        if((Ljog == 0 && Cjog == 0) || (Ljog == 2 && Cjog == 2))
            return 7;
        if(Ljog == 0 && Cjog == 2)
            return 11;
    }
    if(Lmaq == 2 && Cmaq == 2){
        if((Ljog == 2 && Cjog == 1) || (Ljog == 1 && Cjog == 2))
            return 4;
        if((Ljog == 2 && Cjog == 0) || (Ljog == 0 && Cjog == 2))
            return 8;
        if(Ljog == 0 && Cjog == 0)
            return 12;
    }
    
}
/*
maq 0,0: 0,1; 1,0; 0,2; 2,0
maq 0,2: 0,1; 1,2; 0,0; 2,2
maq 2,0: 2,1; 1,0; 0,0; 2,2 
maq 2,2: 2,1; 1,2; 2,0; 0,2*/
int Caso1234(int tab[][3], int maquina, int caso){
    int jogador = (maquina == 1) ? 2 : 1;
    int Lmaq, Cmaq, Ljog, Cjog, i, j;
    switch (caso){
    case 1:
        /* code */
        break;
    case 2:
        /* code */
        break;
    case 3:
        /* code */
        break;
    case 4:
        /* code */
        break;        
    default:
        break;
    }

}

