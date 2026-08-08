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
    if(x != 0){
        int chance = rand() % x;
        tab[v[chance].lin][v[chance].col] = maquina;
    }
    free(v);
}
//Jogador Inicia
int JIusuario(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    if(Ljog == 1 && Cjog == 1)
        return 1; // centro
    if((Ljog == 0 && Cjog == 1) || (Ljog == 1 && Cjog == 0) || (Ljog == 2 && Cjog == 1) || (Ljog == 1 && Cjog == 2))
        return 2; // cantos centrais
    else
        return 3; // cantos
}
int JIUCasos(int tab[][3], int maquina){
    int caso = JIusuario(tab, maquina);
    if(caso == 1)
        JIUCentro(tab, maquina);
    else if(caso == 2) 
        JIUBordas(tab, maquina);
    else{
        JIUCantos(tab, maquina);
        return 3;
    }
    return -1;
}

//Jogada inicial do jogador é no centro
void JIUCentro(int tab [][3], int maquina){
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

//Jogada inicial do jogador é nas bordas
void JIUBordas(int tab[][3], int maquina){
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

//Conjunto de funçoes se a jogada inicial do jogador for nos cantos
int JIUCantos(int tab[][3], int maquina){
    tab[1][1] = maquina;
    return 1;
}
int JIUCantos2(int tab[][3], int maquina){
    int jogador = (maquina == 1) ? 2 : 1;
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == jogador){
                Ljog = i;
                Cjog = j;
                break;
            }
        }
    }
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if((i != Ljog || j != Cjog) && tab[i][j] == jogador){
                Ljog2 = i;
                Cjog2 = j;
            }
        }
    }
    if(Ljog == 1 || Cjog == 1|| Ljog2 == 1|| Cjog2 == 1)
        return 0;
    if(Ljog2 == Ljog || Cjog2 == Cjog)
        return 0;
    int chance = rand() % 4;
    if(chance < 1)
        tab[0][1] = maquina;
    else if(chance < 2)
        tab[1][2] = maquina;
    else if(chance < 3)
        tab[2][1] = maquina;
    else
        tab[1][0] = maquina;
    return 1;
}

