# Planejamento – Golf Game 3D

Projeto final de Introdução à Computação Gráfica (OpenGL 2.1 + GLUT, C++).
Integrantes: **Beatriz** e **Luiz**.

> **Prazo:** apresentação em **07/12** ou **09/12** (15 min + 5 min de perguntas, todos falam, nota individual).

---

## 1. O jogo

Minigolfe 3D de **um buraco** (par 3) num campo retangular cercado por muretas.

- **Mira:** setas ←/→ giram a direção; ↑/↓ mudam a elevação (0° = putt rasteiro, até ~45° = bola voa).
- **Força:** ESPAÇO inicia uma barra que oscila; ESPAÇO de novo dá a tacada.
- **Prévia:** durante a mira aparece o arco previsto do voo (curva de Bézier).
- **Bola:** voa com gravidade, quica, rola com atrito, sobe/desce o morro e rebate nas muretas. Cai no buraco se passar perto dele devagar.
- **Morro:** no meio do campo, feito com superfície de Bézier. A física usa a mesma superfície.
- **HUD:** tacadas, par, barra de força e mensagem final ("Hole in one!", "Birdie", "Par"...).
- **Abertura:** câmera sobrevoa o campo seguindo uma spline.

Tudo com primitivas GLUT/GLU. Não usamos modelos 3D externos.

```
  z = -20  +-----------+
           |     O     |  buraco (green plano)
           |  ~morro~  |  superfície de Bézier
           |     T     |  tee
  z =   4  +-----------+
        x = -6       x = 6
```

---

## 2. Como compilar e rodar

```bash
sudo apt install g++ freeglut3-dev libglu1-mesa-dev
make run        # sempre rodar da raiz do projeto
```

Já compila e roda: aparecem o campo plano, as muretas, o buraco e a bola, e as setas ←/→ giram a câmera.

---

## 3. Divisão de tarefas

Cada arquivo tem **um único dono**. Só edite os seus arquivos.

### Beatriz – mundo, câmera e luz

| Arquivo | O que faz |
|---|---|
| `main.cpp` | janela, callbacks GLUT, laço do jogo, ordem de desenho |
| `camera.*` | câmera atrás da bola, vista de cima (`glOrtho`), sobrevoo em spline |
| `lighting.*` | sol (direcional), holofote no buraco (spotlight + atenuação), modo noite, flat/smooth |
| `course.*` | chão, muretas, morro de Bézier, buraco, bandeira, árvores, `course_heightAt()` |

Técnicas: **Aula 02** (câmera e projeções, wireframe), **Aula 03** (Z-buffer, z-fighting), **Aula 04** (iluminação), **Aula 06** (superfície de Bézier, deformação, câmera em spline).

### Luiz – bola, tacada e jogo

| Arquivo | O que faz |
|---|---|
| `texture.*` | criação das texturas, mipmaps, filtros, `GL_REPEAT`/`GL_CLAMP`, modo de ambiente |
| `ball.*` | física da bola, colisão com muretas, buraco, esfera com textura |
| `shot.*` | mira, elevação, barra de força, tacada, prévia da trajetória (`glMap1f`) |
| `club.*` | taco articulado (empunhadura → haste → cabeça) e swing |
| `game.*` | estados da partida, contagem de tacadas, resultado |
| `hud.*` | texto e barra de força em 2D (`glOrtho` + `glutBitmapCharacter`) |

Técnicas: **Aula 02** (modelagem hierárquica do taco, `glOrtho` no HUD), **Aula 03** (acoplar/desacoplar o taco), **Aula 05** (texturas), **Aula 06** (curva de Bézier com `glMap1f`).

> Os arquivos do Luiz já existem como **esboços** (funções vazias marcadas com `TODO(Luiz)`). É só preencher; não precisa mexer no `main.cpp`.

### Arquivos compartilhados (combinar antes de mudar)

- `common.h`: `Vec3`, constantes, `GameState`, lista de teclas
- `course_layout.h`: posições do tee e do buraco, limites do campo, área do morro
- `Makefile`

---

## 4. Interfaces entre os módulos

### O que o Luiz usa da Beatriz

```cpp
float course_heightAt(float x, float z);   // altura do chão (por enquanto retorna 0)
// + constantes de course_layout.h: TEE_POS, HOLE_POS, HOLE_RADIUS, BALL_RADIUS,
//   COURSE_MIN_X/MAX_X/MIN_Z/MAX_Z
```

