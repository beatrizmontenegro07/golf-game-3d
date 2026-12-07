// ball.cpp - Física e desenho da bola. Responsável: Luiz
// ESBOÇO: bola parada no tee. TODO(Luiz): física, colisões, buraco, textura.
#include "ball.h"
#include "course.h"
#include "course_layout.h"
#include "texture.h"
#include <GL/glut.h>
#include <cmath>
#include <cstdio>

// Estado da bola
static Vec3 pos;
static Vec3 vel;
static Vec3 shotStart;               // onde a última tacada foi dada
static bool moving = false;
static bool rolling = false;
static bool outOfBounds = false;     // a última tacada saiu do campo?

// Constantes físicas (SI: metros, segundos)
static const int   SUBSTEPS         = 4;      // passos de física por frame
static const float MAX_SPEED        = 15.0f;  // m/s, trava de segurança
static const float RESTITUTION      = 0.45f;  // fração da velocidade vertical devolvida no quique
static const float BOUNCE_FRICTION  = 0.85f;  // fração da velocidade horizontal mantida no quique
static const float MIN_BOUNCE_SPEED = 1.0f;   // m/s: abaixo disso para de quicar e rola
static const float WALL_RESTITUTION = 0.7f;   // quique nas muretas
static const float ROLL_DECEL       = 1.2f;   // aceleracao do do atrito: F = u*m*g u = 0.12 (Grama) -> a = 0.12 * 9.8 -> 1.2 m/s2
static const float STOP_SPEED       = 0.05f;  // m/s: abaixo disso a bola para
static const float SLOPE_EPS = 0.05f;   // passo da diferença finita (m)

void ball_init() {
    pos = TEE_POS;
    pos.y = course_heightAt(pos.x, pos.z) + BALL_RADIUS;
    vel = { 0, 0, 0 };
    moving = false;
    rolling = false;
    shotStart = pos;
    outOfBounds = false;
}

void ball_launch(Vec3 v) {
    float speed = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
    if(speed > MAX_SPEED){
         v.x *= MAX_SPEED / speed;
        v.y *= MAX_SPEED / speed;
        v.z *= MAX_SPEED / speed;
    }
    shotStart = pos;
    outOfBounds = false;
    vel = v;
    moving = true;
    rolling = (v.y <= 0.1f); //verifica se ele nao esta com valor relativo a altura da bola
}

// Inclinação do terreno por diferença finita central
static void slopeAt(float x, float z, float* dhdx, float* dhdz) {
    *dhdx = (course_heightAt(x + SLOPE_EPS, z) - course_heightAt(x - SLOPE_EPS, z)) / (2 * SLOPE_EPS);
    *dhdz = (course_heightAt(x, z + SLOPE_EPS) - course_heightAt(x, z - SLOPE_EPS)) / (2 * SLOPE_EPS);
}

// Normal unitária do terreno: (-dh/dx, 1, -dh/dz) / comprimento
static Vec3 groundNormal(float x, float z) {
    float dhdx, dhdz;
    slopeAt(x, z, &dhdx, &dhdz);
    float len = sqrtf(dhdx * dhdx + 1.0f + dhdz * dhdz);
    return { -dhdx / len, 1.0f / len, -dhdz / len };
}

static void stepAir(float dt) {
    vel.y -= GRAVITY * dt;               // v = v + a·dt   (a = (0, -g, 0))
    pos.x += vel.x * dt;                 // p = p + v·dt   (com o v novo)
    pos.y += vel.y * dt;
    pos.z += vel.z * dt;

    float h = course_heightAt(pos.x, pos.z);
    if (pos.y - BALL_RADIUS > h)
        return;                          // base acima do chão: segue voando

    // Tocou o chão
    pos.y = h + BALL_RADIUS;                       // desfaz a penetração
    Vec3 n = groundNormal(pos.x, pos.z);

    float vn = vel.x * n.x + vel.y * n.y + vel.z * n.z;   // componente contra o chão
    if (vn >= 0) return;                           // já está se afastando do chão

    // Decompõe: v = vn·n (normal) + vt (tangencial)
    float vtx = vel.x - vn * n.x;
    float vty = vel.y - vn * n.y;
    float vtz = vel.z - vn * n.z;

    if (-vn < MIN_BOUNCE_SPEED) {                  // impacto fraco: passa a rolar
        rolling = true;
        vel = { vtx, 0.0f, vtz };                  // fica só com o deslizamento
    } else {                                       // quica: inverte a normal com perda
        vel.x = vtx * BOUNCE_FRICTION - vn * RESTITUTION * n.x;
        vel.y = vty * BOUNCE_FRICTION - vn * RESTITUTION * n.y;
        vel.z = vtz * BOUNCE_FRICTION - vn * RESTITUTION * n.z;
    }
}

