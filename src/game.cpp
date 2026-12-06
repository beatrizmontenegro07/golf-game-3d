// game.cpp - Estado da partida. Responsável: Luiz
// ESBOÇO: começa direto na mira. TODO(Luiz): transições, resultado vs. par.
#include "game.h"

static GameState state = STATE_AIMING;
static int strokes = 0;

void game_update(float dt) {
    (void)dt;
    // TODO(Luiz): troca de nível quando a bola cair no buraco
}

GameState game_getState()            { return state; }
void      game_setState(GameState s) { state = s; }
int       game_getStrokes()          { return strokes; }
void      game_addStroke()           { strokes++; }
