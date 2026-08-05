#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <time.h>
#include "logicas.h"
#include "maquina.h"
int Lmaq, Cmaq, Lmaq2, Cmaq2, Ljog, Cjog, Ljog2, Cjog2, i, j, k;
typedef struct{
        int trecho, bloqueio, lin, col;
    } local;
void aguardar(int milissegundos) {
    clock_t inicio = clock();
    while (clock() < inicio + (milissegundos * CLOCKS_PER_SEC / 1000));
}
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
void aleatorio(int tab[][3], int maquina){
    int x = 0;
    local *v = NULL;
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == 0){
                v = realloc(v, (x + 1) * sizeof(local));
                v[x].lin = i;
                v[x].col = j;
                x++;
            }
        }
    }
    if(x == 0){
        free(v);
        return;
    }
    int chance = rand() % x;
    tab[v[chance].lin][v[chance].col] = maquina;
    free(v);
}
void MaquinaComeca(int tab[][3]){ // Melhor Jogada
    int canto = rand() % 4;
    if(canto == 0)
        tab[0][0] = 2;
    else if(canto == 1)
        tab[0][2] = 2;
    else if(canto == 2)
        tab[2][0] = 2;
    else
        tab[2][2] = 2;
}
int JIusuario(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    if(Ljog == 1 && Cjog == 1)
        return 1; // centro
    if((Ljog == 0 && Cjog == 1) || (Ljog == 1 && Cjog == 0) || (Ljog == 2 && Cjog == 1) || (Ljog == 1 && Cjog == 2))
        return 2; // cantos centrais
    else
        return 3; // cantos
}
void JIUCent(int tab [][3], int maquina){
    int chance = rand() % 4;
    if(chance < 1)
        tab[0][0] = maquina;
    else if(chance < 2)
        tab[0][2] = maquina;
    else if(chance < 3)
        tab[2][0] = maquina;
    else 
        tab[2][2] = maquina;
}
void JIUCantCent(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    int chance = rand() % 6;
    if(Ljog == 0 && Cjog == 1){
        if(chance < 1)
            tab[0][0] = maquina;
        else if(chance < 2)
            tab[0][2] = maquina;
        else if(chance < 3)
            tab[1][1] = maquina;
        else if(chance < 4)
            tab[2][0] = maquina;
        else if(chance < 5)
            tab[2][1] = maquina;
        else    
            tab[2][2] = maquina;
    }
    else if(Ljog == 1 && Cjog == 2){
        if(chance < 1)
            tab[0][0] = maquina;
        else if(chance < 2)
            tab[0][2] = maquina;
        else if(chance < 3)
            tab[1][0] = maquina;
        else if(chance < 4)
            tab[2][0] = maquina;
        else if(chance < 5)
            tab[1][1] = maquina;
        else    
            tab[2][2] = maquina;
    }
    else if(Ljog == 2 && Cjog == 1){
        if(chance < 1)
            tab[0][0] = maquina;
        else if(chance < 2)
            tab[0][2] = maquina;
        else if(chance < 3)
            tab[1][1] = maquina;
        else if(chance < 4)
            tab[2][0] = maquina;
        else if(chance < 5)
            tab[0][1] = maquina;
        else    
            tab[2][2] = maquina;
    }
    else{
        if(chance < 1)
            tab[0][0] = maquina;
        else if(chance < 2)
            tab[0][2] = maquina;
        else if(chance < 3)
            tab[1][2] = maquina;
        else if(chance < 4)
            tab[2][0] = maquina;
        else if(chance < 5)
            tab[1][1] = maquina;
        else    
            tab[2][2] = maquina;
    }
}
int JIUCant(int tab[][3], int maquina){
    tab[1][1] = maquina;
    return 1;
}
int JIUCant2(int tab[][3], int maquina){
    int jogador = (maquina == 1) ? 2 : 1;
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == jogador){
                Ljog = i;
                Cjog = j;
            }
            if(i != Ljog || j != Cjog && tab[i][j] == jogador){
                Ljog2 = i;
                Cjog2 = j;
            }
        }
    }
    if(Ljog || Cjog || Ljog2 || Cjog2)
        return 0;
    if(Ljog2 == Ljog || Cjog2 == Cjog)
        return 0;
    int chance = rand() % 4;
    if(chance < 1)
        tab[0][1] = maquina;
    else if(chance < 2)
        tab[1][2] = maquina;
    else if(chance < 2)
        tab[2][1] = maquina;
    else
        tab[1][0] = maquina;
    return 1;
}
int JIUCasos(int tab[][3], int maquina){
    int caso = JIusuario(tab, maquina);
    if(caso == 1)
        JIUCent(tab, maquina);
    else if(caso == 2) 
        JIUCantCent(tab, maquina);
    else{
        JIUCant(tab, maquina);
        return 4;
    }
    return -1;
}
int VerJogIniUSU(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    if((Lmaq == 0 && Cmaq == 0) || (Lmaq == 0 && Cmaq == 2) || (Lmaq == 2 && Cmaq == 0) || (Lmaq == 2 && Cmaq == 2))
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
    return 0;
}
void Caso1(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    if(Lmaq == 0 && Cmaq == 0){
        if(Ljog == 0 && Cjog == 1)
            tab[2][0] = maquina;
        else
            tab[0][2] = maquina;
    }
    else if(Lmaq == 0 && Cmaq == 2){
        if(Ljog == 0 && Cjog == 1)
            tab[2][2] = maquina;
        else
            tab[0][0] = maquina;
    }
    else if(Lmaq == 2 && Cmaq == 0){
        if(Ljog == 1 && Cjog == 0)
            tab[2][2] = maquina;
        else
            tab[0][0] = maquina;
    }
    else{
        if(Ljog == 1 && Cjog == 2)
            tab[2][0] = maquina;
        else
            tab[0][2] = maquina;
    }
}
void Caso2(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    Lmaq2 = (Ljog == 0) ? 2 : 0;
    Cmaq2 = (Cjog == 0) ? 2 : 0;
    tab[Lmaq2][Cmaq2] = maquina;
}
void Caso3(int tab[][3], int maquina){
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
void Caso4(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    if(Lmaq == 0 && Cmaq == 0){
        if(Ljog == 2 && Cjog == 1)
            tab[0][2] = maquina;
        else
            tab[2][0] = maquina;
    }
    else if(Lmaq == 0 && Cmaq == 2){
        if(Ljog == 2 && Cjog == 1)
            tab[0][0] = maquina;
        else
            tab[2][2] = maquina;
    }
    else if(Lmaq == 2 && Cmaq == 0){
        if(Ljog == 1 && Cjog == 2)
            tab[0][0] = maquina;
        else
            tab[2][2] = maquina;
    }
    else{
        if(Ljog == 1 && Cjog == 0)
            tab[0][2] = maquina;
        else
            tab[2][0] = maquina;
    }
}
void Caso5(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    Lmaq2 = (Lmaq == 0) ? 2 : 0;
    Cmaq2 = (Cmaq == 0) ? 2 : 0;
    tab[Lmaq2][Cmaq2] = maquina;
}
int Casos(int tab[][3], int maquina){
    int caso = VerJogIniUSU(tab, maquina);
    if(caso == 1)
        Caso1(tab, maquina);
    else if(caso == 2)
        Caso2(tab, maquina);
    else if(caso == 3)
        Caso3(tab, maquina);
    else if(caso == 4)
        Caso4(tab, maquina);
    else
        return 0;
    return 1;
}
void MelhorRandom(int tab[][3], int maquina){
    int jogador = (maquina == 1) ? 2 : 1;
    int chance, z = 0, w = 0, x = 0, contm = 0, contj = 0, forca = 0, trecholivre = 0, bloqueio = 0;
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
                if(contj != 0)
                    bloqueio++;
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
                if(contj != 0)
                    bloqueio++;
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
                if(contj != 0)
                    bloqueio++;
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
                if(contj != 0)
                    bloqueio++;
                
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
        free(v); free(v2); free(v3);
        return;
    }
    int maior = 0, maiorb = 0;
    if(v != NULL){ // Forca
        for(i = 1; i < z; i++)
            if(v[i].bloqueio != 0){
                if(v[i].bloqueio > v[maiorb].bloqueio)
                    maiorb = i;
            }
            if(v[i].trecho > v[maior].trecho)
                maior = i;
        if(v[maiorb].bloqueio != 0)
            tab[v[maiorb].lin][v[maiorb].col] = maquina;
        else
            tab[v[maior].lin][v[maior].col] = maquina;
        free(v); free(v2); free(v3);
        return;
    }
    if(v2 != NULL){
        maior = 0, maiorb = 0;
        for(i = 1; i < w; i++)
            if(v2[i].bloqueio != 0)
                if(v2[i].bloqueio > v2[i].bloqueio)
                    maiorb = i;
            if(v2[i].trecho > v2[maior].trecho)
                maior = i;
        if(v2[maiorb].bloqueio != 0)
            tab[v2[maiorb].lin][v2[maiorb].col] = maquina;
        else
            tab[v2[maior].lin][v2[maior].col] = maquina;
        free(v); free(v2); free(v3);
        return;
    }
    chance = rand() % x;
    tab[v3[x].lin][v3[x].col] = maquina;
    free(v); free(v2); free(v3);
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
                goto PULA1;
            }
        }
        if(cont == 1){
            tab[LinVazia][ColVazia] = maquina;
            return 1;
        }
        PULA1:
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
                goto PULA2;
            }
        }
        if(cont == 1){
            tab[LinVazia][ColVazia] = maquina;
            return 1;
        }
        PULA2:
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
            goto PULA3;
        }
    }
    if(cont == 1){
        tab[LinVazia][ColVazia] = maquina;
        return 1;
    }
    PULA3:
    cont = 0;
    for(i = 0; i < 3; i++){ // Verifficação Diagonal Secundaria
        if(tab[i][2 - i] == 0){
            cont++;
            LinVazia = i;
            ColVazia = 2 - i;
        }
        if(tab[i][2 - i] != 0 && tab[i][2 - i] != maquina){
            cont = 0;
            goto PULA4;
        }
    }
    if(cont == 1){
        tab[LinVazia][ColVazia] = maquina;
        return 1;
    }
    PULA4:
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
                goto pula1;
            }
        }
        if(cont == 1){
            tab[LinVazia][ColVazia] = maquina;
            return 1;
        }
        pula1:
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
                goto pula2;
            }
        }
        if(cont == 1){
            tab[LinVazia][ColVazia] = maquina;
            return 1;
        }
        pula2:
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
            goto pula3;
        }
    }
    if(cont == 1){
        tab[LinVazia][ColVazia] = maquina;
        return 1;
    }
    pula3:
    cont = 0;
    for(i = 0; i < 3; i++){ // Verifficação Diagonal Secundaria
        if(tab[i][2 - i] == 0){
            cont++;
            LinVazia = i;
            ColVazia = 2 - i;
        }
        if(tab[i][2 - i] != 0 && tab[i][2 - i] != jogador){
            cont = 0;
            goto pula4;
        }
    }
    if(cont == 1){
        tab[LinVazia][ColVazia] = maquina;
        return 1;
    }
    pula4:
    return 0;
}
void MJ(int tab[][3], int maquina){
    if(finalizarvencendo(tab, maquina)) return;
    if(BloquearVitoria(tab, maquina)) return;
    MelhorRandom(tab, maquina); 
}
void MODO2(int dificuldade){
    int JA, inicio, comeco, jogador, maquina, chance;
    initscr();
    int LC = LINES / 2, CC = COLS / 2;
    if(dificuldade == 1)
        JA = 70;
    else if(dificuldade == 2)
        JA = 50;
    else if(dificuldade == 3)
        JA = 30;
    else
        JA = 0;
    inicio =  rand() % 2; // 1 jogador comeca, 0 maquina comeca
    comeco = inicio;
    maquina = (inicio) ? 1 : 2;
    jogador = (inicio) ? 2 : 1;
    criarbotoes(LC, CC); // criacao dos botoes a serem clicados pelo mouse
    scrollok(stdscr, FALSE); 
    cbreak(); 
    noecho();
    keypad(stdscr, TRUE);
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
    curs_set(0);
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            mat[i][j] = 0;
        }
    }
    clear();
    desenhartab(mat, LC, CC);
    refresh();
    while(1){
        if(comeco){ // 1 jogador
            if(getch() != KEY_MOUSE)
            continue;    
            MEVENT event;
            if(getmouse(&event) != OK || !botoes(event.y, event.x) || !modtab(mat, jogador, coords))
                continue;
        }
        else{ // 0 maquina
            aguardar(500);
            mvprintw(0, 0, "Pensando.");
            refresh();
            aguardar(500);
            mvprintw(0, 0, "Pensando..");
            refresh();
            aguardar(500);
            mvprintw(0, 0, "Pensando...");
            refresh();
            chance = rand() % 100;
            if(chance < JA){ // Aleatorio
                aleatorio(mat, maquina);
                if(inicio == 0)
                    inicio = 2;
            }
            else{   // Melhor Jogada
                if(inicio == 0){ // jogada inicial maquina
                    MaquinaComeca(mat);
                    inicio = 2;
                }
                else if(inicio == 1){ // jogada inicial jogador
                    inicio = JIUCasos(mat, maquina);
                }
                else if(inicio == 2){
                    if(!Casos(mat, maquina))
                        MelhorRandom(mat, maquina);
                    inicio = -1;
                }
                else if(inicio == 4){
                    if(!JIUCant2(mat, maquina))
                        MelhorRandom(mat, maquina);
                    inicio = -1;
                }
                else
                    MJ(mat, maquina);
            }
        }
        desenhartab(mat, LC, CC);
        refresh();
        if(verf_vitoria(mat, 1) || verf_vitoria(mat, 2)){
                if(comeco)
                    printw("Você venceu, aperte 'space' para encerrar o jogo");
                else
                    printw("Você perdeu, aperte 'space' para encerrar o jogo");
                while(getch() != ' ');
                break;
            }
        if(verf_empate(mat)){
            printw("Empate, aperte 'space' para encerrar o jogo");
            while(getch() != ' ');
            break;
        }
        comeco = (comeco) ? 0 : 1;
    }
    endwin();
}
/*
1- Maquina Comeca:
    1-MaquinaComeca() --> entrada --> Casos() ou ramdom() se n: MJ() ou Random() --> entrada --> MJ() ou Random()
    2-ramdom() --> entrada --> Casos() se == 1 continua 
    se == 0 JIUsuario(jogador) ==
        1- Meio: MJ() ou random() 
        2- Cantos Centrais: MJ() ou random()
2- Jogador comeca:
    entrada --> random ou JIUCasos --> entrada --> MJ() ou random()
    1- Cantos
    2- Meio
    3- Cantos Centrais
*/
// na função melhor ramdom priorizar diagonais
//jogador 2 X comeca
//jogador 1 O