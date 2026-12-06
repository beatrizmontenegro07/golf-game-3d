// camera.cpp - Projeção e câmera (Aula 02). Responsável: Beatriz
#include "camera.h"
#include "course_layout.h"
#include "flyover.h"
#include <GL/glut.h>
#include <cmath>

static bool topView = false;

// Câmera atrás da bola
static void mainCamera(int winW, int winH, Vec3 target, float aimYaw) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)winW / winH, 0.1, 200.0);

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

// Vista de cima do campo 
static void topCamera(int winW, int winH) {
    // Centro do campo
    float cx = (COURSE_MIN_X + COURSE_MAX_X) / 2;
    float cz = (COURSE_MIN_Z + COURSE_MAX_Z) / 2;

    // Metade da altura visível 
    float halfH = (COURSE_MAX_Z - COURSE_MIN_Z) / 2 + 1.0f;
    float halfW = halfH * winW / winH;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-halfW, halfW, -halfH, halfH, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(cx, 50.0, cz,      // lookfrom: acima do centro
              cx, 0.0,  cz,      // lookat: centro do campo
              0.0, 0.0, -1.0);   // vup = -Z: o buraco fica no topo da tela
}

// Sobrevoo no campo
static void flyoverCamera(int winW, int winH, Vec3 target) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)winW / winH, 0.1, 200.0);

    Vec3 eye = flyover_getEye();
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(eye.x, eye.y, eye.z,// lookfrom: ponto da curva
              target.x, target.y, target.z, // lookat: a bola
              0.0, 1.0, 0.0);
}

void camera_setup(int winW, int winH, Vec3 target, float aimYaw) {
    if (flyover_isActive())
        flyoverCamera(winW, winH, target);
    else if (topView)
        topCamera(winW, winH);
    else
        mainCamera(winW, winH, target, aimYaw);
}

void camera_keyboard(unsigned char key) {
    if (key == 'c' || key == 'C')
        topView = !topView;
}
