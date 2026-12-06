// course.h - Desenho do campo. Responsável: Beatriz
#ifndef COURSE_H
#define COURSE_H

#include "levels.h"   // struct Obstacle

void  course_init();
void  course_draw();
float course_heightAt(float x, float z);   // altura do chão

// Níveis 
int  course_getLevel(); // nível atual (0 = primeiro)
int  course_numLevels();
bool course_nextLevel(); // avança para o próximo nível

// Obstáculos do nível atual para a colisão da bola
int course_numObstacles();
Obstacle course_getObstacle(int i);

#endif
