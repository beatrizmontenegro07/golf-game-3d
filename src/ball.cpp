// ball.cpp - Física e desenho da bola. Responsável: Luiz
// ESBOÇO: bola parada no tee. TODO(Luiz): física, colisões, buraco, textura.
#include "ball.h"
#include "course.h"
#include "course_layout.h"
#include "texture.h"
#include <GL/glut.h>

static Vec3 pos;
static Vec3 vel;

void ball_init() {
    pos = TEE_POS;
    pos.y = course_heightAt(pos.x, pos.z) + BALL_RADIUS;
    vel = { 0, 0, 0 };
}

void ball_launch(Vec3 v) {
    vel = v;
}

void ball_update(float dt) {
    (void)dt;
}

void ball_draw() {
    static GLUquadric* quadric = nullptr;        // criado no 1º uso (precisa da janela já aberta)
    if (!quadric) {
        quadric = gluNewQuadric();
        gluQuadricTexture(quadric, GL_TRUE);     // gera (s,t): s dá a volta, t vai de polo a polo
        gluQuadricNormals(quadric, GLU_SMOOTH);  // uma normal por vértice: iluminação suave
    }

    glPushMatrix();
        glTranslatef(pos.x, pos.y, pos.z);

        GLuint tex = textures_get(TEX_BALL);
        if (tex) {
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, tex);
        }
        glColor3f(1, 1, 1);                          // branco: no MODULATE não "tinge" a textura
        gluSphere(quadric, BALL_RADIUS, 24, 16);

        if (tex) {                                   // devolve o estado como encontrou (convenção do projeto)
            glBindTexture(GL_TEXTURE_2D, 0);
            glDisable(GL_TEXTURE_2D);
        }
    glPopMatrix();
}

Vec3 ball_getPos()   { return pos; }
bool ball_isMoving() { return false; }
bool ball_isInHole() { return false; }
