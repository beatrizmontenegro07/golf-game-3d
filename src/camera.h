// camera.h - Projeção e câmera. Responsável: Beatriz
#ifndef CAMERA_H
#define CAMERA_H

#include "common.h"

// Configura a projeção e a câmera olhando para 'target' na direção da mira.
void camera_setup(int winW, int winH, Vec3 target, float aimYaw);
void camera_keyboard(unsigned char key);

#endif
