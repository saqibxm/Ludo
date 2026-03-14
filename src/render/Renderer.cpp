#include "Renderer.hpp"
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <cmath>

namespace Ludo {

// ── Embedded GLSL shaders (fallback when files cannot be found) ───────────

static const char* PIECE_VERT_SRC = R"GLSL(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNorm;
layout(location = 2) in vec2 aUV;
layout(location = 3) in vec3 aColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMat;

out vec3 vNorm;
out vec3 vFragPos;
out vec2 vUV;
out vec3 vVertColor;

void main() {
    vec4 worldPos = uModel * vec4(aPos, 1.0);
    vFragPos   = worldPos.xyz;
    vNorm      = normalize(uNormalMat * aNorm);
    vUV        = aUV;
    vVertColor = aColor;
    gl_Position = uProjection * uView * worldPos;
}
)GLSL";

static const char* PIECE_FRAG_SRC = R"GLSL(
#version 330 core

in vec3 vNorm;
in vec3 vFragPos;
in vec2 vUV;
in vec3 vVertColor;

uniform vec4  uBaseColor;
uniform vec3  uLightPos;
uniform vec3  uViewPos;
uniform float uShininess;
uniform float uAmbient;
uniform int   uSelected;    // 1 = glow highlight

out vec4 FragColor;

void main() {
    vec3 norm     = normalize(vNorm);
    vec3 lightDir = normalize(uLightPos - vFragPos);
    vec3 viewDir  = normalize(uViewPos  - vFragPos);
    vec3 halfDir  = normalize(lightDir + viewDir);

    float diff = max(dot(norm, lightDir), 0.0);
    float spec = pow(max(dot(norm, halfDir), 0.0), uShininess);

    vec3 base = uBaseColor.rgb * vVertColor;
    vec3 ambient   = uAmbient * base;
    vec3 diffuse   = diff * base;
    vec3 specular  = spec * vec3(1.0);

    vec3 color = ambient + diffuse + specular;

    if (uSelected == 1) {
        color += vec3(0.4, 0.4, 0.05) * (0.5 + 0.5 * sin(gl_FragCoord.x * 0.5));
    }

    FragColor = vec4(color, uBaseColor.a);
}
)GLSL";

static const char* BOARD_VERT_SRC = R"GLSL(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNorm;
layout(location = 2) in vec2 aUV;
layout(location = 3) in vec3 aColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec2 vUV;
out vec3 vFragPos;
out vec3 vNorm;

void main() {
    vec4 wp = uModel * vec4(aPos, 1.0);
    vFragPos = wp.xyz;
    vUV      = aUV;
    vNorm    = aNorm;
    gl_Position = uProjection * uView * wp;
}
)GLSL";

static const char* BOARD_FRAG_SRC = R"GLSL(
#version 330 core
in vec2 vUV;
in vec3 vFragPos;
in vec3 vNorm;

uniform sampler2D uTexture;
uniform vec3  uLightPos;
uniform float uAmbient;

out vec4 FragColor;

void main() {
    vec4 texColor = texture(uTexture, vUV);
    vec3 lightDir = normalize(uLightPos - vFragPos);
    float diff    = max(dot(normalize(vNorm), lightDir), 0.0);
    vec3 lit = texColor.rgb * (uAmbient + diff * (1.0 - uAmbient));
    FragColor = vec4(lit, texColor.a);
}
)GLSL";

static const char* FLAT_VERT_SRC = R"GLSL(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNorm;
layout(location = 2) in vec2 aUV;
layout(location = 3) in vec3 aColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec2 vUV;

void main() {
    gl_Position = uProjection * uView * uModel * vec4(aPos, 1.0);
    vUV = aUV;
}
)GLSL";

static const char* FLAT_FRAG_SRC = R"GLSL(
#version 330 core
in vec2 vUV;
uniform vec4 uColor;
out vec4 FragColor;
void main() {
    FragColor = uColor;
}
)GLSL";

// ── Coordinate conversion ─────────────────────────────────────────────────

