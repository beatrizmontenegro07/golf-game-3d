// camera.cpp - Projeção e câmera (Aula 02). Responsável: Beatriz
// TODO(Beatriz): vista de cima com glOrtho (tecla C) e sobrevoo.
#include "camera.h"
#include <GL/glut.h>
#include <cmath>

void camera_setup(int winW, int winH, Vec3 target, float aimYaw) {
    // Projeção em perspectiva
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)winW / winH, 0.1, 200.0);

    // Câmera atrás da bola
    float a = aimYaw * DEG2RAD;
    float eyeX = target.x - sin(a) * 4.0f;
    float eyeY = target.y + 1.8f;
    float eyeZ = target.z + cos(a) * 4.0f;

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(eyeX, eyeY, eyeZ,              // lookfrom
              target.x, target.y, target.z,  // lookat
              0.0, 1.0, 0.0);                // vup
}

void camera_keyboard(unsigned char key) {
    (void)key;
}
