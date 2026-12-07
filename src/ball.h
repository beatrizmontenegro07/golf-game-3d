// ball.h - Física e desenho da bola. Responsável: Luiz
#ifndef BALL_H
#define BALL_H

#include "common.h"

void ball_init();               // coloca a bola no tee
void ball_launch(Vec3 vel);     // tacada: velocidade inicial (m/s)
void ball_update(float dt);     // física (usa course_heightAt)
void ball_draw();
Vec3 ball_getPos();
bool ball_isMoving();
bool ball_isInHole();
bool ball_wasOutOfBounds();     // a última tacada saiu do campo (para penalidade e HUD)

#endif
