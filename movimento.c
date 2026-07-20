#include <stdio.h>
#include <ncurses.h>
int main(){
    int x = 100, y  = 0, mov;
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    while(1){
        mvprintw(y, x, "@");
        refresh();
        mov = getch();
        switch (mov){
        case (KEY_UP):
            y--; break;
        case (KEY_DOWN):
            y++; break;
        case (KEY_RIGHT):
            x++; break;
        case (KEY_LEFT):
            x--; break;
        case (KEY_BACKSPACE):
            goto fim;
        }
        clear();
    }
    fim:
    endwin();
    return 0;

}