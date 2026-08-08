#include <stdio.h>
#include <ncurses.h>
#include "logicas.h"
void MODO1(){
    int jogador = 2; // X
    int i, j;
    initscr();
    int LC = LINES / 2, CC = COLS / 2; // Coordenadas centrais da tela do terminal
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
        if(getch() != KEY_MOUSE)
            continue;    
        MEVENT event;
            if(getmouse(&event) != OK || !botoes(event.y, event.x) || !modtab(mat, jogador, coords))
                continue;
            desenhartab(mat, LC, CC);
            refresh();
            if(verf_vitoria(mat, jogador)){
                char jog = (jogador == 1) ? 'O' : 'X';
                mvprintw(0, 0, "O jogador %c venceu, aperte 'space' para encerrar o jogo", jog);
                while(getch() != ' ');
                break;
            }
            if(verf_empate(mat)){
                mvprintw(0, 0, "Empate, aperte 'space' para encerrar o jogo");
                while(getch() != ' ');
                break;
            }
        jogador = (jogador == 2) ? 1 : 2;
    }
    endwin();
}