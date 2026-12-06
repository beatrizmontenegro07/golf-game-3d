// lighting.cpp - Luzes e sombreamento (Aula 04). Responsável: Beatriz
// TODO(Beatriz): spotlight no buraco, modo noite, flat/smooth, teclas.
#include "lighting.h"
#include <GL/glut.h>

void lighting_init() {
    GLfloat ambient[] = { 0.3f, 0.3f, 0.3f, 1.0f };
    GLfloat diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);   // glColor define a cor do material
    glShadeModel(GL_SMOOTH);
}

void lighting_setPositions() {
    GLfloat sun[] = { 0.4f, 1.0f, 0.3f, 0.0f };   // w = 0: luz direcional (sol)
    glLightfv(GL_LIGHT0, GL_POSITION, sun);
}

void lighting_keyboard(unsigned char key) {
    (void)key;
}
