// common.h - Tipos e constantes usados por todos os módulos.
// ARQUIVO COMPARTILHADO: combinar antes de mudar.
//
// Convenções:
//   - 1 unidade = 1 metro, eixo Y para cima.
//   - Tee em z positivo, buraco em z negativo (a tacada vai para -Z).
//   - Ângulos em graus (converter com DEG2RAD antes de sin/cos).
//   - Toda função *_draw() usa glPushMatrix/glPopMatrix e volta a cor para branco.
//
// Teclas de cada integrante:
//   Beatriz: C câmera | V sobrevoo | 1 2 luzes | N noite | G flat/smooth
//            Z depth test | O polygon offset | X wireframe | E edição do morro
//   Luiz:    setas mira | ESPAÇO tacada | R reiniciar | T filtro | M modo textura
//            [ ] densidade da prévia
#ifndef COMMON_H
#define COMMON_H

const float PI      = 3.14159265f;
const float DEG2RAD = PI / 180.0f;
const float GRAVITY = 9.8f;

const int   TIMER_MS = 16;            // intervalo do timer (~60 FPS)
const float DT       = 1.0f / 60.0f;  // passo da física, em segundos

struct Vec3 {
    float x, y, z;
};

enum GameState {
    STATE_FLYOVER,      // sobrevoo inicial da câmera
    STATE_AIMING,       // jogador mirando
    STATE_BALL_MOVING,  // bola em movimento
    STATE_HOLE_DONE     // bola no buraco
};

#endif
