// flyover.h - Sobrevoo da câmera em curva de Bézier. Responsável: Beatriz
#ifndef FLYOVER_H
#define FLYOVER_H

#include "common.h"

void flyover_start(Vec3 ballPos);   // começa o sobrevoo (termina atrás da bola)
bool flyover_isActive();
void flyover_update(float dt);
Vec3 flyover_getEye(); // posição atual da câmera na curva
void flyover_keyboard(unsigned char key, Vec3 ballPos);   // V: inicia ou pula

#endif
