// course.cpp - Desenho do campo. Responsável: Beatriz
// TODO(Beatriz): texturas.

#include "course.h"
#include "course_layout.h"
#include "lighting.h"
#include "texture.h"
#include <GL/glut.h>
#include <cmath>

// Morro (superfície de Bézier com 16 pontos de controle)
static const int   HILL_GRID = 20;
static GLfloat hill[4][4][3];

// Medidas da bandeira
static const float POLE_HEIGHT = 1.5f;
static const float POLE_RADIUS = 0.02f;
static const float CLOTH_WIDTH  = 0.5f;
static const float CLOTH_HEIGHT = 0.3f;

static GLUquadric* quadric = nullptr;   // criado uma vez em course_init

// constantes para obstaculos e tuneis de um nivel
static const int   MAX_OBSTACLES      = 64;
static const float TUNNEL_WALL_THICK  = 0.1f; // espessura das paredes 
static const float TUNNEL_WALL_HEIGHT = 0.2f;   // altura
static int level = 0; // índice do nível atual
static Obstacle obstacles[MAX_OBSTACLES]; // lista de obstaculos no nivel atual
static int numObstacles = 0;

// Caixa de (x1,z1) até (x2,z2) com altura h
static void drawBox(float x1, float z1, float x2, float z2, float h) {
    glPushMatrix();
    glTranslatef((x1 + x2) / 2, h / 2, (z1 + z2) / 2);
    glScalef(x2 - x1, h, z2 - z1);
    glutSolidCube(1.0);
    glPopMatrix();
}

static const float GROUND_CELL = 0.5f;

static void drawGround() {
    GLuint tex = textures_get(TEX_GRASS);
    if (tex) { glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, tex); }

    glColor3f(1, 1, 1);                 // era verde; a cor agora vem da textura
    glNormal3f(0, 1, 0);
    glBegin(GL_QUADS);
    for (float x = COURSE_MIN_X; x < COURSE_MAX_X; x += GROUND_CELL) {
        for (float z = COURSE_MIN_Z; z < COURSE_MAX_Z; z += GROUND_CELL) {
            // 1 cópia da textura a cada 2 m: (s,t) = (x/2, z/2). Passa de 1 -> GL_REPEAT ladrilha
            glTexCoord2f(x / 2,                 (z + GROUND_CELL) / 2); glVertex3f(x,               0, z + GROUND_CELL);
            glTexCoord2f((x + GROUND_CELL) / 2, (z + GROUND_CELL) / 2); glVertex3f(x + GROUND_CELL, 0, z + GROUND_CELL);
            glTexCoord2f((x + GROUND_CELL) / 2, z / 2);                 glVertex3f(x + GROUND_CELL, 0, z);
            glTexCoord2f(x / 2,                 z / 2);                 glVertex3f(x,               0, z);
        }
    }
    glEnd();

    if (tex) { glBindTexture(GL_TEXTURE_2D, 0); glDisable(GL_TEXTURE_2D); }
}

// Cria os 16 pontos de controle
static void initHill(float height) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            bool center = (i == 1 || i == 2) && (j == 1 || j == 2);
            hill[i][j][0] = HILL_MIN_X + j * (HILL_MAX_X - HILL_MIN_X) / 3;
            hill[i][j][1] = center ? height : 0.0f;
            hill[i][j][2] = HILL_MAX_Z - i * (HILL_MAX_Z - HILL_MIN_Z) / 3;
        }
    }
}

