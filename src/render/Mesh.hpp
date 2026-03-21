#pragma once
#include "GLIncludes.hpp"
#include <glm/glm.hpp>
#include <vector>
#include <string>

namespace Ludo {

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
    glm::vec3 color;     // per-vertex tint (1,1,1 = no tint)
};

class Mesh {
public:
    Mesh() = default;
    ~Mesh() { destroy(); }

    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    Mesh(Mesh&& o) noexcept;
    Mesh& operator=(Mesh&& o) noexcept;

    void upload(const std::vector<Vertex>& vertices,
                const std::vector<unsigned int>& indices);

    void draw() const;

    bool valid() const { return m_vao != 0; }
    int  indexCount() const { return m_indexCount; }

    // ── Procedural geometry factories ─────────────────────────────────────────

    // Flat quad at y=0, centred at origin, size × size
    static Mesh makeQuad(float size = 1.0f, const glm::vec3& color = {1,1,1});

    // Cylinder (upright, centred at origin)
    static Mesh makeCylinder(float radius, float height,
                              int   segments = 20,
                              const glm::vec3& color = {1,1,1});

    // Sphere (centred at origin)
    static Mesh makeSphere(float radius, int rings = 16, int sectors = 32,
                            const glm::vec3& color = {1,1,1});

    // Rounded-top token (cylinder body + dome top) – the Ludo piece
    static Mesh makePieceToken(float radius = 0.35f, float height = 0.55f,
                                const glm::vec3& color = {1,1,1});

    // Unit cube centred at origin
    static Mesh makeCube(const glm::vec3& color = {1,1,1});

    // Board body: 4 sides + bottom (no top) – the physical slab under the board surface
    // topSize = full board world width, thickness = vertical extent below y=0
    static Mesh makeBoardBody(float topSize, float thickness = 0.55f,
                               const glm::vec3& color = {0.38f, 0.22f, 0.07f});

    // Dice cube with per-face UV coordinates pointing into a horizontal atlas
    // Atlas layout (left→right): face1 face2 face3 face4 face5 face6
    // Cube face normals: +Y=1, -Y=6, +Z=2, -Z=5, +X=3, -X=4
    static Mesh makeDiceTextured(float size = 0.38f);

    // Dice mesh – cube with rounded corners approximation
    static Mesh makeDice(float size = 0.4f);

private:
    void destroy();

    GLuint m_vao{0}, m_vbo{0}, m_ebo{0};
    int    m_indexCount{0};
};

} // namespace Ludo
