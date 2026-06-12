#define _USE_MATH_DEFINES
#include "main.h"
#include <stdio.h>
#include <stdlib.h>
#include <GL/glut.h>
#include <GL/freeglut.h>
#include <math.h>

Bufalo g_bufalo;
Carro g_carros[NUM_CARROS];
int g_estado = ESTADO_JOGANDO;
int g_vidas = 1;
int g_pontos = 0;


int g_posicao_x = 50;
int g_posicao_y = 50;
int g_largura = 500;
int g_altura = 500;
int g_reiniciando = 0;
int g_tempo_reinicio = 0;
GLfloat g_dificuldade = 2.0f;




// --- FUNÇÕES 
void gInicializaCarros(GLfloat dificuldade) {
    GLfloat faixas_y[5]    = {20, 35, 50, 65, 75};
    GLfloat velocidades[5] = {0.3f, -0.4f, 0.5f, -0.3f, 0.6f};
    GLfloat cores[5][3]    = {{1,0,0},{0,0,1},{1,1,0},{0.8f,0,0.8f},{0,0.7f,0}};

    for (int i = 0; i < NUM_CARROS; i++) {
        int f = i % 5; // distribui em round-robin entre as 5 faixas
        g_carros[i].x          = (GLfloat)(rand() % 90);
        g_carros[i].y          = faixas_y[f];
        g_carros[i].velocidade = velocidades[f] * dificuldade;
        g_carros[i].largura    = 8.0f;
        g_carros[i].altura     = 4.0f;
        g_carros[i].cor[0]     = cores[f][0];
        g_carros[i].cor[1]     = cores[f][1];
        g_carros[i].cor[2]     = cores[f][2];
    }
}

void gInicializaJogo(GLfloat dificuldade) {
    g_bufalo.x          = 47.0f;
    g_bufalo.y          = 5.0f;
    g_bufalo.largura    = 6.0f;
    g_bufalo.altura     = 5.0f;
    g_bufalo.vivo       = 1;
    g_bufalo.frame_passo= 0;
    g_estado            = ESTADO_JOGANDO;
    gInicializaCarros(dificuldade);
}

// --- DESENHO DA CENA ---

