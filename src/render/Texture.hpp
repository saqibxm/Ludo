#pragma once
#include "GLIncludes.hpp"
#include <glm/glm.hpp>
#include <string>
#include <vector>

namespace Ludo {

class Texture {
public:
    Texture() = default;
    ~Texture() { destroy(); }

    Texture(const Texture&) = delete;
    Texture& operator=(const Texture&) = delete;
    Texture(Texture&& o) noexcept : m_id(o.m_id), m_width(o.m_width), m_height(o.m_height)
        { o.m_id = 0; }
    Texture& operator=(Texture&& o) noexcept {
        if (this != &o) { destroy(); m_id=o.m_id; m_width=o.m_width; m_height=o.m_height; o.m_id=0; }
        return *this;
    }

    // Load from file (requires stb_image)
    bool loadFromFile(const std::string& path);

    // Load from raw RGBA pixel data
    void loadFromMemory(const unsigned char* data, int width, int height);

    // ── Procedural textures ───────────────────────────────────────────────────

    // Solid colour texture (1×1)
    static Texture makeColor(glm::vec4 rgba);

    // Checkerboard pattern
    static Texture makeCheckerboard(int size, glm::vec4 c1, glm::vec4 c2);

    // Ludo board background texture (15×15 coloured grid)
    static Texture makeBoardTexture(int texSize = 512);

    // Dice face texture (atlas: 6 faces in a row)
    static Texture makeDiceFaceTexture(int faceSize = 64);

    // Bind to a texture unit
    void bind(int unit = 0) const;

    GLuint id()     const { return m_id; }
    int    width()  const { return m_width; }
    int    height() const { return m_height; }
    bool   valid()  const { return m_id != 0; }

private:
    void destroy() { if (m_id) { glDeleteTextures(1, &m_id); m_id = 0; } }

    GLuint m_id{0};
    int    m_width{0}, m_height{0};
};

} // namespace Ludo
