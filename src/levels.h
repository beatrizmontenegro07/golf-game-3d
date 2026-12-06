// levels.h - Formato dos niveis. Responsável: Beatriz

#ifndef LEVELS_H
#define LEVELS_H

// Obstaculo (caixa)
struct Obstacle {
    float minX, minZ, maxX, maxZ, height;
};

// Túnel
struct Tunnel {
    float x, z1, z2, radius;
};

struct Level {
    const Obstacle* obstacles;
    int numObstacles;
    const Tunnel* tunnels;
    int numTunnels;
    float hillHeight;   // altura dos pontos de controle centrais do morro
};

int          levels_count();
const Level& levels_get(int i);

#endif
