// course_layout.h - Posições e medidas fixas do campo.
// ARQUIVO COMPARTILHADO: a Beatriz usa para desenhar, o Luiz para a física.
//
//   z = -20  +-----------+
//            |     O     |  buraco (green plano)
//            |  ~morro~  |  superfície de Bézier
//            |     T     |  tee
//   z =   4  +-----------+
//         x = -6       x = 6
#ifndef COURSE_LAYOUT_H
#define COURSE_LAYOUT_H

#include "common.h"

// Limites internos do campo (onde ficam as muretas)
const float COURSE_MIN_X = -6.0f;
const float COURSE_MAX_X =  6.0f;
const float COURSE_MIN_Z = -20.0f;
const float COURSE_MAX_Z =  4.0f;
const float WALL_HEIGHT  =  0.3f;

// Bola, tee e buraco
const float BALL_RADIUS = 0.08f;
const float HOLE_RADIUS = 0.15f;
const Vec3  TEE_POS     = { 0.0f, 0.0f,   2.0f };
const Vec3  HOLE_POS    = { 0.0f, 0.0f, -16.0f };
const int   PAR         = 3;

// Área coberta pelo morro (fora dela o chão tem altura 0)
const float HILL_MIN_X = -6.0f;
const float HILL_MAX_X =  6.0f;
const float HILL_MIN_Z = -11.0f;
const float HILL_MAX_Z = -3.0f;

#endif
