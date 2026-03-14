#include "Mesh.hpp"
#include <cmath>
#include <algorithm>
#include <utility>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace Ludo {

// ── Move semantics ─────────────────────────────────────────────────────────

Mesh::Mesh(Mesh&& o) noexcept
    : m_vao(o.m_vao), m_vbo(o.m_vbo), m_ebo(o.m_ebo), m_indexCount(o.m_indexCount)
{
    o.m_vao = o.m_vbo = o.m_ebo = 0;
    o.m_indexCount = 0;
}

Mesh& Mesh::operator=(Mesh&& o) noexcept {
    if (this != &o) {
        destroy();
        m_vao = o.m_vao; m_vbo = o.m_vbo; m_ebo = o.m_ebo;
        m_indexCount = o.m_indexCount;
        o.m_vao = o.m_vbo = o.m_ebo = 0;
        o.m_indexCount = 0;
    }
    return *this;
}

// ── Upload ─────────────────────────────────────────────────────────────────

void Mesh::upload(const std::vector<Vertex>& vertices,
                  const std::vector<unsigned int>& indices)
{
    destroy();
    m_indexCount = static_cast<int>(indices.size());

    glGenVertexArrays(1, &m_vao);
    glGenBuffers(1, &m_vbo);
    glGenBuffers(1, &m_ebo);

    glBindVertexArray(m_vao);

    glBindBuffer(GL_ARRAY_BUFFER, m_vbo);
    glBufferData(GL_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)),
                 vertices.data(), GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 static_cast<GLsizeiptr>(indices.size() * sizeof(unsigned int)),
                 indices.data(), GL_STATIC_DRAW);

    // location 0: position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, position)));
    glEnableVertexAttribArray(0);
    // location 1: normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, normal)));
    glEnableVertexAttribArray(1);
    // location 2: texCoord
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, texCoord)));
    glEnableVertexAttribArray(2);
    // location 3: color
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex),
                          reinterpret_cast<void*>(offsetof(Vertex, color)));
    glEnableVertexAttribArray(3);

    glBindVertexArray(0);
}

void Mesh::draw() const {
    if (!m_vao) return;
    glBindVertexArray(m_vao);
    glDrawElements(GL_TRIANGLES, m_indexCount, GL_UNSIGNED_INT, nullptr);
    glBindVertexArray(0);
}

void Mesh::destroy() {
    if (m_vao) { glDeleteVertexArrays(1, &m_vao); m_vao = 0; }
    if (m_vbo) { glDeleteBuffers(1, &m_vbo); m_vbo = 0; }
    if (m_ebo) { glDeleteBuffers(1, &m_ebo); m_ebo = 0; }
    m_indexCount = 0;
}

// ── Quad ───────────────────────────────────────────────────────────────────

Mesh Mesh::makeQuad(float size, const glm::vec3& color) {
    float h = size * 0.5f;
    std::vector<Vertex> verts = {
        {{-h,0, h},{0,1,0},{0,1},color},
        {{ h,0, h},{0,1,0},{1,1},color},
        {{ h,0,-h},{0,1,0},{1,0},color},
        {{-h,0,-h},{0,1,0},{0,0},color},
    };
    std::vector<unsigned int> idx = {0,1,2, 0,2,3};
    Mesh m;
    m.upload(verts, idx);
    return m;
}

// ── Cylinder ───────────────────────────────────────────────────────────────

