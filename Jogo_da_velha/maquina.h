#ifndef maquina_h
#define maquina_h
#include <ncurses.h>
void aguardar(int milissegundos);
void acharpecas(int tab[][3], int maquina);
void aleatorio(int tab[][3], int maquina);
void MaquinaComeca(int tab[][3]);
int JIusuario(int tab[][3], int maquina);
void JIUCent(int tab [][3], int maquina);
void JIUCantCent(int tab[][3], int maquina);
int JIUCant(int tab[][3], int maquina);
int JIUCasos(int tab[][3], int maquina);
int JIUCant2(int tab[][3], int maquina);
int VerJogIniUSU(int tab[][3], int maquina);
void Caso1(int tab[][3], int maquina);
void Caso2(int tab[][3], int maquina);
void Caso3(int tab[][3], int maquina);
void Caso4(int tab[][3], int maquina);
void Caso5(int tab[][3], int maquina);
int Casos(int tab[][3], int maquina);
void MelhorRandom(int tab[][3], int maquina);
int finalizarvencendo(int tab[][3], int maquina);
int BloquearVitoria(int tab[][3], int maquina);
void MJ(int tab[][3], int maquina);
void MODO2(int dificuldade);
#endif