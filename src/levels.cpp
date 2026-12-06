// levels.cpp - Tabela dos níveis. Responsável: Beatriz

#include "levels.h"

// Tamanho de um vetor estático
#define COUNT(v) (int)(sizeof(v) / sizeof(v[0]))

// Nível 1: campo livre e sem obstaculos, apenas possui um morro

// Nível 2: bloco + barreira com túnel antes do buraco

static const Obstacle L2_OBSTACLES[] = {
    { -1.2f,  -1.6f,  1.2f,  -1.0f, 0.4f },   // bloco 
    { -6.0f, -13.1f, -0.8f, -12.9f, 0.3f },   // barreira esquerda
    {  0.8f, -13.1f,  6.0f, -12.9f, 0.3f },   // barreira direita
};
static const Tunnel L2_TUNNELS[] = {
    { 0.0f, -12.2f, -13.8f, 0.75f }, // única passagem pela barreira
};

// Niveis (obstaculos, tuneis, morro)
static const Level LEVELS[] = {
    { nullptr, 0, nullptr, 0, 1.0f },   // nível 1
    { L2_OBSTACLES, COUNT(L2_OBSTACLES), L2_TUNNELS, COUNT(L2_TUNNELS), 1.0f },  // nível 2
};

int levels_count() {
    return COUNT(LEVELS);
}

const Level& levels_get(int i) {
    return LEVELS[i];
}