void gDesenhaFundo(void) {
    // Calçada inicial (cinza claro)
    glColor3f(0.7f, 0.7f, 0.7f);
    glBegin(GL_QUADS);
        glVertex2f(0, 0); glVertex2f(MUNDO_W, 0);
        glVertex2f(MUNDO_W,15); glVertex2f(0,15);
    glEnd();

    // Rua (cinza escuro)
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
        glVertex2f(0,15); glVertex2f(MUNDO_W,15);
        glVertex2f(MUNDO_W,85); glVertex2f(0,85);
    glEnd();

    // Faixas tracejadas brancas
    glColor3f(1,1,1);
    for (int faixa = 0; faixa < 4; faixa++) {
        GLfloat fy = 30 + faixa * 15.0f;
        for (int t = 0; t < 10; t++) {
            GLfloat tx = t * 12.0f;
            glBegin(GL_QUADS);
                glVertex2f(tx,   fy); glVertex2f(tx+7, fy);
                glVertex2f(tx+7, fy+1); glVertex2f(tx, fy+1);
            glEnd();
        }
    }

    // Destino (verde)
    glColor3f(0.2f, 0.7f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(0,85); glVertex2f(MUNDO_W,85);
        glVertex2f(MUNDO_W,MUNDO_H); glVertex2f(0,MUNDO_H);
    glEnd();
}

void gDesenhaBuffalo(void) {
    GLfloat x = g_bufalo.x;
    GLfloat y = g_bufalo.y;

    // Corpo
    glColor3f(0.4f, 0.25f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(x,     y+1.5f);
        glVertex2f(x+6,   y+1.7f);
        glVertex2f(x+6,   y+4.5f);
        glVertex2f(x,     y+4.5f);
    glEnd();
    // Cabeça
    glColor3f(0.4f, 0.25f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(x+4.5f, y+2.5f);
        glVertex2f(x+7.0f, y+2.5f);
        glVertex2f(x+7.0f, y+5.0f);
        glVertex2f(x+4.5f, y+5.0f);
    glEnd();

    // Chifres
    glColor3f(0.9f, 0.85f, 0.6f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(x+6.0f, y+5.0f); glVertex2f(x+8.5f, y+6.0f);
        glVertex2f(x+6.0f, y+5.0f); glVertex2f(x+4.5f, y+6.0f);
    glEnd();

    // Olho
    glColor3f(1,1,1);
    glBegin(GL_QUADS);
        glVertex2f(x+6.2f, y+3.8f); glVertex2f(x+6.7f, y+3.8f);
        glVertex2f(x+6.7f, y+4.3f); glVertex2f(x+6.2f, y+4.3f);
    glEnd();

    // Pernas — alterna frame_passo para animação
    glColor3f(0.3f, 0.18f, 0.07f);
    GLfloat leg_a = (g_bufalo.frame_passo == 0) ? 0.0f : 0.5f;
    GLfloat leg_b = (g_bufalo.frame_passo == 0) ? 0.5f : 0.0f;
    // par dianteiro
    glBegin(GL_QUADS);
        glVertex2f(x+4.5f, y+1.5f-leg_a); glVertex2f(x+5.2f, y+1.5f-leg_a);
        glVertex2f(x+5.2f, y+1.5f-leg_a-1.5f); glVertex2f(x+4.5f, y+1.5f-leg_a-1.5f);
    glEnd();
    // par traseiro
    glBegin(GL_QUADS);
        glVertex2f(x+0.8f, y+1.5f-leg_b); glVertex2f(x+1.5f, y+1.5f-leg_b);
        glVertex2f(x+1.5f, y+1.5f-leg_b-1.5f); glVertex2f(x+0.8f, y+1.5f-leg_b-1.5f);
    glEnd();
}

void gDesenhaCarro(Carro *c) {
    // Carroceria
    glColor3f(c->cor[0], c->cor[1], c->cor[2]);
    glBegin(GL_QUADS);
        glVertex2f(c->x,           c->y);
        glVertex2f(c->x+c->largura,c->y);
        glVertex2f(c->x+c->largura,c->y+c->altura);
        glVertex2f(c->x,           c->y+c->altura);
    glEnd();

    // Janelas (azul claro)
    glColor3f(0.6f, 0.85f, 1.0f);
    glBegin(GL_QUADS);
        glVertex2f(c->x+1.0f, c->y+2.0f);
        glVertex2f(c->x+3.2f, c->y+2.0f);
        glVertex2f(c->x+3.2f, c->y+3.6f);
        glVertex2f(c->x+1.0f, c->y+3.6f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(c->x+3.8f, c->y+2.0f);
        glVertex2f(c->x+6.0f, c->y+2.0f);
        glVertex2f(c->x+6.0f, c->y+3.6f);
        glVertex2f(c->x+3.8f, c->y+3.6f);
    glEnd();

    // Rodas (preto)
    glColor3f(0,0,0);
    glBegin(GL_QUADS);
        glVertex2f(c->x+0.5f, c->y-0.5f); glVertex2f(c->x+2.0f, c->y-0.5f);
        glVertex2f(c->x+2.0f, c->y+0.5f); glVertex2f(c->x+0.5f, c->y+0.5f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(c->x+5.5f, c->y-0.5f); glVertex2f(c->x+7.5f, c->y-0.5f);
        glVertex2f(c->x+7.5f, c->y+0.5f); glVertex2f(c->x+5.5f, c->y+0.5f);
    glEnd();
}

void gDesenhaHUD(void) {
    // Placar simples com glutBitmapCharacter
    char buf[64];
    glColor3f(1,1,0);
    glRasterPos2f(1, 96);
    sprintf(buf, "Vidas: %d   Pontos: %d", g_vidas, g_pontos);
    for (char *p = buf; *p; p++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *p);
}

void gDesenhaMensagem(const char *msg, GLfloat x, GLfloat y) {
    glColor3f(1,1,1);
    glRasterPos2f(x, y);
    for (const char *p = msg; *p; p++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *p);
}

int gColide(Bufalo *b, Carro *c) {
    return (b->x        < c->x + c->largura &&
            b->x + b->largura > c->x        &&
            b->y        < c->y + c->altura  &&
            b->y + b->altura > c->y);
}

void gVerificaColisoes(void) {
    for (int i = 0; i < NUM_CARROS; i++) {
        if (gColide(&g_bufalo, &g_carros[i])) {
            g_vidas--;
            if (g_vidas <= 0) {
                g_estado = ESTADO_GAME_OVER;
            } else {
                // Delay: marca reinício pendente sem reiniciar imediatamente
                g_reiniciando = 1;
                g_tempo_reinicio = 0;
                g_bufalo.vivo = 0; // congela bufalo visualmente
            }
            return;
        }
    }
    // Chegou ao destino
    if (g_bufalo.y + g_bufalo.altura >= 85.0f) {
        g_pontos++;
        if (g_pontos >= PONTOS_VITORIA) {
            g_estado = ESTADO_VITORIA;
            return;
        }
        g_dificuldade += 0.2f;
        // Delay antes de reiniciar a fase
        g_reiniciando = 1;
        g_tempo_reinicio = 0;
        g_bufalo.vivo = 0;
    }
}

void gTimer(int valor) {
    if (g_estado != ESTADO_JOGANDO) return;

    // --- Delay de reinício (1500ms = ~94 ticks de 16ms) ---
    if (g_reiniciando) {
        g_tempo_reinicio++;
        if (g_tempo_reinicio >= 94) {
            g_reiniciando = 0;
            g_bufalo.vivo = 1;
            gInicializaJogo(g_dificuldade);
        }
        glutPostRedisplay();
        glutTimerFunc(16, gTimer, 0);
        return;
    }

    for (int i = 0; i < NUM_CARROS; i++) {
        g_carros[i].x += g_carros[i].velocidade;
        if (g_carros[i].x > MUNDO_W)           g_carros[i].x = -g_carros[i].largura;
        if (g_carros[i].x < -g_carros[i].largura) g_carros[i].x = MUNDO_W;
    }
    gVerificaColisoes();
    glutPostRedisplay();
    glutTimerFunc(16, gTimer, 0);
}

void gDesenha(void) {
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (g_estado == ESTADO_JOGANDO) {
        gDesenhaFundo();
        for (int i = 0; i < NUM_CARROS; i++)
            gDesenhaCarro(&g_carros[i]);
        // Durante delay: bufalo pisca (aparece a cada 2 ticks)
        if (!g_reiniciando || (g_tempo_reinicio / 8) % 2 == 0)
            gDesenhaBuffalo();
        gDesenhaHUD();
        if (g_reiniciando)
            gDesenhaMensagem("Reiniciando...", 32, 50);
    } else if (g_estado == ESTADO_GAME_OVER) {
        glClearColor(0.5f, 0, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        gDesenhaMensagem("GAME OVER! Pressione R para reiniciar.", 10, 50);
    } else if (g_estado == ESTADO_VITORIA) {
        glClearColor(0, 0.5f, 0, 1);
        glClear(GL_COLOR_BUFFER_BIT);
        gDesenhaMensagem("VOCE GANHOU! Pressione R para jogar de novo.", 8, 50);
    }

    glutSwapBuffers();
}

// --- CONFIGURAÇÃO DA JANELA E ENTRADA ---

void gRedimensiona (GLsizei largura, GLsizei altura) {
      if (altura == 0) altura = 1;
    glViewport(0, 0, largura, altura);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, MUNDO_W, 0, MUNDO_H);
}

void gTeclado(unsigned char tecla, int x, int y) {
    if (tecla == 27) exit(0);

    if (tecla == 'r' || tecla == 'R') {
        g_vidas       = 3;
        g_pontos      = 0;
        g_dificuldade = 1.0f;
        g_reiniciando = 0;
        g_tempo_reinicio = 0;
        glClearColor(1, 1, 1, 1);
        gInicializaJogo(g_dificuldade);
        glutTimerFunc(16, gTimer, 0);
        return;
    }

    if (g_estado != ESTADO_JOGANDO) return;

    float passo = 5.0f;
    if (tecla == 'w' || tecla == 'W') { g_bufalo.y += passo; g_bufalo.frame_passo ^= 1; }
    if (tecla == 's' || tecla == 'S') { g_bufalo.y -= passo; g_bufalo.frame_passo ^= 1; }
    if (tecla == 'a' || tecla == 'A') { g_bufalo.x -= passo; g_bufalo.frame_passo ^= 1; }
    if (tecla == 'd' || tecla == 'D') { g_bufalo.x += passo; g_bufalo.frame_passo ^= 1; }

    // Limita dentro do mundo
    if (g_bufalo.x < 0)                    g_bufalo.x = 0;
    if (g_bufalo.x > MUNDO_W-g_bufalo.largura) g_bufalo.x = MUNDO_W-g_bufalo.largura;
    if (g_bufalo.y < 0)                    g_bufalo.y = 0;
    if (g_bufalo.y > MUNDO_H-g_bufalo.altura)  g_bufalo.y = MUNDO_H-g_bufalo.altura;

    gVerificaColisoes();
    glutPostRedisplay();
}



void gInicializa(void) {
    glClearColor(1, 1, 1, 1);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    srand(42); // semente fixa para reprodutibilidade
    gInicializaJogo(1);
}