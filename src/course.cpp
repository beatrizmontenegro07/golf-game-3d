// course.cpp - Desenho do campo. Responsável: Beatriz
// TODO(Beatriz): morro de Bézier, bandeira, árvores, texturas.
#include "course.h"
#include "course_layout.h"
#include <GL/glut.h>

// Caixa de (x1,z1) até (x2,z2) com altura h
static void drawBox(float x1, float z1, float x2, float z2, float h) {
    glPushMatrix();
    glTranslatef((x1 + x2) / 2, h / 2, (z1 + z2) / 2);
    glScalef(x2 - x1, h, z2 - z1);
    glutSolidCube(1.0);
    glPopMatrix();
}

static void drawGround() {
    glColor3f(0.2f, 0.6f, 0.2f);
    glNormal3f(0, 1, 0);
    glBegin(GL_QUADS);
    glVertex3f(COURSE_MIN_X, 0, COURSE_MAX_Z);
    glVertex3f(COURSE_MAX_X, 0, COURSE_MAX_Z);
    glVertex3f(COURSE_MAX_X, 0, COURSE_MIN_Z);
    glVertex3f(COURSE_MIN_X, 0, COURSE_MIN_Z);
    glEnd();
}

static void drawWalls() {
    float t = 0.3f;  // espessura
    glColor3f(0.55f, 0.35f, 0.2f);
    drawBox(COURSE_MIN_X - t, COURSE_MIN_Z, COURSE_MIN_X, COURSE_MAX_Z, WALL_HEIGHT);         // esquerda
    drawBox(COURSE_MAX_X, COURSE_MIN_Z, COURSE_MAX_X + t, COURSE_MAX_Z, WALL_HEIGHT);         // direita
    drawBox(COURSE_MIN_X - t, COURSE_MIN_Z - t, COURSE_MAX_X + t, COURSE_MIN_Z, WALL_HEIGHT); // fundo
    drawBox(COURSE_MIN_X - t, COURSE_MAX_Z, COURSE_MAX_X + t, COURSE_MAX_Z + t, WALL_HEIGHT); // frente
}

static void drawHole() {
    glPushMatrix();
    glTranslatef(HOLE_POS.x, 0.005f, HOLE_POS.z);  // um pouco acima do chão
    glRotatef(-90, 1, 0, 0);                       // gluDisk é desenhado no plano XY
    glColor3f(0.05f, 0.05f, 0.05f);
    GLUquadric* q = gluNewQuadric();
    gluDisk(q, 0, HOLE_RADIUS, 24, 1);
    gluDeleteQuadric(q);
    glPopMatrix();
}

void course_init() {
}

void course_draw() {
    drawGround();
    drawWalls();
    drawHole();
    glColor3f(1, 1, 1);
}

float course_heightAt(float x, float z) {
    (void)x; (void)z;
    return 0.0f;   // TODO(Beatriz): altura do morro de Bézier
}

void course_keyboard(unsigned char key) {
    (void)key;
}