glm::vec3 Renderer::gridToWorld(glm::ivec2 gp) {
    // gp.x = row (increases downward → negative Z)
    // gp.y = col (increases rightward → positive X)
    // Centre of the 15×15 grid at world origin
    float cx = (gp.y - 7) * CELL_SIZE;
    float cz = (gp.x - 7) * CELL_SIZE;
    return {cx, 0.f, cz};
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

    // Try loading shader files, fall back to embedded
    if (!loadShaders(shaderDir)) {
        if (!buildFallbackShaders()) {
            std::cerr << "[Renderer] Failed to build shaders\n";
            return false;
        }
    }

    // Build meshes
    m_boardMesh = Mesh::makeQuad(static_cast<float>(BOARD_SIZE) * CELL_SIZE);
    m_pieceMesh = Mesh::makePieceToken(0.35f, 0.55f);
    m_diceMesh  = Mesh::makeDice();
    m_quadMesh  = Mesh::makeQuad(CELL_SIZE * 0.95f);

    // Build procedural textures
    m_boardTex = Texture::makeBoardTexture(512);
    m_diceTex  = Texture::makeDiceFaceTexture(64);

    // Camera setup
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

// ── Render ────────────────────────────────────────────────────────────────

void Renderer::render(const Game& game, const Camera& camera,
                      const std::vector<HighlightCell>& highlights,
                      float animT)
{
    glViewport(0, 0, m_width, m_height);
    glClearColor(0.13f, 0.14f, 0.17f, 1.f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    renderBoard(camera);
    renderHighlights(highlights, camera);
    renderPieces(game, camera, animT);
    renderDice(game, camera);
}

// ── Board ─────────────────────────────────────────────────────────────────

void Renderer::renderBoard(const Camera& cam) {
    m_boardShader.use();
    m_boardShader.setMat4("uView",       cam.viewMatrix());
    m_boardShader.setMat4("uProjection", cam.projectionMatrix());
    m_boardShader.setVec3("uLightPos",   {10.f, 20.f, 10.f});
    m_boardShader.setFloat("uAmbient",   0.4f);
    m_boardShader.setInt("uTexture",     0);

    glm::mat4 model = glm::mat4(1.f);
    m_boardShader.setMat4("uModel", model);

    m_boardTex.bind(0);
    m_boardMesh.draw();
}

// ── Highlights ────────────────────────────────────────────────────────────

void Renderer::renderHighlights(const std::vector<HighlightCell>& hl, const Camera& cam) {
    if (hl.empty()) return;
    glDisable(GL_DEPTH_TEST);
    m_flatShader.use();
    m_flatShader.setMat4("uView",       cam.viewMatrix());
    m_flatShader.setMat4("uProjection", cam.projectionMatrix());
    for (const auto& h : hl) {
        glm::vec3 wp = gridToWorld(h.gridPos);
        wp.y += 0.02f;
        glm::mat4 m = glm::translate(glm::mat4(1.f), wp);
        m_flatShader.setMat4("uModel", m);
        m_flatShader.setVec4("uColor", h.color);
        m_quadMesh.draw();
    }
    glEnable(GL_DEPTH_TEST);
}

// ── Pieces ────────────────────────────────────────────────────────────────

void Renderer::renderPieces(const Game& game, const Camera& cam, float /*animT*/) {
    m_pieceShader.use();
    m_pieceShader.setMat4("uView",       cam.viewMatrix());
    m_pieceShader.setMat4("uProjection", cam.projectionMatrix());
    m_pieceShader.setVec3("uLightPos",   {10.f, 20.f, 10.f});

    float yawR   = glm::radians(cam.yaw());
    float pitchR = glm::radians(cam.pitch());
    glm::vec3 camPos {
        cam.distance() * std::cos(pitchR) * std::sin(yawR),
        cam.distance() * std::sin(pitchR),
        cam.distance() * std::cos(pitchR) * std::cos(yawR)
    };
    m_pieceShader.setVec3("uViewPos",    camPos);
    m_pieceShader.setFloat("uAmbient",   0.35f);
    m_pieceShader.setFloat("uShininess", 48.f);

    for (int pi = 0; pi < game.playerCount(); ++pi) {
        const Player& player = game.players()[static_cast<size_t>(pi)];
        glm::vec4 col = playerColor(player.color());

        for (int k = 0; k < PIECES_PER_PLAYER; ++k) {
            const Piece& piece = player.piece(k);
            if (piece.isFinished()) continue;

            glm::vec3 wp = gridToWorld(piece.gridPos());
            wp.y = PIECE_Y + piece.stackOffset();

            glm::mat4 model = glm::translate(glm::mat4(1.f), wp);
            // Scale up home-base pieces slightly so they're more visible
            if (piece.isAtHome()) model = glm::scale(model, glm::vec3(0.85f));

            glm::mat3 normalMat = glm::mat3(glm::transpose(glm::inverse(model)));
            m_pieceShader.setMat4("uModel",      model);
            m_pieceShader.setMat3("uNormalMat",  normalMat);
            m_pieceShader.setVec4("uBaseColor",  col);

            bool selected = (pi == m_selectedPlayer && k == m_selectedPiece);
            m_pieceShader.setInt("uSelected", selected ? 1 : 0);

            m_pieceMesh.draw();
        }
    }
}

// ── Dice ─────────────────────────────────────────────────────────────────

void Renderer::renderDice(const Game& game, const Camera& cam) {
    const DiceAnimState& anim = game.dice().animState();
    const DiceResult&    res  = game.dice().lastResult();

    // Position dice in front of the board
    glm::vec3 dicePos{8.5f * CELL_SIZE, 0.35f, 7.5f * CELL_SIZE};

    m_pieceShader.use();
    m_pieceShader.setMat4("uView",       cam.viewMatrix());
    m_pieceShader.setMat4("uProjection", cam.projectionMatrix());
    m_pieceShader.setVec3("uLightPos",   {10.f, 20.f, 10.f});
    m_pieceShader.setFloat("uAmbient",   0.4f);
    m_pieceShader.setFloat("uShininess", 64.f);
    m_pieceShader.setVec4("uBaseColor",  {1.f, 1.f, 1.f, 1.f});
    m_pieceShader.setInt("uSelected",    0);

    float spin = anim.rolling ? (anim.rollTimer * 360.f * 4.f) : 0.f;

    {
        glm::mat4 model = glm::translate(glm::mat4(1.f), dicePos);
        model = glm::rotate(model, glm::radians(spin), {1.f, 1.f, 0.f});
        glm::mat3 nm = glm::mat3(glm::transpose(glm::inverse(model)));
        m_pieceShader.setMat4("uModel",     model);
        m_pieceShader.setMat3("uNormalMat", nm);
        m_diceMesh.draw();
    }

    // Second die in pair mode
    if (game.dice().mode() == DiceMode::PairOfDice) {
        glm::vec3 d2Pos = dicePos + glm::vec3(CELL_SIZE, 0.f, 0.f);
        glm::mat4 model = glm::translate(glm::mat4(1.f), d2Pos);
        model = glm::rotate(model, glm::radians(spin * 0.8f), {0.f, 1.f, 1.f});
        glm::mat3 nm = glm::mat3(glm::transpose(glm::inverse(model)));
        m_pieceShader.setMat4("uModel",     model);
        m_pieceShader.setMat3("uNormalMat", nm);
        m_diceMesh.draw();
    }
}

} // namespace Ludo
