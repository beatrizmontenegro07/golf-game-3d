// game.cpp - Estado da partida e contagem de tacadas. Responsável: Luiz
//
// Máquina de estados:
//   AIMING --(tacada, em shot.cpp)--> BALL_MOVING
//   BALL_MOVING --(bola parou)--> AIMING       (+1 tacada se saiu do campo)
//   BALL_MOVING --(bola no buraco)--> HOLE_DONE
//   HOLE_DONE --(3 s)--> próximo nível (AIMING) ou fim de jogo
//
// STATE_FLYOVER não é usado: o sobrevoo é controlado por flyover_isActive()
// (flyover.cpp, Beatriz), e o main.cpp pausa o jogo enquanto ele está ativo.
#include "game.h"
#include "ball.h"
#include "course.h"
#include "course_layout.h"
#include "flyover.h"
#include "shot.h"
#include <cstdio>

static const float DONE_DELAY   = 3.0f;   // segundos mostrando o resultado
static const float NOTICE_TIME  = 2.5f;   // segundos de um aviso na tela

static GameState   state        = STATE_AIMING;
static int         strokes      = 0;      // tacadas no buraco atual
static int         totalStrokes = 0;      // soma dos buracos concluídos
static int         totalPar     = 0;
static float       doneTimer    = 0.0f;
static bool        finished     = false;  // último nível concluído
static const char* notice       = "";     // aviso curto para o HUD
static float       noticeTimer  = 0.0f;

static void showNotice(const char* text) {
    notice      = text;
    noticeTimer = NOTICE_TIME;
}

static void finishHole() {
    state = STATE_HOLE_DONE;
    doneTimer     = 0.0f;
    totalStrokes += strokes;
    totalPar     += PAR;
    printf("Buraco %d concluido: %d tacada(s) - %s\n",
           course_getLevel() + 1, strokes, game_getResultText());
}

static void nextLevelOrFinish() {
    if (course_nextLevel()) {                 // a Beatriz carrega o próximo nível
        ball_init();
        shot_reset(); //reseta as posicoes de elevacao e mira do taco
        strokes = 0;
        state   = STATE_AIMING;
        flyover_start(ball_getPos());         // apresenta o campo novo
        printf("Nivel %d\n", course_getLevel() + 1);
    } else {
        finished = true;                      // era o último: fica na tela final
        printf("Fim de jogo: %d tacadas (par %d)\n", totalStrokes, totalPar);
    }
}

void game_update(float dt) {
    if (noticeTimer > 0) noticeTimer -= dt;

    switch (state) {
        case STATE_BALL_MOVING:
            if (ball_isInHole()) {
                finishHole();
            } else if (!ball_isMoving()) {    // parou: volta para a mira
                if (ball_wasOutOfBounds()) {  // "tacada e distância": +1
                    strokes++;
                    showNotice("Fora do campo! +1 tacada");
                }
                state = STATE_AIMING;
            }
            break;

        case STATE_HOLE_DONE:
            if (finished) break;
            doneTimer += dt;
            if (doneTimer >= DONE_DELAY)
                nextLevelOrFinish();
            break;

        default:
            break;
    }
}

void game_restartHole() {
    if (state == STATE_HOLE_DONE) {           // desfaz a soma do buraco que vai ser repetido
        totalStrokes -= strokes;
        totalPar     -= PAR;
    }
    finished    = false;
    strokes     = 0;
    noticeTimer = 0;
    ball_init();
    state = STATE_AIMING;
}

const char* game_getResultText() {
    if (strokes == 1) return "Hole in one!";
    switch (strokes - PAR) {
        case -1: return "Birdie!";
        case  0: return "Par";
        case  1: return "Bogey";
        case  2: return "Double bogey";
        default: return (strokes < PAR) ? "Eagle!" : "Triple bogey ou pior";
    }
}

const char* game_getNotice() { return noticeTimer > 0 ? notice : ""; }

GameState game_getState()            { return state; }
void      game_setState(GameState s) { state = s; }
int       game_getStrokes()          { return strokes; }
void      game_addStroke()           { strokes++; }
bool      game_isFinished()          { return finished; }
int       game_getTotalStrokes()     { return totalStrokes; }
int       game_getTotalPar()         { return totalPar; }