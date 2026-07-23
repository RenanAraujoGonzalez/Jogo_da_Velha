#ifndef logicas_h
#define logicas_h
    typedef struct{
    int y, x;
} botao;
extern char *LX[]; 
extern char *LO[]; 
extern char *tabv[];
extern int mat[][3];
extern int coords[];
void desenhar(int y, int x, int n, char *fig[]);
void desenhartab(int mat[3][3], int LC, int CC);
int verf_vitoria(int tab[3][3], int jog);
int verf_empate(int tab[3][3]);
void criarbotoes(int LC, int CC);
int botoes(int y, int x);
int modtab(int mat[3][3], int jogador, int coords[]);
#endif