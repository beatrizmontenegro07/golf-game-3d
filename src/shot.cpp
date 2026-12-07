// shot.cpp - Mira, força e tacada. Responsável: Luiz
//
// Fluxo:  IDLE (mirando) --ESPAÇO--> CHARGING (barra oscila) --ESPAÇO--> tacada
// Setas: <- -> giram a mira, cima/baixo mudam a elevação (0 = putt, até 45 graus).
// A prévia da trajetória (Bézier com glMap1f) entra na Etapa 8.
#include "shot.h"
#include "ball.h"
#include "game.h"
#include "common.h"
#include "club.h"
#include <GL/glut.h>
#include <cmath>
#include <cstdio>

enum Phase { PHASE_IDLE, PHASE_CHARGING };

static const float MIN_SPEED  = 1.0f;    // m/s com força 0
static const float MAX_SPEED  = 11.0f;   // m/s com força 1
static const float POWER_RATE = 0.8f;    // a barra sobe 0,8 por segundo
static const float YAW_STEP   = 2.0f;    // graus por toque na seta
static const float ELEV_STEP  = 2.5f;
static const float MAX_ELEV   = 45.0f;

static Phase phase     = PHASE_IDLE;
static float aimYaw    = 0.0f;           // graus; 0 = -Z (rumo ao buraco)
static float elevation = 0.0f;           // graus; 0 = putt rasteiro
static float power     = 0.0f;           // 0..1
static float powerDir  = 1.0f;           // +1 subindo, -1 descendo

// Só dá para mirar e bater com a bola parada.
// (Etapa 5: também exigir game_getState() == STATE_AIMING)
static bool canShoot() {
    return game_getState() == STATE_AIMING && !ball_isMoving();
}

// (força, mira, elevação) -> vetor velocidade, por coordenadas esféricas
static Vec3 launchVelocity(float p) {
    float speed = MIN_SPEED + p * (MAX_SPEED - MIN_SPEED);
    float a = aimYaw * DEG2RAD;
    float e = elevation * DEG2RAD;
    float horiz = speed * cosf(e);
    return { horiz * sinf(a), speed * sinf(e), -horiz * cosf(a) };
}

static void fire() {
    Vec3 v = launchVelocity(power);
    printf("Tacada: forca %.2f -> %.1f m/s | mira %+.0f | elevacao %.1f\n",
           power, MIN_SPEED + power * (MAX_SPEED - MIN_SPEED), aimYaw, elevation);
    club_release();
    ball_launch(v);
    game_addStroke();
    phase = PHASE_IDLE;
    game_setState(STATE_BALL_MOVING);

}

void shot_update(float dt) {
    if (phase != PHASE_CHARGING) return;

    // Onda triangular: sobe até 1, desce até 0, repete
    power += powerDir * POWER_RATE * dt;
    if (power >= 1.0f) { power = 1.0f; powerDir = -1.0f; }
    if (power <= 0.0f) { power = 0.0f; powerDir =  1.0f; }
}

void shot_drawPreview() {
    // Etapa 8: curva de Bézier com glMap1f
}

void shot_keyboard(unsigned char key) {
    switch (key) {
        case ' ':
            if (!canShoot()) break;
            if (phase == PHASE_IDLE) {           // 1º ESPAÇO: começa a barra do zero
                phase    = PHASE_CHARGING;
                power    = 0.0f;
                powerDir = 1.0f;
            } else {                             // 2º ESPAÇO: bate com a força atual
                fire();
            }
            break;
        case 'r': case 'R':
            phase = PHASE_IDLE;
            game_restartHole();      // zera tacadas e põe a bola no tee
            break;
    }
}

void shot_special(int key) {
    if (!canShoot() || phase == PHASE_CHARGING) return;   // mira travada durante a barra
    switch (key) {
        case GLUT_KEY_LEFT:  aimYaw -= YAW_STEP; break;
        case GLUT_KEY_RIGHT: aimYaw += YAW_STEP; break;
        case GLUT_KEY_UP:    elevation = fminf(MAX_ELEV, elevation + ELEV_STEP); break;
        case GLUT_KEY_DOWN:  elevation = fmaxf(0.0f,     elevation - ELEV_STEP); break;
    }
}

void shot_reset(){
    aimYaw = 0.0f;
    elevation = 0.0f;
    phase = PHASE_IDLE;
    power = 0.0f;
    powerDir = 1.0f;
}

float shot_getAimYaw()    { return aimYaw; }
float shot_getPower()     { return phase == PHASE_CHARGING ? power : 0.0f; }
bool  shot_isCharging()   { return phase == PHASE_CHARGING; }
float shot_getElevation() { return elevation; }