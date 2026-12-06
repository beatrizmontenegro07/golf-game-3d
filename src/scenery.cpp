// scenery.cpp - Paisagem em volta do campo. Responsável: Beatriz

#include "scenery.h"
#include "course_layout.h"
#include <GL/glut.h>

static GLUquadric* quadric = nullptr;  

// Gramado externo
static const float OUTER_SIZE  = 100.0f; //tamanho da parte extena
static const float OUTER_Y = -0.05f; //um pouco menor que o campo (evita z-fighting)  

static void drawOuterGrass() {
    // Centralizado no campo
    float cx = (COURSE_MIN_X + COURSE_MAX_X) / 2;
    float cz = (COURSE_MIN_Z + COURSE_MAX_Z) / 2;

    glColor3f(0.25f, 0.5f, 0.15f); // verde escuro
    glNormal3f(0, 1, 0);
    glBegin(GL_QUADS);
    glVertex3f(cx - OUTER_SIZE, OUTER_Y, cz + OUTER_SIZE);
    glVertex3f(cx + OUTER_SIZE, OUTER_Y, cz + OUTER_SIZE);
    glVertex3f(cx + OUTER_SIZE, OUTER_Y, cz - OUTER_SIZE);
    glVertex3f(cx - OUTER_SIZE, OUTER_Y, cz - OUTER_SIZE);
    glEnd();
}

// Arvores

struct Tree {
    float x, z, scale;
};

// Posições das árvores
static const Tree TREES[] = {
    // lado esquerdo
    { -8.5f, -18.0f, 1.2f }, { -10.0f, -12.0f, 1.0f }, { -8.5f, -6.0f, 1.3f },
    { -11.0f, -1.0f, 0.9f }, {  -9.0f,   4.0f, 1.1f }, { -13.0f, -22.0f, 1.4f },
    { -14.0f, -8.0f, 1.2f }, { -12.0f,   8.0f, 1.0f },
    // lado direito
    {  8.5f, -15.0f, 1.1f }, {  10.0f,  -9.0f, 1.3f }, {  8.8f, -3.0f, 0.9f },
    { 11.0f,   2.0f, 1.2f }, {   9.0f,   7.0f, 1.0f }, { 13.0f, -20.0f, 1.0f },
    { 14.0f,  -5.0f, 1.4f }, {  13.0f,  10.0f, 1.1f },
    // atrás do buraco
    { -4.0f, -24.0f, 1.3f }, {   1.0f, -25.0f, 1.1f }, {  5.0f, -23.0f, 1.2f },
    { -1.0f, -29.0f, 1.4f }, {   7.0f, -28.0f, 1.0f },
};
static const int NUM_TREES = sizeof(TREES) / sizeof(TREES[0]);

// Desenha arvore
static void drawTree(float x, float z, float scale) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    glScalef(scale, scale, scale);

    // Tronco
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);
    glColor3f(0.45f, 0.3f, 0.15f);
    gluCylinder(quadric, 0.2, 0.2, 1.2, 8, 1);
    glPopMatrix();

    // Folhas
    glColor3f(0.13f, 0.45f, 0.18f);
    for (int i = 0; i < 3; i++) {
        glPushMatrix();
        glTranslatef(0, 1.0f + i * 0.8f, 0);
        glRotatef(-90, 1, 0, 0);
        glutSolidCone(1.4 - i * 0.3, 1.6, 8, 1);
        glPopMatrix();
    }

    glPopMatrix();
}

// Pedras

struct Rock {
    float x, z;          // posição no chão
    float sx, sy, sz;    // tamanho em cada eixo 
    float angle;         // rotação em torno de Y
    float gray;          // tom de cinza
};

// Posições fixas, fora das muretas e sem encostar nas árvores
static const Rock ROCKS[] = {
    {-9.5f, -15.0f,  1.2f, 0.6f, 0.9f,  20.0f, 0.55f},
    {10.5f, -12.0f,  2.5f, 1.8f, 2.1f,  70.0f, 0.60f},
    {-7.5f,   1.0f,  0.8f, 0.4f, 0.7f,  45.0f, 0.50f},
    {8.0f, -20.0f,  1.0f, 0.5f, 0.8f, 110.0f, 0.65f},
    {12.0f,   5.0f,  1.8f, 0.9f, 1.3f,  10.0f, 0.55f},
    {-11.0f, -25.0f,  2.0f, 1.0f, 1.5f,  60.0f, 0.60f},
    {2.5f, -21.5f,  0.9f, 0.4f, 0.6f,  80.0f, 0.50f},
};

static const int NUM_ROCKS = sizeof(ROCKS) / sizeof(ROCKS[0]);

// Pedra
static void drawRock(const Rock& r) {
    glPushMatrix();
    glTranslatef(r.x, 0, r.z);
    glRotatef(r.angle, 0, 1, 0);
    glScalef(r.sx, r.sy, r.sz);
    glColor3f(r.gray, r.gray, r.gray);

    glScalef(0.58f, 0.58f, 0.58f);
    glutSolidDodecahedron();
    glPopMatrix();
}

void scenery_init() {
    quadric = gluNewQuadric();
}

// desenha o cenario 
void scenery_draw() {
    drawOuterGrass();

    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
    glShadeModel(GL_FLAT);  

    for (int i = 0; i < NUM_TREES; i++)
        drawTree(TREES[i].x, TREES[i].z, TREES[i].scale);

    for (int i = 0; i < NUM_ROCKS; i++)
        drawRock(ROCKS[i]);

    glPopAttrib();
    glColor3f(1, 1, 1);
}
