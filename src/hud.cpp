// hud.cpp - Interface 2D (Aula 02: glOrtho). Responsável: Luiz
//
// Desenhada por último, por cima da cena 3D:
//   1) salva o estado (glPushAttrib) e as matrizes (glPushMatrix);
//   2) troca a projeção por glOrtho em PIXELS: (0,0) no canto inferior esquerdo;
//   3) desliga Z-buffer, luz e textura;
//   4) desenha texto (glutBitmapCharacter) e a barra de força;
//   5) restaura tudo (não "religa": devolve como estava).
#include "hud.h"
#include "game.h"
#include "shot.h"
#include "course.h"
#include "course_layout.h"
#include "texture.h"
#include "flyover.h"
#include <GL/glut.h>
#include <cstdio>

// Texto com sombra. A cor é "congelada" no glRasterPos: glColor vem ANTES.
static void drawText(float x, float y, const char* s, void* font, float r, float g, float b) {
    glColor3f(0, 0, 0);                            // sombra preta, 2 px para baixo/direita
    glRasterPos2f(x + 2, y - 2);
    for (const char* c = s; *c; c++) glutBitmapCharacter(font, *c);

    glColor3f(r, g, b);                            // texto
    glRasterPos2f(x, y);
    for (const char* c = s; *c; c++) glutBitmapCharacter(font, *c);
}

static int textWidth(const char* s, void* font) {
    int w = 0;
    for (const char* c = s; *c; c++) w += glutBitmapWidth(font, *c);
    return w;
}

static void drawCentered(int winW, float y, const char* s, void* font, float r, float g, float b) {
    drawText((winW - textWidth(s, font)) / 2.0f, y, s, font, r, g, b);
}

// Cor da ponta da barra: verde (0) -> amarelo (0,5) -> vermelho (1)
static void powerColor(float p, float* r, float* g) {
    if (p < 0.5f) { *r = 2 * p; *g = 0.8f; }              // R sobe: verde -> amarelo
    else          { *r = 1.0f;  *g = 0.8f * (2 - 2 * p); } // G desce: amarelo -> vermelho
}

static void drawPowerBar(float x, float y, float w, float h, float p) {
    glColor3f(0.15f, 0.15f, 0.15f);                // fundo
    glRectf(x, y, x + w, y + h);

    float r, g;                                    // preenchimento com degradê (Gouraud)
    powerColor(p, &r, &g);
    glBegin(GL_QUADS);
    glColor3f(0.0f, 0.8f, 0.0f); glVertex2f(x,         y);
    glColor3f(r, g, 0.0f);       glVertex2f(x + w * p, y);
    glColor3f(r, g, 0.0f);       glVertex2f(x + w * p, y + h);
    glColor3f(0.0f, 0.8f, 0.0f); glVertex2f(x,         y + h);
    glEnd();

    glColor3f(1, 1, 1);                            // moldura
    glLineWidth(1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}

void hud_draw(int winW, int winH) {
    // 1) Salva estado e matrizes
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT | GL_LINE_BIT);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, winW, 0, winH, -1, 1);              // 2) 1 unidade = 1 pixel
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // 3) Camada 2D pura
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glShadeModel(GL_SMOOTH);                       // degradê da barra mesmo no modo FLAT

    void* font  = GLUT_BITMAP_HELVETICA_18;
    void* small = GLUT_BITMAP_HELVETICA_12;
    void* big   = GLUT_BITMAP_TIMES_ROMAN_24;
    char buf[160];

    // 4a) Placar (canto superior esquerdo). Sem acentos: a fonte só tem ASCII.
    snprintf(buf, sizeof buf, "Buraco %d/%d   Par %d   Tacadas %d",
             course_getLevel() + 1, course_numLevels(), PAR, game_getStrokes());
    drawText(20, winH - 30, buf, font, 1, 1, 1);

    snprintf(buf, sizeof buf, "Mira %+.0f graus   Elevacao %.1f graus",
             shot_getAimYaw(), shot_getElevation());
    drawText(20, winH - 55, buf, font, 1, 1, 1);

    snprintf(buf, sizeof buf, "Textura: %s / %s",
             textures_getFilterName(), textures_getEnvName());
    drawText(20, winH - 78, buf, small, 0.9f, 0.9f, 0.9f);

    // 4b) Barra de força (canto inferior esquerdo)
    drawText(20, 50, "Forca", font, 1, 1, 1);
    drawPowerBar(20, 20, 300, 22, shot_getPower());

    // 4c) Ajuda (canto inferior direito)
    const char* help = "Setas: mira/elevacao   ESPACO: tacada   R: reiniciar   T/M: textura";
    drawText(winW - textWidth(help, small) - 20, 25, help, small, 0.9f, 0.9f, 0.9f);

    // 4d) Mensagens centrais, da mais importante para a menos importante
    if (flyover_isActive()) {
        drawCentered(winW, winH * 0.75f, "Sobrevoo - V para pular", font, 1, 1, 0.6f);
    } else if (game_getState() == STATE_HOLE_DONE) {
        drawCentered(winW, winH * 0.6f, game_getResultText(), big, 1, 0.9f, 0.2f);
        snprintf(buf, sizeof buf, "%d tacada(s) - par %d", game_getStrokes(), PAR);
        drawCentered(winW, winH * 0.6f - 35, buf, font, 1, 1, 1);
        if (game_isFinished()) {
            snprintf(buf, sizeof buf, "Fim de jogo! Total: %d tacadas (par %d)   R: repetir   ESC: sair",
                    game_getTotalStrokes(), game_getTotalPar());
            drawCentered(winW, winH * 0.6f - 70, buf, font, 1, 1, 1);
        }
    } else if (game_getNotice()[0] != '\0') {
        drawCentered(winW, winH * 0.6f, game_getNotice(), font, 1, 0.4f, 0.3f);
    } else if (shot_isCharging()) {
        drawCentered(winW, 80, "ESPACO para bater!", font, 1, 1, 0.6f);
    }

    // 5) Restaura matrizes e estado
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();
    glPopAttrib();
}