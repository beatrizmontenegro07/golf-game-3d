// game.h - Estado da partida e contagem de tacadas. Responsável: Luiz
#ifndef GAME_H
#define GAME_H

#include "common.h"

void        game_update(float dt);   // transições de estado (chamado a cada frame)
GameState   game_getState();
void        game_setState(GameState s);
int         game_getStrokes();       // tacadas no buraco atual
void        game_addStroke();
void        game_restartHole();      // tecla R: bola no tee, contagem zerada
const char* game_getResultText();    // "Birdie!", "Par"... (sem acentos: fonte do GLUT)
const char* game_getNotice();        // aviso temporário ("" se nenhum)
bool        game_isFinished();       // último nível concluído
int         game_getTotalStrokes();  // soma dos buracos concluídos
int         game_getTotalPar();

#endif