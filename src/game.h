// game.h - Estado da partida e contagem de tacadas. Responsável: Luiz
#ifndef GAME_H
#define GAME_H

#include "common.h"

void      game_update(float dt);   // transições de estado
GameState game_getState();
void      game_setState(GameState s);
int       game_getStrokes();
void      game_addStroke();

#endif