Enquanto o morro não estiver pronto, `course_heightAt` retorna 0 (chão plano). Quando ficar pronto, a bola passa a rolar no morro **sem mudar nada no código do Luiz**.

### O que a Beatriz usa do Luiz

```cpp
GLuint textures_get(TexId id);   // TEX_GRASS, TEX_FLAG, TEX_BALL. Retornar 0 = sem textura
Vec3   ball_getPos();            // a câmera segue a bola
float  shot_getAimYaw();         // a câmera fica atrás da mira
GameState game_getState();       // ex.: câmera em modo sobrevoo
void   game_setState(GameState); // a câmera avisa quando o sobrevoo acabou
```

### Funções chamadas pelo `main.cpp` (já estão ligadas)

- **A cada frame, nesta ordem:** `camera_setup` → `lighting_setPositions` → `course_draw` → `ball_draw` → `club_draw` → `shot_drawPreview` (só na mira) → `hud_draw` (sempre por último)
- **A cada ~16 ms:** `shot_update` → `ball_update` → `club_update` → `game_update` (com `DT = 1/60 s`)
- **Teclado:** o `main.cpp` repassa a tecla para todos os `*_keyboard`; cada módulo ignora as que não são dele.

---

## 5. Convenções

- **Unidades e eixos:** 1 unidade = 1 metro, Y para cima, tacada em direção a **-Z**.
- **Ângulos:** em graus; converter com `DEG2RAD` antes de `sin`/`cos`.
- **Estado do OpenGL:** toda função `*_draw()` devolve o estado como encontrou: `glPushMatrix`/`glPopMatrix`, desliga `GL_TEXTURE_2D` se ligou, volta `glColor3f(1,1,1)`. **Essa é a causa nº 1 de bugs na integração.**
- **HUD:** desliga `GL_DEPTH_TEST` e `GL_LIGHTING` enquanto desenha e religa no final.
- **Callbacks:** só o `main.cpp` registra callbacks GLUT. Ninguém mais chama `glutKeyboardFunc`, `glutTimerFunc` etc.
- **Teclas reservadas:**

| Beatriz | Luiz |
|---|---|
| C câmera · V sobrevoo · 1/2 luzes · N noite · G flat/smooth · Z depth test · O polygon offset · X wireframe · E edição do morro · ESC sair | setas mira/elevação · ESPAÇO tacada · R reiniciar · T filtro · M modo de textura · `[` `]` densidade da prévia |

---

## 6. Técnicas por aula e demonstração

| Aula | Técnica | Onde aparece no jogo | Quem | Como demonstrar |
|---|---|---|---|---|
| 02 | `gluLookAt` + `gluPerspective` | câmera atrás da bola | Beatriz | girar a mira |
| 02 | `glOrtho` | vista de cima do campo; HUD | Beatriz / Luiz | tecla **C** |
| 02 | Modelagem hierárquica | taco articulado, bandeira | Luiz / Beatriz | swing do taco |
| 02 | Sólido × wireframe | morro | Beatriz | tecla **X** |
| 03 | Z-buffer | morro esconde a bandeira, árvores escondem a bola | Beatriz | tecla **Z** desliga o depth test |
| 03 | Z-fighting | disco do buraco sobre o chão, corrigido com `glPolygonOffset` | Beatriz | tecla **O** |
| 03 | Acoplar/desacoplar | taco preso à bola na mira e solto na tacada | Luiz | dar uma tacada |
| 04 | Luz direcional + ambiente/difusa/especular | sol; brilho especular da bola | Beatriz | reflexo na bola |
| 04 | Spotlight + atenuação | holofote sobre o buraco no modo noite | Beatriz | tecla **N** |
| 04 | Ligar/desligar luzes; `GL_FLAT` × `GL_SMOOTH` | sol e holofote; morro | Beatriz | teclas **1**, **2**, **G** |
| 05 | Texturas + mipmaps + filtros | grama repetida no chão (`GL_REPEAT`) | Luiz | tecla **T** (`GL_NEAREST` × mipmap) |
| 05 | `GL_CLAMP`, modo de ambiente | bandeira; `GL_MODULATE` × `GL_REPLACE` | Luiz | tecla **M** |
| 05 | `gluQuadricTexture` + `gluSphere` | bola texturizada | Luiz | aproximar a câmera |
| 06 | Superfície de Bézier 4×4 (`glMap2f`, `glEvalMesh2`) | morro (a física usa a mesma superfície) | Beatriz | wireframe + pontos de controle |
| 06 | Deformação interativa | editar a altura do morro | Beatriz | tecla **E**, depois uma tacada |
| 06 | Curva de Bézier (`glMap1f`) + densidade | prévia do arco de voo | Luiz | teclas **[** e **]** |
| 06 | Câmera em spline | sobrevoo inicial | Beatriz | tecla **V** |

