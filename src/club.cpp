// club.cpp - Taco articulado (Aulas 02 e 03). Responsável: Luiz
//
// Modelagem hierárquica (como o braço robótico da prática):
//   mundo
//    └─ âncora (bola no chão + giro da mira)
//        └─ mãos (ao lado da bola) + inclinação fixa do taco (lie)
//            └─ junta 1: OMBRO (swingAngle)
//                ├─ empunhadura
//                └─ junta 2: PUNHO (wristAngle)
//                    ├─ haste
//                    └─ cabeça
// Cada filho é desenhado DEPOIS das transformações do pai e herda todas elas.
//
// Acoplar/desacoplar (Aula 03): na mira a âncora é a bola (o taco segue a bola e a
// mira); na tacada a âncora é copiada e congelada, e o taco fica parado ali.
#include "club.h"
#include "ball.h"
#include "shot.h"
#include "game.h"
#include "lighting.h"
#include "course_layout.h"
#include <GL/glut.h>
#include <cmath>

// Medidas (metros)
static const float GRIP_LEN  = 0.25f, GRIP_R  = 0.018f;
static const float SHAFT_LEN = 0.65f, SHAFT_R = 0.008f;
static const float HEAD_W = 0.12f, HEAD_H = 0.04f, HEAD_D = 0.05f;
static const float CLUB_LEN  = GRIP_LEN + SHAFT_LEN;
static const float LIE_ANGLE = 25.0f;                          // inclinação em relação à vertical
static const float HEAD_BACK = BALL_RADIUS + HEAD_D / 2 + 0.01f;   // cabeça logo atrás da bola

// Swing (graus). Negativo = para trás (backswing), positivo = para frente.
static const float MAX_BACKSWING  = 70.0f;
static const float FOLLOW_THROUGH = 60.0f;
static const float SWING_SPEED    = 500.0f;    // graus por segundo na descida
static const float WRIST_RATIO    = 0.5f;      // o punho dobra metade do ombro

static bool  attached   = true;
static bool  swinging   = false;
static Vec3  anchor;                           // posição congelada (só quando desacoplado)
static float anchorYaw  = 0.0f;
static float swingAngle = 0.0f;
static float wristAngle = 0.0f;

static GLUquadric* quadric = nullptr;

// gluCylinder desenha ao longo de +Z; girar 90 graus em X faz ele "pendurar" para -Y
static void drawCylinderDown(float radius, float length) {
    glPushMatrix();
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    gluCylinder(quadric, radius, radius, length, 12, 1);
    glPopMatrix();
}

// Chamado pelo shot.cpp na tacada: desacopla o taco da bola
void club_release() {
    Vec3 b = ball_getPos();
    anchor    = { b.x, b.y - BALL_RADIUS, b.z };   // congela onde a tacada aconteceu
    anchorYaw = shot_getAimYaw();
    attached  = false;
    swinging  = true;
}

void club_update(float dt) {
    // Reacopla quando a bola parou e o jogo voltou para a mira
    if (!attached && game_getState() == STATE_AIMING && !ball_isMoving()) {
        attached = true;
        swinging = false;
    }

    if (attached) {
        // Backswing acompanha a barra de força
        swingAngle = shot_isCharging() ? -MAX_BACKSWING * shot_getPower() : 0.0f;
    } else if (swinging) {
        swingAngle += SWING_SPEED * dt;            // desce, passa pela bola e sobe
        if (swingAngle >= FOLLOW_THROUGH) {
            swingAngle = FOLLOW_THROUGH;
            swinging = false;
        }
    }
    wristAngle = WRIST_RATIO * swingAngle;
}

void club_draw() {
    if (!quadric) quadric = gluNewQuadric();       // criado no primeiro uso (precisa da janela)

    // Acoplado: lê a bola agora. Desacoplado: usa a cópia congelada.
    Vec3  base;
    float yaw;
    if (attached) {
        Vec3 b = ball_getPos();
        base = { b.x, b.y - BALL_RADIUS, b.z };
        yaw  = shot_getAimYaw();
    } else {
        base = anchor;
        yaw  = anchorYaw;
    }

    glPushMatrix();
    // Âncora: vai até a bola e vira para a mira (-yaw leva -Z até (sin a, 0, -cos a))
    glTranslatef(base.x, base.y, base.z);
    glRotatef(-yaw, 0.0f, 1.0f, 0.0f);

    // Mãos ao lado da bola + inclinação fixa do taco
    float lie = LIE_ANGLE * DEG2RAD;
    glTranslatef(-CLUB_LEN * sinf(lie), HEAD_H / 2 + CLUB_LEN * cosf(lie), HEAD_BACK);
    glRotatef(LIE_ANGLE, 0.0f, 0.0f, 1.0f);

    // Junta 1: ombro
    glRotatef(swingAngle, 1.0f, 0.0f, 0.0f);
    glColor3f(0.1f, 0.1f, 0.1f);                   // empunhadura de borracha
    drawCylinderDown(GRIP_R, GRIP_LEN);

    // Junta 2: punho, no fim da empunhadura
    glTranslatef(0.0f, -GRIP_LEN, 0.0f);
    glRotatef(wristAngle, 1.0f, 0.0f, 0.0f);

    lighting_setShiny(true);                       // metal brilha (especular da Beatriz)
    glColor3f(0.75f, 0.75f, 0.8f);                 // haste
    drawCylinderDown(SHAFT_R, SHAFT_LEN);

    // Cabeça, na ponta da haste
    glTranslatef(0.0f, -SHAFT_LEN, 0.0f);
    glColor3f(0.35f, 0.35f, 0.4f);
    glPushMatrix();                                // a escala vale SÓ para a cabeça
    glRotatef(-LIE_ANGLE, 0.0f, 0.0f, 1.0f);       // desfaz a inclinação: rente ao chão
    glScalef(HEAD_W, HEAD_H, HEAD_D);
    glutSolidCube(1.0);
    glPopMatrix();
    lighting_setShiny(false);

    glPopMatrix();
    glColor3f(1.0f, 1.0f, 1.0f);                   // convenção: devolve a cor branca
}