#include <stdio.h>
#include <ncurses.h>
int main(){
    initscr(); // 1. Inicializa o ncurses
    // 2. Configurações opcionais
    cbreak();             // Desativa o buffer de linha (pega teclas instantaneamente)
    noecho();             // Não mostra o que o usuário digita na tela
    keypad(stdscr, TRUE); // Habilita o uso de setas e teclas especiais
    printw("Digite para encerrar."); 
    refresh(); // Atualiza a tela real
    getch(); // Aguarda o usuário pressionar algo
    // 4. Finalização (MUITO IMPORTANTE) 
    endwin();// Fecha o modo ncurses e restaura o terminal original
    return 0;
}
// mvprintw(y, x, "texto"): Move o cursor para a linha y e coluna x e imprime um 
//texto ali. (Excelente para posicionar o jogador).
//getch(): Captura o código da tecla pressionada. Se você usar keypad, ele retorna 
//valores como KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT
//clear(): Limpa a tela inteira (o buffer)
//curs_set(0): Esconde o cursor piscante do terminal (deixa o jogo muito mais profissional).
//timeout(100): Faz com que o getch() espere apenas 100ms. Se o usuário não apertar nada, 
//o jogo continua rodando sozinho (útil para jogos como Snake, onde a cobra se move mesmo 
//sem o usuário apertar nada).