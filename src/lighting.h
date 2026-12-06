// lighting.h - Luzes e sombreamento. Responsável: Beatriz
#ifndef LIGHTING_H
#define LIGHTING_H

void lighting_init();
void lighting_setPositions();
void lighting_keyboard(unsigned char key);

// Liga/desliga o brilho especular do material 
void lighting_setShiny(bool on);

#endif