//Maquina começa
int VerJogIniMAQ(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    if(Lmaq == 1 && Cmaq == 1)
        return 1;
    else if((Lmaq == 0 && Cmaq == 1) || (Lmaq == 1 && Cmaq == 2) || (Lmaq == 2 && Cmaq == 1) || (Lmaq == 1 && Cmaq == 0))
        return 2;
    else
        return 3;
}
//Conjunto de funções no caso da maquina começar nos cantos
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
int VerJogIniUSU(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    if((Lmaq == 0 && Cmaq == 0) || (Lmaq == 0 && Cmaq == 2) || (Lmaq == 2 && Cmaq == 0) || (Lmaq == 2 && Cmaq == 2))
        if(Ljog == 1 && Cjog == 1)
            return 5; // Caso do centro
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
int CasosCantos(int tab[][3], int maquina){
    int caso = VerJogIniUSU(tab, maquina);
    if(caso == 1)
        Caso1(tab, maquina); //bordas proximas
    else if(caso == 2)
        Caso2(tab, maquina); //cantos proximos
    else if(caso == 3)
        Caso3(tab, maquina); //canto oposto
    else if(caso == 4)
        Caso4(tab, maquina); //bordas opostas
    else if(caso == 5)
        Caso5(tab, maquina); //centro
    else    
        return 0;
    return 1;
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

//Conjunto de funções no caso da maquina começar no centro
int VerBord(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    if((Ljog == 0 && Cjog == 1) || (Ljog == 1 && Cjog == 2) || (Ljog == 2 && Cjog == 1) || (Ljog == 1 && Cjog == 0))
        return 1;
    return 0;
}
void Centro2(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    int chance = rand() % 2;
    if(Ljog == 0 && Cjog == 1)
        if(chance < 1)
            tab[0][0] = maquina;
        else
            tab[0][2] = maquina;
    else if(Ljog == 1 && Cjog == 2)
        if(chance < 1)
            tab[0][2] = maquina;
        else
            tab[2][2] = maquina;
    else if(Ljog == 2 && Cjog == 1)
        if(chance < 1)
            tab[2][2] = maquina;
        else
            tab[2][0] = maquina;
    else
        if(chance < 1)
            tab[2][0] = maquina;
        else
            tab[0][0] = maquina;
}

//Conjunto de funções no caso da maquina começar na borda
int VerBordProx(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    if(Cmaq == 1 && (Lmaq == 0 || Lmaq == 2))
        if(Ljog == 1 && (Cmaq == 0 || Cmaq == 2))
            return 1;
    if(Lmaq == 1 && (Cmaq == 0 || Cmaq == 2))
        if(Cmaq == 1 && (Lmaq == 0 || Lmaq == 2))
            return 1;
    return 0; 
}
void Borda2(int tab[][3], int maquina){
    acharpecas(tab, maquina);
    if(Lmaq == 0 && Cmaq == 1){
        if(Lmaq == 1 && Cmaq == 0)
            tab[0][0] = maquina;
        else
            tab[0][2] = maquina;
    }
    else if(Lmaq == 1 && Cmaq == 2){
        if(Ljog == 0 && Cjog == 1)
            tab[0][2] = maquina;
        else
            tab[2][2] = maquina;
    }
    else if(Lmaq == 2 && Cmaq == 1){
        if(Ljog == 1 && Cjog == 2)
            tab[2][2] = maquina;
        else
            tab[2][0] = maquina;
    }
    else{
        if(Ljog == 2 && Cjog == 1)
            tab[2][0] = maquina;
        else
            tab[0][0] = maquina;
    }
}

int Forca_Bloqueio(int tab[][3], int player1, int bloqueio){
    int player2 = (player1 == 1) ? 2 : 1;
    int contm = 0, contj = 0, forca = 0;
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == 0){
                tab[i][j] = player1;
                contm = 0, contj = 0;
                for(k = 0; k < 3; k++){
                    if(tab[i][k] == player1)
                        contm++;
                    if(tab[i][k] == player2){
                        contj++;
                        break;
                    }
                }
                if(contm >= 2 && contj == 0)
                    forca++;
                contm = 0, contj = 0;
                for(k = 0; k < 3; k++){
                    if(tab[k][j] == player1)
                        contm++;
                    if(tab[k][j] == player2){
                        contj++;
                        break;
                    }
                }
                if(contm >= 2 && contj == 0)
                    forca++;
                if(i == j){
                    contm = 0, contj = 0;
                    for(k = 0; k < 3; k++){
                        if(tab[k][k] == player1)
                            contm++;
                        if(tab[k][k] == player2){
                            contj++;
                            break;
                        }
                    }
                    if(contm >= 2 && contj == 0)
                    forca++;
                }
                if(i == 2 - j){
                    contm = 0, contj = 0;
                    for(k = 0; k < 3; k++){
                        if(tab[k][2 - k] == player1)
                            contm++;
                        if(tab[k][2 - k] == player2){
                            contj++;
                            break;
                        }
                    }
                    if(contm >= 2 && contj == 0)
                    forca++;
                }
                if(forca < 2){
                    tab[i][j] = 0;
                    forca = 0;
                }
                else{
                    if(bloqueio == 1)
                        tab[i][j] = player2;
                    return 1;
                }
            }
        }
    }
    return 0;
}
int Vence_Bloqueia(int tab[][3], int player1, int bloqueio){
    int player2 = (player1 == 1) ? 2 : 1; 
    for(i = 0; i < 3; i++){
        for(j = 0; j < 3; j++){
            if(tab[i][j] == 0){
                tab[i][j] = player1;
                if(verf_vitoria(tab, player1)){
                    if(bloqueio)
                        tab[i][j] = player2;
                    return 1;
                }
                else{
                    tab[i][j] = 0;
                }
            }
        }
    }
    return 0;
}
// Vence: (tab, maquina, 0), Bloqueia: (tab, jogador, 1)

