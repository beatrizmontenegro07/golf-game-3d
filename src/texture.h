// texture.h - Texturas procedurais (Aula 05). Responsável: Luiz
#ifndef TEXTURE_H
#define TEXTURE_H

#include <GL/gl.h>

enum TexId { TEX_GRASS, TEX_FLAG, TEX_BALL, TEX_COUNT };

void   textures_init();          // chamar depois de criar a janela
GLuint textures_get(TexId id);   // 0 = sem textura (seguro no glBindTexture)
void   textures_keyboard(unsigned char key);

// Para o HUD mostrar o estado atual
const char* textures_getFilterName();
const char* textures_getEnvName();

#endif
