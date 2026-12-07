// texture.cpp - Texturas procedurais (Aula 05). Responsável: Luiz
//
// As imagens são geradas pelo próprio código (sem arquivos externos):
//   TEX_GRASS: listras de grama aparada + ruído   -> GL_REPEAT (ladrilha o chão)
//   TEX_FLAG:  vermelho com borda branca          -> GL_CLAMP_TO_EDGE (uma cópia só)
//   TEX_BALL:  branco com "covinhas" cinzas       -> GL_REPEAT (costura do gluSphere)
//
// Modo de ambiente fixo em GL_MODULATE
#include "texture.h"
#include <GL/glu.h>
#include <cstdlib>
#include <cstdio>

// Cada textura tera 64x64 pixels (potência de 2, exigida pelo gluBuild2DMipmaps)
static const int TEX_SIZE = 64;

static GLuint textures[TEX_COUNT] = { 0 };


struct RGB { GLubyte r, g, b; };

// Retorna o valor truncado entre 0 e 255.
// A variável é GLubyte (sem sinal, 0..255). GLbyte (com sinal) só vai de -128 a 127.
static GLubyte clambyte(int v) {
    GLubyte n;

    if (v < 0)
        n = 0;
    else {
        if (v > 255)
            n = 255;
        else
            n = v;
    }
    return n;
}

static GLuint upload(const RGB* pixels, GLint wrap) {
    GLuint id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);

    // Wrap: o que fazer quando a coordenada (s,t) sai de [0,1]
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);

    // MAG: textura AMPLIADA (perto da câmera). Mipmap não se aplica aqui.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // MIN: textura REDUZIDA (longe/inclinada). É aqui que o mipmap ajuda.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);   // linhas sem preenchimento entre si

    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, TEX_SIZE, TEX_SIZE,
                    GL_RGB, GL_UNSIGNED_BYTE, pixels);

    glBindTexture(GL_TEXTURE_2D, 0);         // "desseleciona": ninguém altera esta por engano
    return id;
}

// ---------- Geradores de imagem (cada pixel: img[y * TEX_SIZE + x]) ----------

// Grama: 8 listras alternando claro/escuro + ruído aleatório por pixel.
static void makeGrass(RGB* img) {
    for (int y = 0; y < TEX_SIZE; y++) {
        for (int x = 0; x < TEX_SIZE; x++) {
            bool light = (x / 8) % 2 == 0;     // largura de 8 pixels por listra
            int noise  = rand() % 30 - 15;     // -15..+14
            int g      = (light ? 170 : 140) + noise;
            img[y * TEX_SIZE + x] = { clambyte(40 + noise / 2), clambyte(g), 40 };
        }
    }
}

// Bandeira: vermelho com borda branca de 4 pixels
static void makeFlag(RGB* img) {
    for (int y = 0; y < TEX_SIZE; y++) {
        for (int x = 0; x < TEX_SIZE; x++) {
            bool border = x < 4 || y < 4 || x >= TEX_SIZE - 4 || y >= TEX_SIZE - 4;
            img[y * TEX_SIZE + x] = border ? RGB{ 255, 255, 255 } : RGB{ 210, 20, 20 };
        }
    }
}

// Bola: branca com covinhas cinzas em grade (um disco pequeno no centro de cada célula 8x8)
static void makeBall(RGB* img) {
    for (int y = 0; y < TEX_SIZE; y++) {
        for (int x = 0; x < TEX_SIZE; x++) {
            int dx = x % 8 - 4;                // posição relativa ao centro da célula
            int dy = y % 8 - 4;
            bool dimple = dx * dx + dy * dy <= 3;
            img[y * TEX_SIZE + x] = dimple ? RGB{ 170, 170, 170 } : RGB{ 250, 250, 250 };
        }
    }
}

// ---------- Interface pública ----------

void textures_init() {
    static RGB img[TEX_SIZE * TEX_SIZE];   // static: 12 KB fora da pilha, reutilizado
    srand(42);                             // semente fixa: a grama sai igual em toda execução

    // gluBuild2DMipmaps COPIA os pixels, então o mesmo vetor serve para as três
    makeGrass(img); textures[TEX_GRASS] = upload(img, GL_REPEAT);
    makeFlag(img);  textures[TEX_FLAG]  = upload(img, GL_CLAMP_TO_EDGE);
    makeBall(img);  textures[TEX_BALL]  = upload(img, GL_REPEAT);

    // Modo de ambiente: estado da UNIDADE de textura (global), não do objeto
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    printf("Texturas: grama=%u bandeira=%u bola=%u  erro GL=0x%x\n",
        textures[TEX_GRASS], textures[TEX_FLAG], textures[TEX_BALL], glGetError());
}

GLuint textures_get(TexId id) {
    return textures[id];
}