//Jogada que cria forca, Jogada que bloqueia forca do adversário, Centro, Cantos, Bordas
void MelhorRandom(int tab[][3], int maquina){
    int i = 0, chance;
    local *v = NULL;
    int jogador = (maquina == 1) ? 2 : 1;
    if(Forca_Bloqueio(tab, maquina, 0)) return;
    if(Forca_Bloqueio(tab, jogador, 1)) return;
    if(tab[1][1] == 0){
        tab[1][1] = maquina;
        return;
    }
    if(tab[0][0] == 0){
        v = realloc(v, (i + 1) * sizeof(local));
        v[i].lin = 0;
        v[i].col = 0;
        i++;
    }
    if(tab[0][2] == 0){
        v = realloc(v, (i + 1) * sizeof(local));
        v[i].lin = 0;
        v[i].col = 2;
        i++;
    }
    if(tab[2][2] == 0){
        v = realloc(v, (i + 1) * sizeof(local));
        v[i].lin = 2;
        v[i].col = 2;
        i++;
    }
    if(tab[2][0] == 0){
        v = realloc(v, (i + 1) * sizeof(local));
        v[i].lin = 2;
        v[i].col = 0;
        i++;
    }
    if(i != 0){
        chance = rand() % i;
        tab[v[chance].lin][v[chance].col] = maquina;
        free(v);
        return;
    }
    i = 0;
    if(tab[0][1] == 0){
        v = realloc(v, (i + 1) * sizeof(local));
        v[i].lin = 0;
        v[i].col = 1;
        i++;
    }
    if(tab[1][2] == 0){
        v = realloc(v, (i + 1) * sizeof(local));
        v[i].lin = 1;
        v[i].col = 2;
        i++;
    }
    if(tab[2][1] == 0){
        v = realloc(v, (i + 1) * sizeof(local));
        v[i].lin = 2;
        v[i].col = 1;
        i++;
    }
    if(tab[1][0] == 0){
        v = realloc(v, (i + 1) * sizeof(local));
        v[i].lin = 1;
        v[i].col = 0;
        i++;
    }
    if(i != 0){
        chance = rand() % i;
        tab[v[chance].lin][v[chance].col] = maquina;
        free(v);
        return;
    }
}
int MJBasica(int tab[][3], int maquina){
    int jogador = (maquina == 1) ? 2 : 1;
    if(Vence_Bloqueia(tab, maquina, 0)) return 1;
    if(Vence_Bloqueia(tab, jogador, 1)) return 1;
    return 0;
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
            aguardar(300);
            mvprintw(0, 0, "Pensando.");
            refresh();
            aguardar(300);
            mvprintw(0, 0, "Pensando..");
            refresh();
            aguardar(300);
            mvprintw(0, 0, "Pensando...");
            refresh();
            aguardar(300);
            mvprintw(0, 0, "Pensando.. ");
            refresh();
            aguardar(300);
            mvprintw(0, 0, "Pensando.     ");
            refresh();
            aguardar(300);
            move(0, 0);
            clrtoeol();
            chance = rand() % 100;
            if(chance < JA){ // Aleatorio
                if(dificuldade > 2)
                    if(MJBasica(mat, maquina)){
                        inicio = -1;    
                        goto pula;
                    }
                aleatorio(mat, maquina);
                if(inicio == 1){
                    if(JIusuario(mat, jogador))
                        inicio = 3;
                    else
                        inicio = -1;
                }
                else
                    inicio = -1;
            }
            else{   // Melhor Jogada
                if(!MJBasica(mat, maquina)){
                    if(inicio == 0){ // jogada inicial maquina
                        int c = rand() % 5;
                        if(c > 2)
                            MaquinaComeca(mat);
                        else if(c > 1)
                            mat[1][1] = maquina;
                        else
                            aleatorio(mat, maquina);
                        inicio = 2;
                    }
                    else if(inicio == 1){ // jogada inicial jogador
                        inicio = JIUCasos(mat, maquina);
                        
                    }
                    else if(inicio == 2){
                        int caso = VerJogIniMAQ(mat, maquina);
                        if(caso == 1){ // maquina jogou centro
                            if(VerBord(mat, maquina))
                                Centro2(mat, maquina);
                            else
                                MelhorRandom(mat, maquina);
                        }
                        else if(caso == 2){ // maquina jogou borda
                            if(VerBordProx(mat, maquina))
                                Borda2(mat, maquina);
                            else
                                MelhorRandom(mat, maquina);
                        }
                        else
                            CasosCantos(mat, maquina);
                        inicio = -1;
                    }
                    else if(inicio == 3){
                        if(!JIUCantos2(mat, maquina))
                            MelhorRandom(mat, maquina);
                        inicio = -1;
                    }
                    else
                        MelhorRandom(mat, maquina);
                }
            }
        }
        pula:
        desenhartab(mat, LC, CC);
        refresh();
        if(verf_vitoria(mat, 1) || verf_vitoria(mat, 2)){
                if(comeco)
                    mvprintw(0, 0, "Você venceu, aperte 'space' para encerrar o jogo");
                else
                    mvprintw(0, 0, "Você perdeu, aperte 'space' para encerrar o jogo");
                while(getch() != ' ');
                break;
            }
        if(verf_empate(mat)){
            mvprintw(0, 0, "Empate, aperte 'space' para encerrar o jogo");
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