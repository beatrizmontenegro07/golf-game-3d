// main.cpp - Janela, callbacks GLUT e laço do jogo. Responsável: Beatriz

#include <GL/glut.h>
#include <cstdlib>

#include "common.h"
#include "camera.h"
#include "flyover.h"
#include "lighting.h"
#include "course.h"
#include "scenery.h"
#include "texture.h"
#include "ball.h"
#include "shot.h"
#include "club.h"
#include "game.h"
#include "hud.h"

static int winW = 1024;
static int winH = 720;

// Ordem de desenho: câmera -> luzes -> paisagem -> campo -> bola -> taco -> prévia -> HUD
static void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    camera_setup(winW, winH, ball_getPos(), shot_getAimYaw());
    lighting_setPositions();

    scenery_draw();
    course_draw();
    ball_draw();
    club_draw();
    if (game_getState() == STATE_AIMING && !flyover_isActive())
        shot_drawPreview();

    hud_draw(winW, winH);

    glutSwapBuffers();
}

static void reshape(int w, int h) {
    winW = w;
    winH = (h > 0) ? h : 1;
    glViewport(0, 0, winW, winH);
}

static void keyboard(unsigned char key, int, int) {
    if (key == 27) exit(0);   // ESC
    flyover_keyboard(key, ball_getPos());
    if (flyover_isActive()) return;   // durante o sobrevoo, as teclas do jogo ficam desligadas
    camera_keyboard(key);
    lighting_keyboard(key);
    textures_keyboard(key);
    shot_keyboard(key);
}

static void special(int key, int, int) {
    if (flyover_isActive()) return;
    shot_special(key);
}

// Atualiza o jogo a cada TIMER_MS
static void timer(int) {
    if (flyover_isActive()) {
        flyover_update(DT);   // jogo pausado 
    } else {
        shot_update(DT);
        ball_update(DT);
        club_update(DT);
        game_update(DT);
    }

    glutPostRedisplay();
    glutTimerFunc(TIMER_MS, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);   // GLUT_DEPTH: Z-buffer
    glutInitWindowSize(winW, winH);
    glutCreateWindow("Golf Game 3D");

    glClearColor(0.53f, 0.81f, 0.92f, 1.0f);   // céu
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);

    textures_init();
    lighting_init();
    course_init();
    scenery_init();
    ball_init();
    flyover_start(ball_getPos());  

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);
    glutTimerFunc(TIMER_MS, timer, 0);

    glutMainLoop();
    return 0;
}
