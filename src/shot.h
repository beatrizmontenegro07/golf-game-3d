// shot.h - Mira, força e prévia da trajetória (Aula 06). Responsável: Luiz
#ifndef SHOT_H
#define SHOT_H

void  shot_update(float dt);      // barra de força oscilando
void  shot_drawPreview();         // curva de Bézier com glMap1f
void  shot_keyboard(unsigned char key);
void  shot_special(int key);      // setas
float shot_getAimYaw();           // graus, 0 = em direção ao buraco (-Z)
float shot_getPower();            // 0 a 1 (para o HUD)
bool  shot_isCharging();          // barra de força ativa (o taco faz o backswing)
float shot_getElevation();        // graus, 0 = putt
void shot_reset();

#endif
