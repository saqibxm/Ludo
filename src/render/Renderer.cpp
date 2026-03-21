#include "Renderer.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <iostream>
#include <cmath>

namespace Ludo {

// ── Embedded GLSL shaders (fallback) ─────────────────────────────────────

static const char* PIECE_VERT_SRC = R"GLSL(
#version 330 core
layout(location=0) in vec3 aPos;
layout(location=1) in vec3 aNorm;
layout(location=2) in vec2 aUV;
layout(location=3) in vec3 aColor;
uniform mat4 uModel; uniform mat4 uView; uniform mat4 uProjection; uniform mat3 uNormalMat;
out vec3 vNorm; out vec3 vFragPos; out vec2 vUV; out vec3 vVertColor;
void main(){
    vec4 wp=uModel*vec4(aPos,1.0); vFragPos=wp.xyz;
    vNorm=normalize(uNormalMat*aNorm); vUV=aUV; vVertColor=aColor;
    gl_Position=uProjection*uView*wp;}
)GLSL";

static const char* PIECE_FRAG_SRC = R"GLSL(
#version 330 core
in vec3 vNorm; in vec3 vFragPos; in vec2 vUV; in vec3 vVertColor;
uniform vec4 uBaseColor; uniform vec3 uLightPos; uniform vec3 uViewPos;
uniform float uShininess; uniform float uAmbient; uniform int uSelected; uniform float uTime;
out vec4 FragColor;
void main(){
    vec3 norm=normalize(vNorm);
    vec3 ld=normalize(uLightPos-vFragPos); vec3 vd=normalize(uViewPos-vFragPos);
    float diff=max(dot(norm,ld),0.0);
    float spec=pow(max(dot(norm,normalize(ld+vd)),0.0),uShininess);
    float rim=pow(1.0-max(dot(vd,norm),0.0),3.5);
    vec3 base=uBaseColor.rgb*vVertColor;
    vec3 col=uAmbient*base+diff*base+spec*vec3(0.9,0.9,1.0)+rim*base*0.4;
    if(uSelected==1){float p=0.55+0.45*sin(uTime*5.0); col+=vec3(0.7,0.6,0.02)*p*0.75;}
    FragColor=vec4(col,uBaseColor.a);}
)GLSL";

static const char* BOARD_VERT_SRC = R"GLSL(
#version 330 core
layout(location=0) in vec3 aPos; layout(location=1) in vec3 aNorm;
layout(location=2) in vec2 aUV;  layout(location=3) in vec3 aColor;
uniform mat4 uModel; uniform mat4 uView; uniform mat4 uProjection; uniform mat3 uNormalMat;
out vec2 vUV; out vec3 vFragPos; out vec3 vNorm;
void main(){
    vec4 wp=uModel*vec4(aPos,1.0); vFragPos=wp.xyz;
    vUV=aUV; vNorm=normalize(uNormalMat*aNorm);
    gl_Position=uProjection*uView*wp;}
)GLSL";

static const char* BOARD_FRAG_SRC = R"GLSL(
#version 330 core
in vec2 vUV; in vec3 vFragPos; in vec3 vNorm;
uniform sampler2D uTexture; uniform vec3 uLightPos; uniform vec3 uViewPos;
uniform float uAmbient; uniform float uShininess;
out vec4 FragColor;
void main(){
    vec4 tc=texture(uTexture,vUV);
    vec3 n=normalize(vNorm); vec3 ld=normalize(uLightPos-vFragPos);
    vec3 vd=normalize(uViewPos-vFragPos);
    float diff=max(dot(n,ld),0.0);
    float spec=pow(max(dot(n,normalize(ld+vd)),0.0),uShininess)*0.35;
    vec3 lit=tc.rgb*(uAmbient+diff*(1.0-uAmbient))+vec3(spec);
    FragColor=vec4(lit,tc.a);}
)GLSL";

static const char* FLAT_VERT_SRC = R"GLSL(
#version 330 core
layout(location=0) in vec3 aPos; layout(location=1) in vec3 aNorm;
layout(location=2) in vec2 aUV;  layout(location=3) in vec3 aColor;
uniform mat4 uModel; uniform mat4 uView; uniform mat4 uProjection;
out vec2 vUV;
void main(){gl_Position=uProjection*uView*uModel*vec4(aPos,1.0); vUV=aUV;}
)GLSL";