Mesh Mesh::makeCylinder(float radius, float height, int seg, const glm::vec3& color) {
    std::vector<Vertex> verts;
    std::vector<unsigned int> idx;

    float hh = height * 0.5f;
    // Side
    for (int i = 0; i <= seg; ++i) {
        float t  = static_cast<float>(i) / seg;
        float a  = t * 2.f * static_cast<float>(M_PI);
        float cx = std::cos(a);
        float cz = std::sin(a);
        // bottom
        verts.push_back({{radius*cx,-hh,radius*cz},{cx,0,cz},{t,0},color});
        // top
        verts.push_back({{radius*cx, hh,radius*cz},{cx,0,cz},{t,1},color});
    }
    for (int i = 0; i < seg; ++i) {
        unsigned int b0 = static_cast<unsigned int>(i*2);
        idx.insert(idx.end(), {b0, b0+1, b0+2, b0+2, b0+1, b0+3});
    }

    // Top cap
    unsigned int topCenter = static_cast<unsigned int>(verts.size());
    verts.push_back({{0, hh, 0},{0,1,0},{0.5f,0.5f},color});
    unsigned int ringStart = 1u; // top ring verts are at odd indices
    for (int i = 0; i < seg; ++i) {
        unsigned int a = static_cast<unsigned int>(i*2+1);
        unsigned int b = static_cast<unsigned int>((i+1)*2+1);
        idx.insert(idx.end(), {topCenter, a, b});
    }

    // Bottom cap
    unsigned int botCenter = static_cast<unsigned int>(verts.size());
    verts.push_back({{0,-hh, 0},{0,-1,0},{0.5f,0.5f},color});
    for (int i = 0; i < seg; ++i) {
        unsigned int a = static_cast<unsigned int>(i*2);
        unsigned int b = static_cast<unsigned int>((i+1)*2);
        idx.insert(idx.end(), {botCenter, b, a});
    }

    Mesh m;
    m.upload(verts, idx);
    return m;
}

// ── Sphere ─────────────────────────────────────────────────────────────────

Mesh Mesh::makeSphere(float radius, int rings, int sectors, const glm::vec3& color) {
    std::vector<Vertex> verts;
    std::vector<unsigned int> idx;

    for (int r = 0; r <= rings; ++r) {
        float phi = static_cast<float>(M_PI) * (static_cast<float>(r) / rings - 0.5f);
        float y   = radius * std::sin(phi);
        float rc  = radius * std::cos(phi);
        for (int s = 0; s <= sectors; ++s) {
            float theta = 2.f * static_cast<float>(M_PI) * (static_cast<float>(s) / sectors);
            float x = rc * std::cos(theta);
            float z = rc * std::sin(theta);
            glm::vec3 n = glm::normalize(glm::vec3(x,y,z));
            float u = static_cast<float>(s) / sectors;
            float v = static_cast<float>(r) / rings;
            verts.push_back({{x,y,z},n,{u,v},color});
        }
    }
    for (int r = 0; r < rings; ++r) {
        for (int s = 0; s < sectors; ++s) {
            unsigned int a = static_cast<unsigned int>(r*(sectors+1)+s);
            unsigned int b = a + 1u;
            unsigned int c = a + static_cast<unsigned int>(sectors+1);
            unsigned int d = c + 1u;
            idx.insert(idx.end(), {a,c,b, b,c,d});
        }
    }
    Mesh m;
    m.upload(verts, idx);
    return m;
}

// ── Piece token (cylinder + dome top) ─────────────────────────────────────

