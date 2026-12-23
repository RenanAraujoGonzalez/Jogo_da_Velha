#ifndef maquina_h
#define maquina_h
#include <ncurses.h>
void aguardar(int milissegundos);
void acharpecas(int tab[][3], int maquina);
void aleatorio(int tab[][3], int maquina);
void MaquinaComeca(int tab[][3]);
int JIusuario(int tab[][3], int maquina);
void JIUCentro(int tab [][3], int maquina);
void JIUBordas(int tab[][3], int maquina);
int JIUCantos(int tab[][3], int maquina);
int JIUCasos(int tab[][3], int maquina);
int JIUCantos2(int tab[][3], int maquina);
int VerJogIniUSU(int tab[][3], int maquina);
void Caso1(int tab[][3], int maquina);
void Caso2(int tab[][3], int maquina);
void Caso3(int tab[][3], int maquina);
void Caso4(int tab[][3], int maquina);
void Caso5(int tab[][3], int maquina);
int CasosCantos(int tab[][3], int maquina);
int VerBord(int tab[][3], int maquina);
void Centro2(int tab[][3], int maquina);
int VerBordProx(int tab[][3], int maquina);
void Borda2(int tab[][3], int maquina);
void MelhorRandom(int tab[][3], int maquina);
int Forca_Bloqueio(int tab[][3], int player1, int bloqueio);
int Vence_Bloqueia(int tab[][3], int player1, int bloqueio);
int MJBasica(int tab[][3], int maquina);
void MODO2(int dificuldade);
#endif