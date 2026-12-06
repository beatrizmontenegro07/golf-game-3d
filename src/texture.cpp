// texture.cpp - Texturas procedurais (Aula 05). Responsável: Luiz
// ESBOÇO. TODO(Luiz): gerar texturas, mipmaps, filtros, GL_REPEAT/GL_CLAMP.
#include "texture.h"

static GLuint textures[TEX_COUNT] = { 0 };

void textures_init() {
}

GLuint textures_get(TexId id) {
    return textures[id];
}

void textures_keyboard(unsigned char key) {
    (void)key;
}
