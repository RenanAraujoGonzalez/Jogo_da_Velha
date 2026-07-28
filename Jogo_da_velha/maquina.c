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
int melhoresjogadas(int comeco, int maquina, int caso, int usado, int tab[][3]){
    if(finalizarvencendo) return 1;
    if(BloquearVitoria) return 1;
    if(MelhorRandom) return 1;
}
int MJMaq_comeca(int maquina, int tab[][3], int pt){
    if(finalizarvencendo) return 1;
    if(BloquearVitoria) return 0;
    if(pt == 0){
        MaquinaComeca(tab, maquina);
        return 1;
    }
    if(pt == 1){
        int caso = VerJogIniUSU(tab, maquina);
        if(caso == 1){
            return Caso1(tab, maquina); //11, 12, 13, 14
            
        }
        else if(caso == 2){
            return Caso2(tab, maquina); // 21, 22, 23, 24
        }
        else if(caso == 3){
            return Caso3(tab, maquina); // 31, 32, 33, 34
        }
        else{
            return Caso4(tab, maquina); // 41, 42, 43, 44
        }
    }
    if(pt > 10){
        if(pt < 20){
            Caso1PT2(tab, maquina, pt);
        }
        else if(pt < 30){
            Caso2PT2(tab, maquina, pt);
        }
        else if(pt < 40){
            Caso3PT2(tab, maquina, pt);
        }
        else{
            Caso4PT2(tab, maquina, pt);
        }
    }

}
int Jogador_comeca(int jogador, int tab[][3], int pt){
    int Ljog, Cjog, Ljog2, Cjog2, i, j;
    int chance = rand() % 4;
    int maquina = (jogador == 1) ? 2 : 1;
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == jogador){
                Ljog = i;
                Cjog = j;
            }
            if(i != Ljog && j != Cjog && tab[i][j] == jogador){
                Ljog2 = i;
                Cjog2 = j;
            }
        }
    }
    if(finalizarvencendo(tab, maquina))
        return 0;
    if(BloquearVitoria(tab, maquina))
        return 0;
    if(pt == 1)    
        if((Ljog == 0 && Cjog == 0) || (Ljog == 0 && Cjog == 2) || (Ljog == 2 && Cjog == 0) || (Ljog == 2 && Cjog == 2)){
            tab[1][1] = maquina;
            return 2;
        }
    if(pt == 2){
        int auxl = (Ljog == 0) ? 2 : 0;
        int auxc = (Cjog == 0) ? 2 : 0;
        if(Ljog2 == auxl && Cjog2 == auxc){ // Caso em que o jogador continua a jogada do caso 4                   
            if(chance < 1)
                tab[0][1] = maquina;
            else if(chance < 2)
                tab[1][0] = maquina;
            else if(chance < 3)
                tab[2][1] = maquina;
            else
                tab[1][2] = maquina;
            return 0;
            }
        
    }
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
        return 11;
    }
    else if(Lmaq == 0 && Cmaq == 2){
        if(Ljog == 0 && Cjog == 1)
            tab[2][2] = maquina;
        else
            tab[0][0] = maquina;
        return 12;
    }
    else if(Lmaq == 2 && Cmaq == 0){
        if(Ljog == 1 && Cjog == 0)
            tab[2][2] = maquina;
        else
            tab[0][0] = maquina;
        return 13;
    }
    else{
        if(Ljog == 1 && Cjog == 2)
            tab[2][0] = maquina;
        else
            tab[0][2] = maquina;
        return 14;
    }
}
void Caso1PT2(int tab[][3], int maquina, int caso){
    if(caso == 11)
        tab[2][2] = maquina;
    else if(caso == 12)
        tab[2][0] = maquina;
    else if(caso == 13)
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
        return 21;
    else if(Lmaq == 0 && Cmaq == 2)
        return 22;
    else if(Lmaq == 2 && Cmaq == 0)
        return 23;
    else
        return 24;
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
            return 31;
        }
        else{
            tab[2][0] = maquina;
            return 32;
        }
    }
    else if(Ljog == 0 && Cjog == 2){
        if(chance < 1){
            tab[0][0] = maquina;
            return 33;
        }
        else{
            tab[2][2] = maquina;
            return 34;
        }
    }
    else if(Ljog == 2 && Cjog == 0)
        if(chance < 1){
            tab[0][0] = maquina;
            return 33;
        }
        else{
            tab[2][2] = maquina;
            return 34;
        }
    else
        if(chance < 1){
            tab[0][2] = maquina;
            return 31;
        }
        else{
            tab[2][0] = maquina;
            return 32;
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
        return 41;
    else if(Lmaq == 0 && Cmaq == 2)
        return 42;
    else if(Lmaq == 2 && Cmaq == 0)
        return 43;
    else
        return 44;
}
void Caso4PT2(int tab[][3], int maquina, int caso){
    int jogador = (maquina == 1) ? 2 : 1;
    if(caso == 41){
        if(tab[0][2] == jogador)
            tab[2][0] = maquina;
        else if(tab[2][0] == jogador)
            tab[0][2] = maquina;
        else
            BloquearVitoria(tab, maquina);
    }
    else if(caso == 42){
        if(tab[0][0] == jogador)
            tab[2][2] = maquina;
        else if(tab[2][2] == jogador)
            tab[0][0] = maquina;
        else
            BloquearVitoria(tab, maquina);
    }
    else if(caso == 43){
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
int MelhorRandom(int tab[][3], int maquina){
    // analisar se há possivel forca
    typedef struct{
        int trecho, lin, col;
    } local;
    int jogador = (maquina == 1) ? 2 : 1;
    int i, j, k, z = 0, w = 0, Lmaq, Cmaq, contm = 0, contj = 0, forca = 0, trecholivre = 0;
    local *v = NULL;
    local *v2 = NULL;
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == 0){
                //linha
                for(k = 0; k < 3; k++){
                    if(tab[i][k] == jogador){
                        contj++;
                        break;
                    }
                    if(tab[i][k] == maquina)
                        contm++;
                }
                if(contm != 0 && contj == 0)
                    forca++;
                //coluna
                contm = 0; 
                contj = 0;
                for(k = 0; k < 3; k++){
                    if(tab[k][j] == jogador){
                        contj++;
                        break;
                    }
                    if(tab[k][j] == maquina){
                        contm++;
                    }
                }
                if(contm != 0 && contj == 0)
                    forca++;
                //diagonal principal
                contm = 0; 
                contj = 0;
                if(i == j){
                    for(k = 0; k < 3; k++){
                        if(tab[k][k] == jogador){
                            contj++;
                            break;
                        }
                        if(tab[k][k] == maquina)
                            contm++;
                    }
                    if(contm != 0 && contj == 0)
                    forca++;
                }
                //diagonal Secundaria
                contm = 0; 
                contj = 0;
                if(i == 2 - j){
                    for(k = 0; k < 3; k++){
                        if(tab[k][2 - k] == jogador){
                            contj++;
                            break;
                        }
                        if(tab[k][2 - k] == maquina)
                            contm++;
                    }
                    if(contm != 0 && contj == 0)
                    forca++;
                } 
            }
            if(forca == 2){
                tab[i][j] = maquina;
                return 1;
            }
        }
    }
    // analisar se há local com mais trechos livres e com plms uma peca no trecho ou analisar se há local com mais trechos livres
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == 0){
                contm = 0; contj = 0;
                for(k = 0; k < 3; k++){
                    if(tab[i][k] == maquina)
                        contm++;
                    if(tab[i][k] == jogador){
                        contj++; 
                        break;
                    }
                }
                if(contj == 0 && contm != 0)
                    forca++;
                if(contj == 0 && contm == 0)
                    trecholivre++;
                contm = 0; contj = 0;
                for(k = 0; k < 3; k++){
                    if(tab[k][j] == maquina)
                        contm++;
                    if(tab[k][j] == jogador){
                        contj++; 
                        break;
                    }
                }
                if(contj == 0 && contm != 0)
                    forca++;
                if(contj == 0 && contm == 0)
                    trecholivre++;
                contm = 0; contj = 0;
                for(k = 0; k < 3; k++){
                    if(tab[k][k] == maquina)
                        contm++;
                    if(tab[k][k] == jogador){
                        contj++; 
                        break;
                    }
                }
                if(contj == 0 && contm != 0)
                    forca++;
                if(contj == 0 && contm == 0)
                    trecholivre++;
                contm = 0; contj = 0;
                for(k = 0; k < 3; k++){
                    if(tab[k][2 - k] == maquina)
                        contm++;
                    if(tab[k][2 - k] == jogador){
                        contj++; 
                        break;
                    }
                }
                if(contj == 0 && contm != 0)
                    forca++;
                if(contj == 0 && contm == 0)
                    trecholivre++;
                
                if(forca != 0 && trecholivre != 0){
                    v = realloc(v, (z + 1) * sizeof(local));
                    v[z].lin = i;
                    v[z].col = j;
                    v[z].trecho = trecholivre;
                    z++;
                }
                if(trecholivre != 0){
                    v2 = realloc(v, (w + 1) * sizeof(local));
                    v2[w].lin = i;
                    v2[w].col = j;
                    v2[w].trecho = trecholivre;
                    w++;
                }
            }
        }
    }
    int maior;
    if(v != NULL){
        maior = 0;
        for(i = 1; i < z; i++)
            if(v[i].trecho > v[maior].trecho)
                maior = i;
        tab[v[maior].lin][v[maior].col] = maquina;
        return 1;
    }
    if(v2 != NULL){
        maior = 0;
        for(i = 1; i < z; i++)
            if(v2[i].trecho > v2[maior].trecho)
                maior = i;
        tab[v2[maior].lin][v2[maior].col] = maquina;
        return 1;
    }

}
// tentar reduzir essa função para apenas uma verificação de casa