static const char* FLAT_FRAG_SRC = R"GLSL(
#version 330 core
in vec2 vUV;
uniform vec4 uColor; uniform float uTime; uniform int uPulse;
out vec4 FragColor;
void main(){
    vec4 c=uColor;
    if(uPulse==1){float a=0.45+0.40*sin(uTime*5.5); c.a*=a;}
    FragColor=c;}
)GLSL";

// ── Coordinate conversion ─────────────────────────────────────────────────

glm::vec3 Renderer::gridToWorld(glm::ivec2 gp) {
    float cx = (gp.y - 7) * CELL_SIZE;
    float cz = (gp.x - 7) * CELL_SIZE;
    return {cx, 0.f, cz};
}

// ── Camera position helper ────────────────────────────────────────────────

static glm::vec3 camWorldPos(const Camera& cam) {
    float yR = glm::radians(cam.yaw());
    float pR = glm::radians(cam.pitch());
    return cam.target() + glm::vec3(
        cam.distance() * std::cos(pR) * std::sin(yR),
        cam.distance() * std::sin(pR),
        cam.distance() * std::cos(pR) * std::cos(yR));
}

// ── Init ──────────────────────────────────────────────────────────────────

bool Renderer::init(int w, int h, const std::string& shaderDir) {
    m_width  = w;
    m_height = h;

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glEnable(GL_MULTISAMPLE);

    if (!loadShaders(shaderDir)) {
        if (!buildFallbackShaders()) {
            std::cerr << "[Renderer] Failed to build shaders\n";
            return false;
        }
    }

    float boardW = static_cast<float>(BOARD_SIZE) * CELL_SIZE;

    // Board top surface (textured quad)
    m_boardMesh = Mesh::makeQuad(boardW);

    // Board body (thick slab sides + bottom, wood colour)
    m_boardBodyMesh = Mesh::makeBoardBody(boardW + 0.4f, 0.55f,
                                          {0.36f, 0.20f, 0.07f});

    // Piece token
    m_pieceMesh = Mesh::makePieceToken(0.35f, 0.55f);

    // Dice
    m_diceMesh = Mesh::makeDiceTextured(0.40f);

    // Highlight quad
    m_quadMesh = Mesh::makeQuad(CELL_SIZE * 0.92f);

    // Procedural textures
    m_boardTex = Texture::makeBoardTexture(512);
    m_diceTex  = Texture::makeDiceFaceTexture(128);

    m_camera.setAspect(static_cast<float>(w) / static_cast<float>(h));
    m_camera.resetView();

    return true;
}

void Renderer::resize(int w, int h) {
    m_width  = w;
    m_height = h;
    glViewport(0, 0, w, h);
    m_camera.setAspect(static_cast<float>(w) / static_cast<float>(h));
}

bool Renderer::loadShaders(const std::string& dir) {
    bool ok = true;
    ok &= m_pieceShader.compileFromFiles(dir + "/piece.vert", dir + "/piece.frag");
    ok &= m_boardShader.compileFromFiles(dir + "/board.vert", dir + "/board.frag");
    ok &= m_flatShader.compileFromFiles (dir + "/flat.vert",  dir + "/flat.frag");
    return ok;
}

bool Renderer::buildFallbackShaders() {
    bool ok = true;
    ok &= m_pieceShader.compileFromSource(PIECE_VERT_SRC, PIECE_FRAG_SRC);
    ok &= m_boardShader.compileFromSource(BOARD_VERT_SRC, BOARD_FRAG_SRC);
    ok &= m_flatShader.compileFromSource (FLAT_VERT_SRC,  FLAT_FRAG_SRC);
    return ok;
}

// ── Selection ─────────────────────────────────────────────────────────────

void Renderer::setSelectedPiece(int pi, int pc) { m_selectedPlayer = pi; m_selectedPiece = pc; }
void Renderer::clearSelection()                  { m_selectedPlayer = -1; m_selectedPiece = -1; }

// ── Main render ───────────────────────────────────────────────────────────

