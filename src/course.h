// course.h - Desenho do campo. Responsável: Beatriz
#ifndef COURSE_H
#define COURSE_H

void  course_init();
void  course_draw();
float course_heightAt(float x, float z);   // altura do chão
void  course_keyboard(unsigned char key);

#endif
