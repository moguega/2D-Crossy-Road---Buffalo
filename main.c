#include "main.h"

int main(int argc, char *argv[]) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowPosition(g_posicao_x, g_posicao_y);
    glutInitWindowSize(g_largura, g_altura);
    glutCreateWindow("Crossy Road - Bufalo");

    glutDisplayFunc(gDesenha);
    glutReshapeFunc(gRedimensiona);
    glutKeyboardFunc(gTeclado);

    gInicializa();
    glutTimerFunc(16, gTimer, 0);
    glutMainLoop();
    return 0;
}