void Renderer::render(const Game& game, const Camera& camera,
                      const std::vector<HighlightCell>& highlights,
                      float elapsedTime,
                      const PieceMoveAnim& pieceAnim)
{
    glViewport(0, 0, m_width, m_height);
    // Deep blue-grey background (like a table surface)
    glClearColor(0.10f, 0.12f, 0.18f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glm::vec3 camPos = camWorldPos(camera);
    static const glm::vec3 LIGHT_POS{12.f, 28.f, 14.f};

    renderBoard(camera, camPos);
    renderHighlights(highlights, camera, elapsedTime);
    renderPieces(game, camera, camPos, elapsedTime, pieceAnim);
    renderDice(game, camera, camPos);
}

// ── Board ─────────────────────────────────────────────────────────────────

void Renderer::renderBoard(const Camera& cam, const glm::vec3& camPos) {
    static const glm::vec3 LIGHT_POS{12.f, 28.f, 14.f};
    glm::mat4 model     = glm::mat4(1.f);
    glm::mat3 normalMat = glm::mat3(glm::transpose(glm::inverse(model)));

    // Draw thick board body (wood sides) with piece shader (lit, no texture)
    m_pieceShader.use();
    m_pieceShader.setMat4("uView",       cam.viewMatrix());
    m_pieceShader.setMat4("uProjection", cam.projectionMatrix());
    m_pieceShader.setVec3("uLightPos",   LIGHT_POS);
    m_pieceShader.setVec3("uViewPos",    camPos);
    m_pieceShader.setFloat("uAmbient",   0.40f);
    m_pieceShader.setFloat("uShininess", 16.f);
    m_pieceShader.setVec4("uBaseColor",  {1.f, 1.f, 1.f, 1.f});
    m_pieceShader.setInt("uSelected",    0);
    m_pieceShader.setFloat("uTime",      0.f);
    m_pieceShader.setMat4("uModel",      model);
    m_pieceShader.setMat3("uNormalMat",  normalMat);
    m_boardBodyMesh.draw();

    // Draw board top surface with board texture shader
    m_boardShader.use();
    m_boardShader.setMat4("uView",       cam.viewMatrix());
    m_boardShader.setMat4("uProjection", cam.projectionMatrix());
    m_boardShader.setVec3("uLightPos",   LIGHT_POS);
    m_boardShader.setVec3("uViewPos",    camPos);
    m_boardShader.setFloat("uAmbient",   0.50f);
    m_boardShader.setFloat("uShininess", 48.f);
    m_boardShader.setInt("uTexture",     0);
    m_boardShader.setMat4("uModel",      model);
    m_boardShader.setMat3("uNormalMat",  normalMat);

    m_boardTex.bind(0);
    m_boardMesh.draw();
}

// ── Highlights ────────────────────────────────────────────────────────────

void Renderer::renderHighlights(const std::vector<HighlightCell>& hl,
                                 const Camera& cam, float elapsed)
{
    if (hl.empty()) return;
    glDisable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    m_flatShader.use();
    m_flatShader.setMat4("uView",       cam.viewMatrix());
    m_flatShader.setMat4("uProjection", cam.projectionMatrix());
    m_flatShader.setFloat("uTime",      elapsed);

    for (const auto& h : hl) {
        glm::vec3 wp = gridToWorld(h.gridPos);
        wp.y += 0.03f;
        glm::mat4 m = glm::translate(glm::mat4(1.f), wp);
        m_flatShader.setMat4("uModel",  m);
        m_flatShader.setVec4("uColor",  h.color);
        m_flatShader.setInt("uPulse",   1);  // animated
        m_quadMesh.draw();
    }
    glEnable(GL_DEPTH_TEST);
}

// ── Pieces ────────────────────────────────────────────────────────────────

void Renderer::renderPieces(const Game& game, const Camera& cam,
                             const glm::vec3& camPos, float elapsed,
                             const PieceMoveAnim& anim)
{
    static const glm::vec3 LIGHT_POS{12.f, 28.f, 14.f};
    m_pieceShader.use();
    m_pieceShader.setMat4("uView",       cam.viewMatrix());
    m_pieceShader.setMat4("uProjection", cam.projectionMatrix());
    m_pieceShader.setVec3("uLightPos",   LIGHT_POS);
    m_pieceShader.setVec3("uViewPos",    camPos);
    m_pieceShader.setFloat("uAmbient",   0.30f);
    m_pieceShader.setFloat("uShininess", 72.f);
    m_pieceShader.setFloat("uTime",      elapsed);

    for (int pi = 0; pi < game.playerCount(); ++pi) {
        const Player& player = game.players()[static_cast<size_t>(pi)];
        glm::vec4 col = playerColor(player.color());

        for (int k = 0; k < PIECES_PER_PLAYER; ++k) {
            const Piece& piece = player.piece(k);
            if (piece.isFinished()) continue;

            // Determine world position (animated or static)
            glm::vec3 wp;
            if (anim.active && anim.playerIdx == pi && anim.pieceIdx == k) {
                float t = anim.progress;
                // Smooth ease-in-out
                float te = t < 0.5f ? 2.f*t*t : 1.f - 2.f*(1.f-t)*(1.f-t);
                wp = glm::mix(anim.fromWorld, anim.toWorld, te);
                // Arc height (parabolic hop)
                float arcH = 0.75f * std::sin(t * glm::pi<float>());
                wp.y = PIECE_Y + piece.stackOffset() + arcH;
            } else {
                wp = gridToWorld(piece.gridPos());
                wp.y = PIECE_Y + piece.stackOffset();
            }

            glm::mat4 model = glm::translate(glm::mat4(1.f), wp);
            if (piece.isAtHome())
                model = glm::scale(model, glm::vec3(0.82f));

            glm::mat3 normalMat = glm::mat3(glm::transpose(glm::inverse(model)));
            m_pieceShader.setMat4("uModel",     model);
            m_pieceShader.setMat3("uNormalMat", normalMat);
            m_pieceShader.setVec4("uBaseColor", col);

            bool selected = (pi == m_selectedPlayer && k == m_selectedPiece);
            m_pieceShader.setInt("uSelected",   selected ? 1 : 0);

            m_pieceMesh.draw();
        }
    }
}

// ── Dice ──────────────────────────────────────────────────────────────────

void Renderer::renderDice(const Game& game, const Camera& cam, const glm::vec3& camPos) {
    static const glm::vec3 LIGHT_POS{12.f, 28.f, 14.f};
    const DiceAnimState& anim = game.dice().animState();

    // Rest position: near the right edge of the board, roughly centred vertically
    const float halfB   = 0.5f * BOARD_SIZE * CELL_SIZE;
    const glm::vec3 REST_POS { halfB + 1.5f, 0.25f,  0.0f };
    const glm::vec3 REST_POS2 = REST_POS + glm::vec3(1.1f, 0.f, 0.f);

    // Use board shader so the dice texture is sampled
    m_boardShader.use();
    m_boardShader.setMat4("uView",       cam.viewMatrix());
    m_boardShader.setMat4("uProjection", cam.projectionMatrix());
    m_boardShader.setVec3("uLightPos",   LIGHT_POS);
    m_boardShader.setVec3("uViewPos",    camPos);
    m_boardShader.setFloat("uAmbient",   0.45f);
    m_boardShader.setFloat("uShininess", 80.f);
    m_boardShader.setInt("uTexture",     0);
    m_diceTex.bind(0);

    // Die 1
    {
        glm::mat4 model = glm::translate(glm::mat4(1.f),
                          REST_POS + glm::vec3(0.f, anim.bounceY, 0.f));
        model = model * glm::mat4_cast(anim.currentRot);
        glm::mat3 nm = glm::mat3(glm::transpose(glm::inverse(model)));
        m_boardShader.setMat4("uModel", model);
        m_boardShader.setMat3("uNormalMat", nm);
        m_diceMesh.draw();
    }

    // Die 2 (pair mode)
    if (game.dice().mode() == DiceMode::PairOfDice) {
        glm::mat4 model = glm::translate(glm::mat4(1.f),
                          REST_POS2 + glm::vec3(0.f, anim.bounceY * 0.85f, 0.f));
        // Second die uses same roll but slightly phase-shifted rotation
        glm::quat rot2 = glm::angleAxis(glm::radians(45.f), glm::vec3(0,1,0)) * anim.currentRot;
        model = model * glm::mat4_cast(rot2);
        glm::mat3 nm = glm::mat3(glm::transpose(glm::inverse(model)));
        m_boardShader.setMat4("uModel", model);
        m_boardShader.setMat3("uNormalMat", nm);
        m_diceMesh.draw();
    }
}

} // namespace Ludo
