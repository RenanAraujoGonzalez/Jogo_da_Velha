#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include "logicas.h"
#include "usuario.h"
int Lmaq, Cmaq, Lmaq2, Cmaq2, Ljog, Cjog, i, j, k;
typedef struct{
        int trecho, lin, col;
    } local;
void acharpecas(int tab[][3], int maquina){
    int jogador = (maquina == 1) ? 2 : 1;
    for(i = 0; i < 3; i++){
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
}
void MODO2(int dificuldade){
    int JA, MJ, comeco, chance, LC = LINES / 2, CC = COLS / 2;
    if(dificuldade == 1)
        JA = 70;
    else if(dificuldade == 2)
        JA = 50;
    else if(dificuldade = 3)
        JA = 30;
    else
        JA = 0;
    comeco = 1 + (rand() % 2); // 1 jogador comeca, 2 maquina comeca
    initscr();
    criarbotoes(LC, CC); // criacao dos botoes a serem clicados pelo mouse
    scrollok(stdscr, FALSE); 
    cbreak(); 
    noecho();
    keypad(stdscr, TRUE);
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
    curs_set(0);
    desenhartab(mat, LC, CC);
    refresh();
    while(1){
        if(comeco == 1){
            if(getch() != KEY_MOUSE)
            continue;    
            MEVENT event;
            if(getmouse(&event) != OK || !botoes(event.y, event.x) || !modtab(mat, comeco, coords))
                continue;
            desenhartab(mat, LC, CC);
        }
        if(comeco == 2){
            chance = rand() % 100;
            if(chance < JA){
                random(tab, )
            }
            else{

            }
        }
        if(verf_vitoria(mat, comeco)){
                char jog = (comeco == 1) ? 'O' : 'X';
                printw("O jogador %c venceu, aperte 'space' para encerrar o jogo", jog);
                while(getch() != ' ');
                break;
            }
            if(verf_empate(mat)){
                printw("Empate, aperte 'space' para encerrar o jogo");
                while(getch() != ' ');
                break;
            }
        comeco = (comeco == 2) ? 1 : 2;
    }
}
int finalizarvencendo(int tab[][3], int maquina){ //Melhor jogada
    int LinVazia, ColVazia, cont = 0;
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
        return 5;
    if(Lmaq == 0 && Cmaq == 0){
        if((Ljog == 0 && Cjog == 1) || (Ljog == 1 && Cjog == 0))
            return 1;
        if((Ljog == 0 && Cjog == 2) || (Ljog == 2 && Cjog == 0))
            return 2;
        if(Ljog == 2 && Cjog == 2)
            return 3;
        if((Ljog == 2 && Cjog == 1) || (Ljog == 1 && Cjog == 2))
            return 4;
    }
    if(Lmaq == 0 && Cmaq == 2){
        if((Ljog == 0 && Cjog == 1) || (Ljog == 1 && Cjog == 2))
            return 1;
        if((Ljog == 0 && Cjog == 0) || (Ljog == 2 && Cjog == 2))
            return 2;
        if(Ljog == 2 && Cjog == 0)
            return 3;
        if((Ljog == 1 && Cjog == 0) || (Ljog == 2 && Cjog == 1))
            return 4;
    }
    if(Lmaq == 2 && Cmaq == 0){
        if((Ljog == 2 && Cjog == 1) || (Ljog == 1 && Cjog == 0))
            return 1;
        if((Ljog == 0 && Cjog == 0) || (Ljog == 2 && Cjog == 2))
            return 2;
        if(Ljog == 0 && Cjog == 2)
            return 3;
        if((Ljog == 0 && Cjog == 1) || (Ljog == 1 && Cjog == 2))
            return 4;
    }
    if(Lmaq == 2 && Cmaq == 2){
        if((Ljog == 2 && Cjog == 1) || (Ljog == 1 && Cjog == 2))
            return 1;
        if((Ljog == 2 && Cjog == 0) || (Ljog == 0 && Cjog == 2))
            return 2;
        if(Ljog == 0 && Cjog == 0)
            return 3;
        if((Ljog == 0 && Cjog == 1) || (Ljog == 1 && Cjog == 0))
            return 4;
    }
    
}
int Caso1(int tab[][3], int maquina){
    acharpecas(tab, maquina);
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
        return 1;
    }
    else if(Lmaq == 2 && Cmaq == 0){
        if(Ljog == 1 && Cjog == 0)
            tab[2][2] = maquina;
        else
            tab[0][0] = maquina;
        return 1;
    }
    else{
        if(Ljog == 1 && Cjog == 2)
            tab[2][0] = maquina;
        else
            tab[0][2] = maquina;
        return 1;
    }
}
int Caso2(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    Lmaq2 = (Ljog == 0) ? 2 : 0;
    Cmaq2 = (Cjog == 0) ? 2 : 0;
    tab[Lmaq2][Cmaq2] = maquina;
    return 1;
}
int Caso3(int tab[][3], int maquina){
    int chance = rand() % 2;
    acharpecas(tab, maquina);
    if(Ljog == 0 && Cjog == 0)
        if(chance < 1)
            tab[0][2] = maquina;
        else
            tab[2][0] = maquina;
    else if(Ljog == 0 && Cjog == 2)
        if(chance < 1)
            tab[0][0] = maquina;
        else
            tab[2][2] = maquina;
    else if(Ljog == 2 && Cjog == 0)
        if(chance < 1)
            tab[0][0] = maquina;
        else
            tab[2][2] = maquina;
    else
        if(chance < 1)
            tab[0][2] = maquina;
        else
            tab[2][0] = maquina;
}
int Caso4(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    if(Lmaq == 0 && Cmaq == 0){
        if(Ljog == 2 && Cjog == 1)
            tab[0][2] = maquina;
        else
            tab[2][0] = maquina;
        return 1;
    }
    else if(Lmaq == 0 && Cmaq == 2){
        if(Ljog == 2 && Cjog == 1)
            tab[0][0] = maquina;
        else
            tab[2][2] = maquina;
        return 1;
    }
    else if(Lmaq == 2 && Cmaq == 0){
        if(Ljog == 1 && Cjog == 2)
            tab[0][0] = maquina;
        else
            tab[2][2] = maquina;
        return 1;
    }
    else{
        if(Ljog == 1 && Cjog == 0)
            tab[0][2] = maquina;
        else
            tab[2][0] = maquina;
        return 1;
    }
}
int Caso5(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    Lmaq2 = (Lmaq == 0) ? 2 : 0;
    Cmaq2 = (Cmaq == 0) ? 2 : 0;
    tab[Lmaq2][Cmaq2] = maquina;
    return 1;
}
int MelhorRandom(int tab[][3], int maquina){
    int jogador = (maquina == 1) ? 2 : 1;
    int chance, z = 0, w = 0, x = 0, contm = 0, contj = 0, forca = 0, trecholivre = 0;
    local *v = NULL;
    local *v2 = NULL;
    local *v3 = NULL;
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
                    v2 = realloc(v2, (w + 1) * sizeof(local));
                    v2[w].lin = i;
                    v2[w].col = j;
                    v2[w].trecho = trecholivre;
                    w++;
                }
                v3 = realloc(v3, (x + 1) * sizeof(local));
                v3[x].lin = i;
                v3[x].col = j;
            }
        }
    }
    if(forca == 2){
        tab[i][j] = maquina;
        return 1;
    }
    int maior;
    if(v != NULL){
        maior = 0;
        for(i = 1; i < z; i++)
            if(v[i].trecho > v[maior].trecho)
                maior = i;
        tab[v[maior].lin][v[maior].col] = maquina;
        free(v); free(v2); free(v3);
        return 1;
    }
    if(v2 != NULL){
        maior = 0;
        for(i = 1; i < w; i++)
            if(v2[i].trecho > v2[maior].trecho)
                maior = i;
        tab[v2[maior].lin][v2[maior].col] = maquina;
        free(v); free(v2); free(v3);
        return 1;
    }
    chance = rand() % x;
    tab[v[x].lin][v[x].col] = maquina;
    free(v); free(v2); free(v3);
    return 1;
}
int random(int tab[][3], int maquina){
    int jogador = (maquina == 1) ? 2 : 1;
    int x = 0;
    local *v = NULL;
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == 0){
                v[x + 1].lin = i;
                v[x + 1].col = j;
                x++;
            }
        }
    }
    int chance = rand() % x;
    tab[v[chance].lin][v[chance].col] = maquina;
    return 1;
}