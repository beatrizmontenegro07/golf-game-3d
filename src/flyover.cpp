// flyover.cpp - Sobrevoo da câmera em curva de Bézier Responsável: Beatriz

#include "flyover.h"

static const float DURATION = 5.0f;   // duração do sobrevoo (segundos)

static Vec3  points[4]; // pontos de controle da curva
static bool  active  = false;
static float elapsed = 0.0f;

void flyover_start(Vec3 ballPos) {
    points[0] = {  0.0f, 14.0f, -32.0f };   // início: atrás do buraco
    points[1] = { 20.0f, 12.0f, -20.0f };   // puxa a curva para a direita do campo
    points[2] = { 18.0f,  8.0f,  12.0f };   // puxa a curva para trás do tee
    points[3] = { ballPos.x, ballPos.y + 1.8f, ballPos.z + 4.0f };   // fim: câmera normal

    elapsed = 0.0f;
    active = true;
}

bool flyover_isActive() {
    return active;
}

void flyover_update(float dt) {
    if (!active) return;
    elapsed += dt;
    if (elapsed >= DURATION)
        active = false; // se terminou, a camera normal assume
}

// Posição da câmera na curva
Vec3 flyover_getEye() {
    float t = elapsed / DURATION;   // de 0 a 1
    float s = 1 - t;
    float b0 = s * s * s;
    float b1 = 3 * t * s * s;
    float b2 = 3 * t * t * s;
    float b3 = t * t * t;

    Vec3 p;
    p.x = b0 * points[0].x + b1 * points[1].x + b2 * points[2].x + b3 * points[3].x;
    p.y = b0 * points[0].y + b1 * points[1].y + b2 * points[2].y + b3 * points[3].y;
    p.z = b0 * points[0].z + b1 * points[1].z + b2 * points[2].z + b3 * points[3].z;
    return p;
}

void flyover_keyboard(unsigned char key, Vec3 ballPos) {
    if (key != 'v' && key != 'V') return;
    if (active) active = false;   // V durante o sobrevoo: pula
    else flyover_start(ballPos);
}
