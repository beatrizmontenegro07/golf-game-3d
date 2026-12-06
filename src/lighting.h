// lighting.h - Luzes e sombreamento (Aula 04). Responsável: Beatriz
#ifndef LIGHTING_H
#define LIGHTING_H

void lighting_init();
void lighting_setPositions();   // chamar a cada frame, logo DEPOIS da câmera
void lighting_keyboard(unsigned char key);

#endif