static void drawHill() {
    // Coordenadas de textura nos 4 cantos do morro, com a MESMA regra do chão (x/2, z/2).
    // [linha = v (z)][coluna = u (x)][s,t]
    GLfloat texPts[2][2][2] = {
        { { HILL_MIN_X / 2, HILL_MAX_Z / 2 }, { HILL_MAX_X / 2, HILL_MAX_Z / 2 } },
        { { HILL_MIN_X / 2, HILL_MIN_Z / 2 }, { HILL_MAX_X / 2, HILL_MIN_Z / 2 } },
    };
    GLuint tex = textures_get(TEX_GRASS);
    if (tex) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, tex);
        //       alvo                     u1 u2 ustride uordem  v1 v2 vstride vordem
        glMap2f(GL_MAP2_TEXTURE_COORD_2, 0, 1, 2,      2,      0, 1, 4,      2, &texPts[0][0][0]);
        glEnable(GL_MAP2_TEXTURE_COORD_2);
    }

    glMap2f(GL_MAP2_VERTEX_3, 0, 1, 3, 4, 0, 1, 12, 4, &hill[0][0][0]);
    glEnable(GL_MAP2_VERTEX_3);
    glEnable(GL_AUTO_NORMAL);

    glMapGrid2f(HILL_GRID, 0, 1, HILL_GRID, 0, 1);
    glColor3f(1, 1, 1);                                    // era verde
    glEvalMesh2(GL_FILL, 0, HILL_GRID, 0, HILL_GRID);

    glDisable(GL_AUTO_NORMAL);
    glDisable(GL_MAP2_VERTEX_3);
    if (tex) {
        glDisable(GL_MAP2_TEXTURE_COORD_2);
        glBindTexture(GL_TEXTURE_2D, 0);
        glDisable(GL_TEXTURE_2D);
    }
}

// Polinômios de Bernstein de grau 3
static float bernstein(int k, float t) {
    float s = 1 - t;
    switch (k) {
        case 0:  return s * s * s;
        case 1:  return 3 * t * s * s;
        case 2:  return 3 * t * t * s;
        default: return t * t * t;
    }
}

static void drawWalls() {
    float t = 0.3f;  // espessura
    glColor3f(0.55f, 0.35f, 0.2f);
    drawBox(COURSE_MIN_X - t, COURSE_MIN_Z, COURSE_MIN_X, COURSE_MAX_Z, WALL_HEIGHT);         // esquerda
    drawBox(COURSE_MAX_X, COURSE_MIN_Z, COURSE_MAX_X + t, COURSE_MAX_Z, WALL_HEIGHT);         // direita
    drawBox(COURSE_MIN_X - t, COURSE_MIN_Z - t, COURSE_MAX_X + t, COURSE_MIN_Z, WALL_HEIGHT); // fundo
    drawBox(COURSE_MIN_X - t, COURSE_MAX_Z, COURSE_MAX_X + t, COURSE_MAX_Z + t, WALL_HEIGHT); // frente
}

static void drawHole() {
    glPushMatrix();
    glTranslatef(HOLE_POS.x, 0.005f, HOLE_POS.z);  // um pouco acima do chão
    glRotatef(-90, 1, 0, 0);                       
    glColor3f(0.05f, 0.05f, 0.05f);
    gluDisk(quadric, 0, HOLE_RADIUS, 24, 1);
    glPopMatrix();
}

static void drawCloth() {
    GLuint tex = textures_get(TEX_FLAG);
    if (tex) { glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, tex); }

    glColor3f(1, 1, 1);               // era vermelho; o vermelho agora está na textura
    glNormal3f(0, 0, 1);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 1); glVertex3f(0, 0, 0);                         // canto superior esquerdo
    glTexCoord2f(0, 0); glVertex3f(0, -CLOTH_HEIGHT, 0);
    glTexCoord2f(1, 0); glVertex3f(CLOTH_WIDTH, -CLOTH_HEIGHT, 0);
    glTexCoord2f(1, 1); glVertex3f(CLOTH_WIDTH, 0, 0);
    glEnd();

    if (tex) { glBindTexture(GL_TEXTURE_2D, 0); glDisable(GL_TEXTURE_2D); }
}