static void stepRoll(float dt) {
    // Aceleração da rampa: a = -g · gradiente(h)
    float dhdx, dhdz;
    slopeAt(pos.x, pos.z, &dhdx, &dhdz);
    float ax = -GRAVITY * dhdx;
    float az = -GRAVITY * dhdz;

    // Para só se estiver devagar E a rampa não vencer o atrito (atrito estático)
    float speed = sqrtf(vel.x * vel.x + vel.z * vel.z);
    if (speed < STOP_SPEED && sqrtf(ax * ax + az * az) <= ROLL_DECEL) {
        vel = { 0, 0, 0 };
        moving = false;
        return;
    }

    vel.x += ax * dt;                              // a rampa acelera/freia
    vel.z += az * dt;

    // Atrito: reduz o MÓDULO, mantendo a direção (igual a antes)
    speed = sqrtf(vel.x * vel.x + vel.z * vel.z);
    if (speed > 0) {
        float newSpeed = fmaxf(0.0f, speed - ROLL_DECEL * dt);
        vel.x *= newSpeed / speed;
        vel.z *= newSpeed / speed;
    }

    pos.x += vel.x * dt;
    pos.z += vel.z * dt;
    pos.y = course_heightAt(pos.x, pos.z) + BALL_RADIUS;   // gruda no chão
}

// Bola passou por cima da mureta: volta para onde a tacada foi dada
static void goOutOfBounds() {
    printf("Fora do campo! Bola volta para x=%.2f z=%.2f\n", shotStart.x, shotStart.z);
    pos = shotStart;
    vel = { 0, 0, 0 };
    moving  = false;
    rolling = false;
    outOfBounds = true;
}

// Verificacao de colisao com a mureta, se tiver passado da altura da mureta ele volta para a ultima tacada
static void collideWalls() {
    float minX = COURSE_MIN_X + BALL_RADIUS, maxX = COURSE_MAX_X - BALL_RADIUS;
    float minZ = COURSE_MIN_Z + BALL_RADIUS, maxZ = COURSE_MAX_Z - BALL_RADIUS;

    bool crossing = pos.x < minX || pos.x > maxX || pos.z < minZ || pos.z > maxZ;
    if (!crossing) return;                         // longe das muretas: nada a fazer

    if (pos.y - BALL_RADIUS > WALL_HEIGHT) {       // base acima do topo da mureta
        goOutOfBounds();
        return;
    }

    // Abaixo do topo: bate e rebate (igual a antes)
    if (pos.x < minX) { pos.x = minX; if (vel.x < 0) vel.x = -vel.x * WALL_RESTITUTION; }
    if (pos.x > maxX) { pos.x = maxX; if (vel.x > 0) vel.x = -vel.x * WALL_RESTITUTION; }
    if (pos.z < minZ) { pos.z = minZ; if (vel.z < 0) vel.z = -vel.z * WALL_RESTITUTION; }
    if (pos.z > maxZ) { pos.z = maxZ; if (vel.z > 0) vel.z = -vel.z * WALL_RESTITUTION; }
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

void ball_update(float dt) {
    if (!moving) return;

    float h = dt / SUBSTEPS;
    for (int i = 0; i < SUBSTEPS && moving; i++) {
        if (rolling) stepRoll(h);
        else         stepAir(h);
        collideWalls();
    }

    if (!moving && !outOfBounds)   // diagnóstico temporário
        printf("Bola parou em x=%.2f z=%.2f\n", pos.x, pos.z);
}

Vec3 ball_getPos()   { return pos; }
bool ball_isMoving() { return moving; }
bool ball_isInHole() { return false; }
bool ball_wasOutOfBounds() { return outOfBounds; }