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
int finalizarvencendo(int tab[][3], int maquina){ //Melhor jogada
    int LinVazia, ColVazia, cont = 0, i, j;
    for(i = 0; i < 3; i++){ //Verificação Horizontal
        for(j = 0; j < 3; j++){
            if(tab[i][j] == 0){
                cont++;
                LinVazia = i;
                ColVazia = j;
            }
            if(tab[i][j] != 0 && tab[i][j] != maquina){
                cont = 0;
                goto PULA;
            }
        }
        if(cont == 1){
            tab[LinVazia][ColVazia] = maquina;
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
            if(tab[j][i] != 0 && tab[j][i] != maquina){
                cont = 0;
                goto PULA;
            }
        }
        if(cont == 1){
            tab[LinVazia][ColVazia] = maquina;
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
        if(tab[i][i] != 0 && tab[i][i] != maquina){
            cont = 0;
            goto PULA;
        }
    }
    if(cont == 1){
        tab[LinVazia][ColVazia] = maquina;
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
        if(tab[i][2 - i] != 0 && tab[i][2 - i] != maquina){
            cont = 0;
            goto PULA;
        }
    }
    if(cont == 1){
        tab[LinVazia][ColVazia] = maquina;
        return 1;
    }
    PULA:
    return 0;
}
int BloquearVitoria(int tab[][3], int maquina){ //Melhor jogada
    int LinVazia, ColVazia, cont = 0, i, j, jogador;
    jogador = (maquina == 1) ? 2 : 1;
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
            tab[LinVazia][ColVazia] = maquina;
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
            tab[LinVazia][ColVazia] = maquina;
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
        tab[LinVazia][ColVazia] = maquina;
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
        tab[LinVazia][ColVazia] = maquina;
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
        return 4;
    if(Lmaq == 0 && Cmaq == 0){
        if((Ljog == 0 && Cjog == 1) || (Ljog == 1 && Cjog == 0))
            return 1;
        if((Ljog == 0 && Cjog == 2) || (Ljog == 2 && Cjog == 0))
            return 2;
        if(Ljog == 2 && Cjog == 2)
            return 3;
    }
    if(Lmaq == 0 && Cmaq == 2){
        if((Ljog == 0 && Cjog == 1) || (Ljog == 1 && Cjog == 2))
            return 1;
        if((Ljog == 0 && Cjog == 0) || (Ljog == 2 && Cjog == 2))
            return 2;
        if(Ljog == 2 && Cjog == 0)
            return 3;
    }
    if(Lmaq == 2 && Cmaq == 0){
        if((Ljog == 2 && Cjog == 1) || (Ljog == 1 && Cjog == 0))
            return 1;
        if((Ljog == 0 && Cjog == 0) || (Ljog == 2 && Cjog == 2))
            return 2;
        if(Ljog == 0 && Cjog == 2)
            return 3;
    }
    if(Lmaq == 2 && Cmaq == 2){
        if((Ljog == 2 && Cjog == 1) || (Ljog == 1 && Cjog == 2))
            return 1;
        if((Ljog == 2 && Cjog == 0) || (Ljog == 0 && Cjog == 2))
            return 2;
        if(Ljog == 0 && Cjog == 0)
            return 3;
    }
    
}
/*       
maq 0,0: 0,1; 1,0; 0,2; 2,0
maq 0,2: 0,1; 1,2; 0,0; 2,2
maq 2,0: 2,1; 1,0; 0,0; 2,2 
maq 2,2: 2,1; 1,2; 2,0; 0,2*/
//Caso1
//finalizarvencendo
//Caso1pt2
//finalizarvencendo

int Caso1(int tab[][3], int maquina){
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
    if(Lmaq == 0 && Cmaq == 0){
        if(Ljog == 0 && Cjog == 1)
            tab[2][0] = maquina;
        else
            tab[0][2] = maquina;
        return 1;
    }
    else if(Lmaq == 0 && Cmaq == 2){
        if(Ljog == 0 && Cjog == 1)
            tab[2][2] = maquina;
        else
            tab[0][0] = maquina;
        return 2;
    }
    else if(Lmaq == 2 && Cmaq == 0){
        if(Ljog == 1 && Cjog == 0)
            tab[2][2] = maquina;
        else
            tab[0][0] = maquina;
        return 3;
    }
    else{
        if(Ljog == 1 && Cjog == 2)
            tab[2][0] = maquina;
        else
            tab[0][2] = maquina;
        return 4;
    }
}
void Caso1PT2(int tab[][3], int maquina, int caso){
    if(caso == 1)
        tab[2][2] = maquina;
    else if(caso == 2)
        tab[2][0] = maquina;
    else if(caso == 3)
        tab[0][2] = maquina;
    else
        tab[0][0] = maquina;
}
//Caso2, finalizarvencendo, caso2pt2, finalizarvencendo
int Caso2(int tab[][3], int maquina){
    int jogador = (maquina == 1) ? 2 : 1;
    int Ljog, Cjog, Lmaq, Cmaq, Lmaq2, Cmaq2, i, j;
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == jogador){
                Ljog = i;
                Cjog = j;
            }
            if(tab[i][j] == jogador){
                Lmaq = i;
                Cmaq = j;
            }
        }
    }
    
    Lmaq2 = (Ljog == 0) ? 2 : 0;
    Cmaq2 = (Cjog == 0) ? 2 : 0;
    tab[Lmaq2][Cmaq2] = maquina;
    if(Lmaq == 0 && Cmaq == 0)
        return 1;
    else if(Lmaq == 0 && Cmaq == 2)
        return 2;
    else if(Lmaq == 2 && Cmaq == 0)
        return 3;
    else
        return 4;
}
void Caso2PT2(int tab[][3], int maquina, int caso){
    if(caso == 1)
        tab[2][2] = maquina;
    else if(caso == 2)
        tab[2][0] = maquina;
    else if(caso == 3)
        tab[0][2] = maquina;
    else
        tab[0][0] = maquina;
}
int Caso3(int tab[][3], int maquina){
    int jogador = (maquina == 1) ? 2 : 1;
    int Ljog, Cjog, i, j;
    int chance = rand() % 2;
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == jogador){
                Ljog = i;
                Cjog = j;
            }
        }
    }
    if(Ljog == 0 && Cjog == 0){
        if(chance < 1){
            tab[0][2] = maquina;
            return 1;
        }
        else{
            tab[2][0] = maquina;
            return 2;
        }
    }
    else if(Ljog == 0 && Cjog == 2){
        if(chance < 1){
            tab[0][0] = maquina;
            return 3;
        }
        else{
            tab[2][2] = maquina;
            return 4;
        }
    }
    else if(Ljog == 2 && Cjog == 0)
        if(chance < 1){
            tab[0][0] = maquina;
            return 3;
        }
        else{
            tab[2][2] = maquina;
            return 4;
        }
    else
        if(chance < 1){
            tab[0][2] = maquina;
            return 1;
        }
        else{
            tab[2][0] = maquina;
            return 2;
        }
}
void Caso3PT2(int tab[][3], int maquina, int caso){
    if(caso == 1)
        tab[2][0] = maquina;
    else if(caso == 2)
        tab[0][2] = maquina;
    else if(caso == 3)
        tab[2][2] = maquina;
    else 
        tab[0][0] = maquina;    
}
int Caso4(int tab[][3], int maquina){
    int Lmaq, Cmaq, Lmaq2, Cmaq2, i, j;
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == maquina){
                Lmaq = i;
                Cmaq = j;
            }
        }
    }
    Lmaq2 = (Lmaq == 0) ? 2 : 0;
    Cmaq2 = (Cmaq == 0) ? 2 : 0;
    tab[Lmaq2][Cmaq2] = maquina;
    if(Lmaq == 0 && Cmaq == 0)
        return 1;
    else if(Lmaq == 0 && Cmaq == 2)
        return 2;
    else if(Lmaq == 2 && Cmaq == 0)
        return 3;
    else
        return 4;
}
int Caso4PT2(int tab[][3], int maquina, int caso){
    int jogador = (maquina == 1) ? 2 : 1;
    if(caso == 1){
        if(tab[0][2] == jogador)
            tab[2][0] = maquina;
        else if(tab[2][0] == jogador)
            tab[0][2] = maquina;
        else
            BloquearVitoria(tab, maquina);
    }
    else if(caso == 2){
        if(tab[0][0] == jogador)
            tab[2][2] = maquina;
        else if(tab[2][2] == jogador)
            tab[0][0] = maquina;
        else
            BloquearVitoria(tab, maquina);
    }
    else if(caso == 3){
        if(tab[0][0] == jogador)
            tab[2][2] = maquina;
        else if(tab[2][2] == jogador)
            tab[0][0] = maquina;
        else
            BloquearVitoria(tab, maquina);
    }
    else{
        if(tab[0][2] == jogador)
            tab[2][0] = maquina;
        else if(tab[2][0] == jogador)
            tab[0][2] = maquina;
        else
            BloquearVitoria(tab, maquina);
    }
}


