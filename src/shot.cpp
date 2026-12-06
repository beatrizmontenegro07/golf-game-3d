// shot.cpp - Mira, força e prévia da trajetória. Responsável: Luiz
// ESBOÇO: setas esquerda/direita giram a mira (para testar a câmera).
// TODO(Luiz): elevação, barra de força, tacada, prévia com glMap1f.
#include "shot.h"
#include <GL/glut.h>

static float aimYaw = 0.0f;

void shot_update(float dt) {
    (void)dt;
}

void shot_drawPreview() {
}

void shot_keyboard(unsigned char key) {
    (void)key;
}

void shot_special(int key) {
    if (key == GLUT_KEY_LEFT)  aimYaw -= 3.0f;
    if (key == GLUT_KEY_RIGHT) aimYaw += 3.0f;
}

float shot_getAimYaw() { return aimYaw; }
float shot_getPower()  { return 0.0f; }
