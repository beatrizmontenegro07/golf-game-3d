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
static bool inHole = false;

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
static const float HOLE_MAX_SPEED = 1.5f;    // m/s: mais rápido que isso passa por cima
static const float STEP_TOL       = 0.02f;   // folga para "estar em cima" de um obstáculo
static const float LEAVE_TOL      = 0.03f;   // chão sumiu mais que isso: volta ao ar

void ball_init() {
    pos = TEE_POS;
    pos.y = course_heightAt(pos.x, pos.z) + BALL_RADIUS;
    vel = { 0, 0, 0 };
    moving = false;
    rolling = false;
    shotStart = pos;
    outOfBounds = false;
    inHole = false;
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
    inHole = false;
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

static float clampf(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

// Altura do apoio sob (x, z): o terreno, ou o topo de um obstáculo SE a base
// da bola ('bottom') já estiver na altura dele. Senão o obstáculo é parede.
static float groundHeight(float x, float z, float bottom, bool* onObstacle) {
    float h = course_heightAt(x, z);
    *onObstacle = false;
    for (int i = 0; i < course_numObstacles(); i++) {
        Obstacle o = course_getObstacle(i);
        bool over = x >= o.minX && x <= o.maxX && z >= o.minZ && z <= o.maxZ;
        if (over && o.height <= bottom + STEP_TOL && o.height > h) {
            h = o.height;
            *onObstacle = true;
        }
    }
    return h;
}

static void stepAir(float dt) {
    float prevBottom = pos.y - BALL_RADIUS;      // base ANTES de mover: decide se o topo é chão

    vel.y -= GRAVITY * dt;
    pos.x += vel.x * dt;
    pos.y += vel.y * dt;
    pos.z += vel.z * dt;

    bool onObstacle;
    float h = groundHeight(pos.x, pos.z, prevBottom, &onObstacle);
    if (pos.y - BALL_RADIUS > h)
        return;                                  // ainda no ar

    // Tocou o chão (terreno ou topo de obstáculo)
    pos.y = h + BALL_RADIUS;
    Vec3 n = onObstacle ? Vec3{ 0, 1, 0 } : groundNormal(pos.x, pos.z);

    float vn = vel.x * n.x + vel.y * n.y + vel.z * n.z;
    if (vn >= 0) return;

    float vtx = vel.x - vn * n.x;
    float vty = vel.y - vn * n.y;
    float vtz = vel.z - vn * n.z;

    if (-vn < MIN_BOUNCE_SPEED) {
        rolling = true;
        vel = { vtx, 0.0f, vtz };
    } else {
        vel.x = vtx * BOUNCE_FRICTION - vn * RESTITUTION * n.x;
        vel.y = vty * BOUNCE_FRICTION - vn * RESTITUTION * n.y;
        vel.z = vtz * BOUNCE_FRICTION - vn * RESTITUTION * n.z;
    }
}

static void stepRoll(float dt) {
    bool onObstacle;
    groundHeight(pos.x, pos.z, pos.y - BALL_RADIUS, &onObstacle);

    float ax = 0, az = 0;
    if (!onObstacle) {                           // topo de obstáculo é plano
        float dhdx, dhdz;
        slopeAt(pos.x, pos.z, &dhdx, &dhdz);
        ax = -GRAVITY * dhdx;
        az = -GRAVITY * dhdz;
    }

    float speed = sqrtf(vel.x * vel.x + vel.z * vel.z);
    if (speed < STOP_SPEED && sqrtf(ax * ax + az * az) <= ROLL_DECEL) {
        vel = { 0, 0, 0 };
        moving = false;
        return;
    }

    vel.x += ax * dt;
    vel.z += az * dt;

    speed = sqrtf(vel.x * vel.x + vel.z * vel.z);
    if (speed > 0) {
        float newSpeed = fmaxf(0.0f, speed - ROLL_DECEL * dt);
        vel.x *= newSpeed / speed;
        vel.z *= newSpeed / speed;
    }

    pos.x += vel.x * dt;
    pos.z += vel.z * dt;

    // Gruda no chão; se o chão "sumiu" (borda do obstáculo), volta para o ar
    float h = groundHeight(pos.x, pos.z, pos.y - BALL_RADIUS, &onObstacle);
    if (pos.y - BALL_RADIUS > h + LEAVE_TOL) {
        rolling = false;                         // stepAir assume no próximo subpasso: ela cai
        vel.y = 0;
    } else {
        pos.y = h + BALL_RADIUS;
    }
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

// Esfera x retângulo (no plano XZ), só se a bola estiver abaixo do topo
static void collideObstacles() {
    for (int i = 0; i < course_numObstacles(); i++) {
        Obstacle o = course_getObstacle(i);
        if (pos.y - BALL_RADIUS >= o.height - STEP_TOL)
            continue;                                    // por cima: não é parede

        // 1) ponto do retângulo mais próximo do centro
        float cx = clampf(pos.x, o.minX, o.maxX);
        float cz = clampf(pos.z, o.minZ, o.maxZ);
        float dx = pos.x - cx, dz = pos.z - cz;
        float d2 = dx * dx + dz * dz;
        if (d2 >= BALL_RADIUS * BALL_RADIUS)
            continue;                                    // 2) longe: sem colisão

        // 3) normal e quanto empurrar
        float nx, nz, push;
        if (d2 > 1e-8f) {
            float d = sqrtf(d2);
            nx = dx / d;  nz = dz / d;
            push = BALL_RADIUS - d;
        } else {
            // Centro dentro da caixa: sai pela face mais próxima
            float left  = pos.x - o.minX, right = o.maxX - pos.x;
            float front = pos.z - o.minZ, back  = o.maxZ - pos.z;
            float m = fminf(fminf(left, right), fminf(front, back));
            nx = 0; nz = 0;
            if      (m == left)  nx = -1;
            else if (m == right) nx =  1;
            else if (m == front) nz = -1;
            else                 nz =  1;
            push = m + BALL_RADIUS;
        }

        // 4) corrige a posição e reflete a velocidade
        pos.x += nx * push;
        pos.z += nz * push;
        float vn = vel.x * nx + vel.z * nz;
        if (vn < 0) {                                    // só se estiver indo CONTRA o obstáculo
            vel.x -= (1 + WALL_RESTITUTION) * vn * nx;
            vel.z -= (1 + WALL_RESTITUTION) * vn * nz;
        }
    }
}

static bool checkHole() {
    float dx = pos.x - HOLE_POS.x, dz = pos.z - HOLE_POS.z;
    if (dx * dx + dz * dz > HOLE_RADIUS * HOLE_RADIUS) return false;   // fora da boca

    float speed = sqrtf(vel.x * vel.x + vel.z * vel.z);
    bool  low   = pos.y - BALL_RADIUS <= course_heightAt(pos.x, pos.z) + 0.05f;
    if (!low || vel.y > 0) return false;                              // voando ou subindo

    if (speed > HOLE_MAX_SPEED) {           // rápida: bate na borda e pula (pode cair na volta)
        vel.x *= 0.5f;
        vel.z *= 0.5f;
        vel.y  = speed * 0.3f;
        rolling = false;
        return false;
    }

    inHole  = true;
    moving  = false;
    rolling = false;
    vel = { 0, 0, 0 };
    pos = { HOLE_POS.x, -2 * BALL_RADIUS, HOLE_POS.z };   // abaixo do chão: o Z-buffer esconde
    printf("Bola no buraco!\n");
    return true;
}

void ball_draw() {
    static GLUquadric* quadric = nullptr;        // criado no 1º uso (precisa da janela já aberta)
    if (!quadric) {
        quadric = gluNewQuadric();
        gluQuadricTexture(quadric, GL_TRUE);     // gera (s,t): s dá a volta, t vai de polo a polo
        gluQuadricNormals(quadric, GLU_SMOOTH);  // uma normal por vértice: iluminação suave
    }

    // Rolamento
    static GLfloat spin[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };   // giro acumulado
    static Vec3 lastPos = pos;
    float dx = pos.x - lastPos.x, dz = pos.z - lastPos.z;
    float dist = sqrtf(dx * dx + dz * dz);
    lastPos = pos;
    if (dist > 0 && dist < 1.0f) {              
        glPushMatrix();
            glLoadIdentity();
            glRotatef(dist / BALL_RADIUS / DEG2RAD, dz, 0, -dx);   // giro novo
            glMultMatrixf(spin);                       
            glGetFloatv(GL_MODELVIEW_MATRIX, spin);
        glPopMatrix();
    }

    glPushMatrix();
        glTranslatef(pos.x, pos.y, pos.z);
        glMultMatrixf(spin);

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
        collideObstacles();
        if (checkHole()) return;      // já está no buraco: nada mais a fazer
    }

    if (!moving && !outOfBounds)
        printf("Bola parou em x=%.2f z=%.2f\n", pos.x, pos.z);
}

Vec3 ball_getPos()   { return pos; }
bool ball_isMoving() { return moving; }
bool ball_wasOutOfBounds() { return outOfBounds; }
bool ball_isInHole() { return inHole; }