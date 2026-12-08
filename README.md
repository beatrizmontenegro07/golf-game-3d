# Golf Game 3D

Projeto final de Introdução à Computação Gráfica (UFPB 2026.2).

## Integrantes

| Matrícula | Nome |
|---|---|
| 20230012233 | BEATRIZ MONTENEGRO MAIA CHAVES |
| 20230145650 | LUIS ALVES DE PAIVA NETO |

## O que o programa faz

É um minigolfe 3D com dois buracos (par 3 cada), jogados em sequência:

- **Buraco 1:** campo livre com um morro no meio.
- **Buraco 2:** o mesmo campo, mas com obstáculos e passagem por túnel

O objetivo é que o jogador acerte a bola no buraco com o menor número de tacadas possível.O jogador deve considerar a direção da mira, elevação, força da tacada e obstáculos existentes no campo.

## Imagens

| Buraco 1 | Buraco 2 |
|---|---|
| ![Buraco 1](docs/images/level1.png) | ![Buraco 2](docs/images/level2.png) |

![Fim de jogo](docs/images/endgame.png)

## Como compilar e executar

Dependências (Ubuntu):

```bash
sudo apt-get install freeglut3-dev
```

Na raiz do projeto:

```bash
make        # compila o executável ./golf
make run    # compila e executa
make clean  # apaga o executável
```

### Controles

| Tecla | Ação |
|---|---|
| ← → | gira a mira |
| ↑ ↓ | muda a elevação (0° = rasteira, até 45°) |
| ESPAÇO | inicia a barra de força; de novo, dá a tacada |
| R | reinicia o buraco |
| C | alterna entre a câmera atrás da bola e a vista de cima |
| V | inicia ou pula o sobrevoo |
| N | modo noite (liga o holofote sobre o buraco) |
| 1 | liga ou desliga o holofote |
| ESC | sair |

## Elementos de cada aula prática

| Aula | Técnica | Onde aparece |
|---|---|---|
| 02 | `gluLookAt` + `gluPerspective` | câmera atrás da bola, seguindo a mira |
| 02 | `glOrtho` | vista de cima do campo (tecla C) e HUD em 2D |
| 02 | Modelagem hierárquica | taco, árvores, bandeira |
| 03 | Z-buffer | árvores, morro e obstáculos escondem o que está atrás (`GLUT_DEPTH`) |
| 04 | Luz direcional com componentes ambiente, difusa e especular | sol; brilho especular na bola |
| 04 | Spotlight com atenuação | holofote sobre o buraco no modo noite (teclas N e 1) |
| 04 | `GL_FLAT` × `GL_SMOOTH` | árvores e pedras facetadas (`GL_FLAT`), resto suave |
| 05 | Texturas procedurais com mipmaps (`gluBuild2DMipmaps`) | grama, bandeira e bola |
| 05 | `GL_REPEAT` × `GL_CLAMP_TO_EDGE` | grama ladrilhada no chão; bandeira com uma cópia só |
| 05 | `gluQuadricTexture` + `gluSphere` | bola texturizada |
| 05 | `GL_MODULATE` | as texturas respondem à iluminação e ao modo noite |
| 06 | Superfície de Bézier 4×4 (`glMap2f` + `glEvalMesh2`) | morro do campo |
| 06 | Curva de Bézier | caminho da câmera no sobrevoo inicial |

## Principais problemas encontrados

- **Bola atravessando paredes em alta velocidade.** Em um só passo de física por quadro, a bola rápida pulava a mureta. Resolvemos dividindo cada quadro em 4 subpassos e limitando a velocidade máxima.
- **Física no morro.** A bola precisava rolar sobre a mesma superfície que é desenhada.
- **Buraco.** No começo, a bola rápida passava por cima do buraco como se fosse grama. Foi alterado para considerar as bordas do buraco
- **Bola deslizando sem girar.** A bola só mudava de posição. Agora ela gira em torno do eixo perpendicular ao movimento.

## O que pode ser melhorado

- Prévia da trajetória do voo durante a mira
- Mais buracos, com areia, água, rampas e outros obstáculos
- Sombras, bandeira ondulando (vento) e sons
- Adicionar mais elementos ao cenário externo

## O que cada integrante fez

**Beatriz Montenegro Maia Chaves** — mundo, câmera e luz
- Divisão em módulos e interfaces.
- Campo: chão, muretas, buraco, bandeira e morro de Bézier (`course.cpp`)
- Câmeras: atrás da bola, vista de cima e sobrevoo em curva de Bézier (`camera.cpp` e (`flyover.cpp`).).
- Iluminação: sol, holofote com atenuação, modo noite e material especular (`lighting.cpp`).
- Paisagem: árvores, pedras e gramado externo (`scenery.cpp`).
- Segundo buraco, com obstáculos e túnel (`levels.cpp`).
- Batida da bola na borda do buraco e rolamento visual da bola (`ball.cpp`).

**Luis Alves de Paiva Neto** — bola, tacada e jogo
- Texturas procedurais com mipmaps e filtros (`texture.cpp`).
- Física da bola: voo, quique, rolamento com atrito, inclinação do morro, muretas, obstáculos, fora do campo e buraco (`ball.cpp`).
- Mira, elevação, barra de força e tacada (`shot.cpp`).
- Taco articulado com swing e acoplamento à bola (`club.cpp`).
- Estados da partida, contagem de tacadas, penalidade, resultado e troca de nível (`game.cpp`).
- HUD com placar, barra de força e mensagens (`hud.cpp`).