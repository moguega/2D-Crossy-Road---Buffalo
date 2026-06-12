#ifndef MAIN_H
#define MAIN_H


#define _USE_MATH_DEFINES
#include <stdio.h>
#include <stdlib.h>
#include <GL/glut.h>
#include <GL/freeglut.h>
#include <math.h>

#define MUNDO_W 100.0f
#define MUNDO_H 100.0f

#define ESTADO_JOGANDO 0
#define ESTADO_GAME_OVER 1
#define ESTADO_VITORIA 2

#define NUM_CARROS 9
#define PONTOS_VITORIA 5
extern int g_posicao_x;
extern int g_posicao_y;
extern int g_largura;
extern int g_altura;
extern int g_reiniciando;
extern int g_tempo_reinicio;
extern GLfloat g_dificuldade;

// structs principais ===========
typedef struct 
{
    GLfloat x,y;
    GLfloat largura, altura;
    int vivo;
    int frame_passo;
}Bufalo;

typedef struct 
{
    GLfloat x,y;
    GLfloat velocidade;
    GLfloat largura, altura;
    GLfloat cor[3];
}Carro;

// --- FUNÇÕES 
void gInicializaCarros(GLfloat dificuldade);

void gInicializaJogo(GLfloat dificuldade);

// --- DESENHO DA CENA ---

void gDesenhaFundo(void);

void gDesenhaCarro(Carro *c);

void gDesenhaHUD(void);

void gDesenhaMensagem(const char *msg, GLfloat x, GLfloat y);

int gColide(Bufalo *b, Carro *c);

void gVerificaColisoes(void);

void gTimer(int valor);

void gDesenha(void);

// --- CONFIGURAÇÃO DA JANELA E ENTRADA ---

void gRedimensiona (GLsizei largura, GLsizei altura);

void gTeclado(unsigned char tecla, int x, int y);




void gInicializa(void);
#endif