// Bandeira 
static void drawFlag() {
    glPushMatrix();
    glTranslatef(HOLE_POS.x, HOLE_POS.y, HOLE_POS.z);   // translate até o buraco

    // desenha o mastro 
    glPushMatrix();
    glRotatef(-90, 1, 0, 0);
    glColor3f(0.95f, 0.95f, 0.95f);
    lighting_setShiny(true);  
    gluCylinder(quadric, POLE_RADIUS, POLE_RADIUS, POLE_HEIGHT, 12, 1);
    lighting_setShiny(false);
    glPopMatrix();

    // bandeira
    glPushMatrix();
    glTranslatef(0, POLE_HEIGHT, 0); //move pro topo do mastro
    drawCloth();
    glPopMatrix();

    glPopMatrix();
}

// Adiciona um obstáculo
static void addObstacle(Obstacle o) {
    if (numObstacles < MAX_OBSTACLES)
        obstacles[numObstacles++] = o;
}

// monta a lista de colisão e ajusta o morro com base no nivel
static void loadLevel(int i) {
    level = i;
    const Level& lv = levels_get(i);

    numObstacles = 0;
    for (int k = 0; k < lv.numObstacles; k++)
        addObstacle(lv.obstacles[k]);

    // Cada túnel vira duas paredes finas, uma de cada lado, centradas no raio
    for (int k = 0; k < lv.numTunnels; k++) {
        const Tunnel& t = lv.tunnels[k];
        float zMin = fmin(t.z1, t.z2), zMax = fmax(t.z1, t.z2);
        float half = TUNNEL_WALL_THICK / 2;
        addObstacle({ t.x - t.radius - half, zMin, t.x - t.radius + half, zMax, TUNNEL_WALL_HEIGHT });
        addObstacle({ t.x + t.radius - half, zMin, t.x + t.radius + half, zMax, TUNNEL_WALL_HEIGHT });
    }

    initHill(lv.hillHeight); 
}

// desenha os obstaculos
static void drawObstacles() {
    glColor3f(0.75f, 0.5f, 0.25f);  
    for (int i = 0; i < numObstacles; i++) {
        const Obstacle& o = obstacles[i];
        drawBox(o.minX, o.minZ, o.maxX, o.maxZ, o.height);
    }
}

// desenha o tunel
static void drawTunnel(const Tunnel& t) {
    const int SEGMENTS = 16;
    glColor3f(0.85f, 0.55f, 0.2f);
    glBegin(GL_QUAD_STRIP);
    for (int i = 0; i <= SEGMENTS; i++) {
        float a = PI * i / SEGMENTS;   // de 0 a 180 graus
        float x = t.x + t.radius * cos(a);
        float y = t.radius * sin(a);
        glNormal3f(cos(a), sin(a), 0);   // normal aponta para fora do cilindro
        glVertex3f(x, y, t.z1);
        glVertex3f(x, y, t.z2);
    }
    glEnd();
}

void course_init() {
    quadric = gluNewQuadric();
    loadLevel(0);
}

void course_draw() {
    drawGround();
    drawHill();
    drawWalls();
    drawObstacles();
    const Level& lv = levels_get(level);
    for (int i = 0; i < lv.numTunnels; i++)
        drawTunnel(lv.tunnels[i]);
    drawHole();
    drawFlag();
    glColor3f(1, 1, 1);
}

// Altura do terreno em (x, z) usada pela física da bola
float course_heightAt(float x, float z) {

    if (x < HILL_MIN_X || x > HILL_MAX_X || z < HILL_MIN_Z || z > HILL_MAX_Z)
        return 0.0f;   // bola ta no chão plano

    float u = (x - HILL_MIN_X) / (HILL_MAX_X - HILL_MIN_X);
    float v = (HILL_MAX_Z - z) / (HILL_MAX_Z - HILL_MIN_Z);

    float h = 0;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            h += bernstein(i, v) * bernstein(j, u) * hill[i][j][1];
    return h;
}

int course_getLevel()   { return level; }
int course_numLevels()  { return levels_count(); }

bool course_nextLevel() {
    if (level + 1 >= levels_count()) return false;   // já era o último
    loadLevel(level + 1);
    return true;
}

int course_numObstacles() { return numObstacles; }
Obstacle course_getObstacle(int i) { return obstacles[i]; }
