// ball.cpp - Física e desenho da bola. Responsável: Luiz
// ESBOÇO: bola parada no tee. TODO(Luiz): física, colisões, buraco, textura.
#include "ball.h"
#include "course.h"
#include "course_layout.h"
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
    glPushMatrix();
    glTranslatef(pos.x, pos.y, pos.z);
    glColor3f(1, 1, 1);
    glutSolidSphere(BALL_RADIUS, 20, 16);
    glPopMatrix();
}

Vec3 ball_getPos()   { return pos; }
bool ball_isMoving() { return false; }
bool ball_isInHole() { return false; }
