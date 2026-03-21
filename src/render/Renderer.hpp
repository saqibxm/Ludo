#pragma once
#include "GLIncludes.hpp"
#include "Shader.hpp"
#include "Camera.hpp"
#include "Mesh.hpp"
#include "Texture.hpp"
#include "../core/Game.hpp"
#include <glm/glm.hpp>
#include <array>
#include <vector>

namespace Ludo {

// A single highlighted cell (used for showing legal moves)
struct HighlightCell {
    glm::ivec2 gridPos;
    glm::vec4  color;
};

// Per-piece movement animation state (owned by Application, read by Renderer)
struct PieceMoveAnim {
    int        playerIdx{-1};
    int        pieceIdx{-1};
    glm::vec3  fromWorld{0.f};
    glm::vec3  toWorld{0.f};
    float      progress{1.f};   // 0 = start, 1 = finished
    bool       active{false};
};

class Renderer {
public:
    Renderer() = default;
    ~Renderer() = default;

    // Call after OpenGL context is current
    bool init(int viewportW, int viewportH, const std::string& shaderDir);

    void resize(int w, int h);

    // Main render entry – call every frame
    void render(const Game& game, const Camera& camera,
                const std::vector<HighlightCell>& highlights,
                float elapsedTime,
                const PieceMoveAnim& pieceAnim);

    // Highlight a selected piece
    void setSelectedPiece(int playerIdx, int pieceIdx);
    void clearSelection();

    Camera& camera() { return m_camera; }

    // World-space position for a grid cell (public so Application can use it)
    static glm::vec3 gridToWorld(glm::ivec2 gp);

    // Y level at which pieces are rendered (public for Application to read)
    static constexpr float PIECE_Y   = 0.05f;
    static constexpr float CELL_SIZE = 1.3f;

private:
    // Sub-renderers
    void renderBoard(const Camera& cam, const glm::vec3& camPos);
    void renderPieces(const Game& game, const Camera& cam,
                      const glm::vec3& camPos, float elapsedTime,
                      const PieceMoveAnim& anim);
    void renderHighlights(const std::vector<HighlightCell>& hl,
                          const Camera& cam, float elapsedTime);
    void renderDice(const Game& game, const Camera& cam, const glm::vec3& camPos);

    // Load shaders either from files or fallback to embedded source
    bool loadShaders(const std::string& dir);
    bool buildFallbackShaders();

    int m_width{800}, m_height{600};

    Shader  m_boardShader;
    Shader  m_pieceShader;
    Shader  m_flatShader;

    // Board: top surface (textured) + body (lit solid, wood colour)
    Mesh    m_boardMesh;     // flat quad at y=0
    Mesh    m_boardBodyMesh; // sides + bottom slab
    Texture m_boardTex;

    // Shared piece token mesh
    Mesh    m_pieceMesh;

    // Dice
    Mesh    m_diceMesh;
    Texture m_diceTex;

    // Highlight quad
    Mesh    m_quadMesh;

    // Selection state
    int m_selectedPlayer{-1};
    int m_selectedPiece{-1};

    Camera m_camera;
};

} // namespace Ludo