---

## 7. Dicas técnicas para o Luiz

- **Textura procedural ou stb_image:** a escolha é sua; os dois atendem à Aula 05.
  - *Procedural:* o código preenche um vetor de pixels (ex.: faixas de verde + ruído) e envia com `gluBuild2DMipmaps`. Não precisa de arquivos.
  - *stb_image:* coloque `stb_image.h` em `third_party/` e as imagens em `assets/textures/`, adicione `-Ithird_party` ao `CXXFLAGS` do Makefile (avise a Beatriz) e coloque `#define STB_IMAGE_IMPLEMENTATION` só no `texture.cpp`. Use `stbi_set_flip_vertically_on_load(1)` e imagens quadradas (256×256 ou 512×512).
  - Nos dois casos, a interface `textures_get(id)` não muda.
- **Prévia da trajetória:** a parábola do voo é exatamente uma **Bézier quadrática**:
  - `P0` = posição da bola;
  - `P2` = ponto de pouso (calculado supondo chão plano);
  - `P1 = P0 + v0 · T/2`, onde `T` é o tempo de voo.

  Desenhe com `glMap1f(GL_MAP1_VERTEX_3, ...)`, `glMapGrid1f(n, 0, 1)` e `glEvalMesh1(GL_LINE, 0, n)`. As teclas `[` e `]` mudam o `n`.
- **Inclinação do terreno:** use diferença finita:
  - `dh/dx ≈ (h(x+e, z) - h(x-e, z)) / (2e)`, com `e ≈ 0.05`;
  - o mesmo para `z`;
  - a aceleração na rolagem é `-GRAVITY * (dh/dx, dh/dz)`.
- **Muretas:** se a bola passar de `COURSE_MIN_X + BALL_RADIUS`, inverta `vel.x` (multiplique por ~ -0.7). Faça o mesmo para as outras bordas.
- **Buraco:** se a distância até `HOLE_POS` for menor que `HOLE_RADIUS` e a velocidade for baixa, a bola caiu.
- **Velocidade alta:** se a bola atravessar a mureta, limite a velocidade máxima ou divida o `ball_update` em 2–4 subpassos.

---

## 8. Cronograma

| Quando | Beatriz | Luiz |
|---|---|---|
| **Sáb 05/12** | ✅ esqueleto + esboços · campo, câmera, Z-buffer · iluminação · morro de Bézier + `heightAt` · vista de cima, z-fighting · sobrevoo, edição do morro | – |
| **Dom 06/12** | ajuda na integração, árvores, esqueleto do README, prints em `docs/screenshots/` | 1. texturas → 2. física no plano → 3. mira/força/tacada → 4. estados + HUD → 5. taco → 6. prévia |
| **Noite 06/12** | integração e **congelamento do código** | integração e **congelamento do código** |
| **07/12** | README final + ensaio | README final + ensaio |

**Prioridade:** primeiro o jogo funcionar (itens essenciais), depois as técnicas de cada aula, por último os extras.

**Extras, só se sobrar tempo:** mais buracos, areia/água, vento, bandeira ondulando, skybox, animação da bola caindo no buraco.

---

## 9. Git

- Cada um trabalha na sua branch (`beatriz/...`, `luiz/...`) e faz merge na `main` sempre que algo **compila e funciona**, não só no fim.
- Antes de começar o dia: `git pull origin main`.
- Mudanças em `common.h`, `course_layout.h`, `main.cpp` ou `Makefile`: **avisar no chat antes**.
- Nunca commitar o executável `golf` (já está no `.gitignore`).

---

## 10. README final (exigido pelo professor)

O README precisa ter:
- o que o código faz;
- imagem do programa;
- como compilar e executar;
- principais problemas encontrados;
- o que pode ser melhorado;
- os elementos de cada aula prática (dá para reaproveitar a tabela da seção 6);
- o que cada integrante fez.
