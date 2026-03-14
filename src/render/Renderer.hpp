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
                float animT);   // 0-1 piece-move animation progress

    // Highlight a selected piece
    void setSelectedPiece(int playerIdx, int pieceIdx);
    void clearSelection();

    Camera& camera() { return m_camera; }

private:
    // Sub-renderers
    void renderBoard(const Camera& cam);
    void renderPieces(const Game& game, const Camera& cam, float animT);
    void renderHighlights(const std::vector<HighlightCell>& hl, const Camera& cam);
    void renderDice(const Game& game, const Camera& cam);

    // Convert grid (row,col) → world space XZ centre
    static glm::vec3 gridToWorld(glm::ivec2 gp);

    // Load shaders either from files or fallback to embedded source
    bool loadShaders(const std::string& dir);
    bool buildFallbackShaders();

    int m_width{800}, m_height{600};

    Shader  m_boardShader;
    Shader  m_pieceShader;
    Shader  m_flatShader;    // for highlights / UI quads

    // Board geometry: one big quad + per-tile overlays drawn via instancing
    Mesh    m_boardMesh;
    Texture m_boardTex;

    // Shared piece token mesh (all players reuse the same mesh, tinted by colour)
    Mesh    m_pieceMesh;

    // Dice mesh + texture atlas
    Mesh    m_diceMesh;
    Texture m_diceTex;

    // Highlight quad
    Mesh    m_quadMesh;

    // Selection state
    int m_selectedPlayer{-1};
    int m_selectedPiece{-1};

    Camera m_camera;

    // World-space scale: one grid cell = CELL_SIZE world units
    static constexpr float CELL_SIZE = 1.3f;
    static constexpr float PIECE_Y   = 0.05f;
};

} // namespace Ludo
