// lighting.cpp - Luzes e sombreamento. Responsável: Beatriz

#include "lighting.h"
#include "course_layout.h"
#include <GL/glut.h>

static bool spotOn = true;
static bool night  = false;

static const float SPOT_HEIGHT = 4.0f;   // altura do holofote acima do buraco

// Modo dia/noite
static void lightingMode() {
    // Luz ambiente global 
    GLfloat globalAmbient[] = { night ? 0.02f : 0.2f, night ? 0.02f : 0.2f, night ? 0.05f : 0.2f, 1.0f };

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globalAmbient);

    if (night) {
        GLfloat ambient[]  = { 0.05f, 0.05f, 0.10f, 1.0f };   // quase escuro
        GLfloat diffuse[]  = { 0.15f, 0.15f, 0.25f, 1.0f };
        GLfloat specular[] = { 0.10f, 0.10f, 0.15f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT,  ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE,  diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
        glClearColor(0.02f, 0.03f, 0.10f, 1.0f);   // céu noturno
    } else {
        GLfloat ambient[]  = { 0.30f, 0.30f, 0.30f, 1.0f };
        GLfloat diffuse[]  = { 0.80f, 0.80f, 0.80f, 1.0f };
        GLfloat specular[] = { 1.00f, 1.00f, 1.00f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT,  ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE,  diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
        glClearColor(0.53f, 0.81f, 0.92f, 1.0f);   // céu de dia
    }
}

// Holofote
static void initSpot() {
    GLfloat ambient[]  = { 0.0f, 0.0f, 0.0f, 1.0f };
    GLfloat diffuse[]  = { 1.0f, 0.95f, 0.7f, 1.0f };
    GLfloat specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glLightfv(GL_LIGHT1, GL_AMBIENT,  ambient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE,  diffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, specular);

    glLightf(GL_LIGHT1, GL_SPOT_CUTOFF,   25.0f); 
    glLightf(GL_LIGHT1, GL_SPOT_EXPONENT, 10.0f);

    // Atenuação
    glLightf(GL_LIGHT1, GL_CONSTANT_ATTENUATION,  1.0f);
    glLightf(GL_LIGHT1, GL_LINEAR_ATTENUATION,    0.05f);
    glLightf(GL_LIGHT1, GL_QUADRATIC_ATTENUATION, 0.01f);
}

void lighting_init() {
    lightingMode();
    initSpot();

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    lighting_setShiny(true);  
    glShadeModel(GL_SMOOTH);
}

void lighting_setPositions() {
    GLfloat sun[] = { 1.0f, 0.6f, 0.3f, 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, sun);

    GLfloat spotPos[] = { HOLE_POS.x, SPOT_HEIGHT, HOLE_POS.z, 1.0f };
    GLfloat spotDir[] = { 0.0f, -1.0f, 0.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, spotPos);
    glLightfv(GL_LIGHT1, GL_SPOT_DIRECTION, spotDir);
}

void lighting_setShiny(bool on) {
    GLfloat white[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat none[]  = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, on ? white : none);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, on ? 80.0f : 0.0f);
}

void lighting_keyboard(unsigned char key) {
    switch (key) {
        case '1':
            spotOn = !spotOn;
            if (spotOn) glEnable(GL_LIGHT1); else glDisable(GL_LIGHT1);
            break;
        case 'n': case 'N':
            night = !night;
            lightingMode();
            break;
    }
}
