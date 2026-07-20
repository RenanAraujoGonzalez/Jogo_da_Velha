#include <stdio.h>
#include <ncurses.h>
void MODO1(){
     initscr();
     scrollok(stdscr, FALSE);
     cbreak();
     noecho();
     keypad(stdscr, TRUE);
     mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
     curs_set(0);
     while(1) {
        int max_y, max_x, ch;
        getmaxyx(stdscr, max_y, max_x);
        ch = getch();
        if(ch == KEY_MOUSE){
            MEVENT event;
            if(getmouse(&event) == OK){

            }
        }
        
        refresh();
    }
}