Mesh Mesh::makePieceToken(float radius, float height, const glm::vec3& color) {
    std::vector<Vertex> verts;
    std::vector<unsigned int> idx;
    const int SEG = 24;
    float bodyH = height * 0.65f;
    float domeR = radius * 1.1f;
    float bodyY = -height * 0.5f;

    // Body (cylinder)
    for (int i = 0; i <= SEG; ++i) {
        float t = static_cast<float>(i) / SEG;
        float a = t * 2.f * static_cast<float>(M_PI);
        float cx = std::cos(a), cz = std::sin(a);
        verts.push_back({{radius*cx, bodyY,           radius*cz},{cx,0,cz},{t,0},color});
        verts.push_back({{radius*cx, bodyY+bodyH,     radius*cz},{cx,0,cz},{t,1},color});
    }
    for (int i = 0; i < SEG; ++i) {
        unsigned int b = static_cast<unsigned int>(i*2);
        idx.insert(idx.end(),{b,b+1,b+2, b+2,b+1,b+3});
    }

    // Bottom cap
    unsigned int bc = static_cast<unsigned int>(verts.size());
    verts.push_back({{0,bodyY,0},{0,-1,0},{0.5f,0.5f},color});
    for (int i = 0; i < SEG; ++i) {
        unsigned int a = static_cast<unsigned int>(i*2);
        unsigned int b = static_cast<unsigned int>((i+1)*2);
        idx.insert(idx.end(),{bc,b,a});
    }

    // Dome (hemisphere)
    const int DR = 10;
    float domeBaseY = bodyY + bodyH;
    unsigned int domeStart = static_cast<unsigned int>(verts.size());
    for (int r = 0; r <= DR; ++r) {
        float phi = static_cast<float>(M_PI * 0.5) * (static_cast<float>(r)/DR);
        float dy  = domeR * std::sin(phi);
        float rc2 = domeR * std::cos(phi);
        for (int s = 0; s <= SEG; ++s) {
            float theta = 2.f * static_cast<float>(M_PI) * (static_cast<float>(s)/SEG);
            float x = rc2 * std::cos(theta);
            float z = rc2 * std::sin(theta);
            float y = domeBaseY + dy;
            glm::vec3 n = glm::normalize(glm::vec3(x, dy, z));
            verts.push_back({{x,y,z},n,{static_cast<float>(s)/SEG,static_cast<float>(r)/DR},color});
        }
    }
    for (int r = 0; r < DR; ++r) {
        for (int s = 0; s < SEG; ++s) {
            unsigned int a = domeStart + static_cast<unsigned int>(r*(SEG+1)+s);
            unsigned int b = a+1u;
            unsigned int c = a+static_cast<unsigned int>(SEG+1);
            unsigned int d = c+1u;
            idx.insert(idx.end(),{a,c,b, b,c,d});
        }
    }

    Mesh m;
    m.upload(verts, idx);
    return m;
}

// ── Cube ───────────────────────────────────────────────────────────────────

Mesh Mesh::makeCube(const glm::vec3& color) {
    float h = 0.5f;
    // 6 faces, each 4 vertices
    struct Face { glm::vec3 n; glm::vec3 corners[4]; };
    Face faces[6] = {
        {{ 0, 0, 1},{{ -h,-h, h},{ h,-h, h},{ h, h, h},{-h, h, h}}},
        {{ 0, 0,-1},{{  h,-h,-h},{-h,-h,-h},{-h, h,-h},{ h, h,-h}}},
        {{ 0, 1, 0},{{ -h, h,-h},{-h, h, h},{ h, h, h},{ h, h,-h}}},
        {{ 0,-1, 0},{{ -h,-h, h},{-h,-h,-h},{ h,-h,-h},{ h,-h, h}}},
        {{ 1, 0, 0},{{  h,-h, h},{ h,-h,-h},{ h, h,-h},{ h, h, h}}},
        {{-1, 0, 0},{{ -h,-h,-h},{-h,-h, h},{-h, h, h},{-h, h,-h}}},
    };
    std::vector<Vertex> verts;
    std::vector<unsigned int> idx;
    glm::vec2 uvs[4] = {{0,0},{1,0},{1,1},{0,1}};
    for (int f = 0; f < 6; ++f) {
        unsigned int base = static_cast<unsigned int>(verts.size());
        for (int i = 0; i < 4; ++i)
            verts.push_back({faces[f].corners[i], faces[f].n, uvs[i], color});
        idx.insert(idx.end(), {base,base+1,base+2, base,base+2,base+3});
    }
    Mesh m;
    m.upload(verts, idx);
    return m;
}

// ── Dice ───────────────────────────────────────────────────────────────────

Mesh Mesh::makeDice(float size) {
    return makeCube({1,1,1});   // textured in Texture.cpp with dot patterns
}

} // namespace Ludo
