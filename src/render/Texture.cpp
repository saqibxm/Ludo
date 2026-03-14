#include "Texture.hpp"
#include "../core/Types.hpp"
#include <cmath>
#include <algorithm>
#include <iostream>
#include <vector>

// stb_image – single header, compile once here
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

namespace Ludo {

bool Texture::loadFromFile(const std::string& path) {
    stbi_set_flip_vertically_on_load(true);
    int channels;
    unsigned char* data = stbi_load(path.c_str(), &m_width, &m_height, &channels, 4);
    if (!data) {
        std::cerr << "[Texture] Cannot load: " << path << " – " << stbi_failure_reason() << "\n";
        return false;
    }
    loadFromMemory(data, m_width, m_height);
    stbi_image_free(data);
    return true;
}

void Texture::loadFromMemory(const unsigned char* data, int width, int height) {
    destroy();
    m_width  = width;
    m_height = height;
    glGenTextures(1, &m_id);
    glBindTexture(GL_TEXTURE_2D, m_id);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glGenerateMipmap(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::bind(int unit) const {
    glActiveTexture(static_cast<GLenum>(GL_TEXTURE0 + unit));
    glBindTexture(GL_TEXTURE_2D, m_id);
}

// ── Procedural helpers ─────────────────────────────────────────────────────

static void setPixel(std::vector<unsigned char>& buf, int stride,
                     int x, int y, unsigned char r, unsigned char g,
                     unsigned char b, unsigned char a = 255) {
    size_t off = static_cast<size_t>(y * stride + x * 4);
    buf[off]   = r; buf[off+1] = g; buf[off+2] = b; buf[off+3] = a;
}

Texture Texture::makeColor(glm::vec4 rgba) {
    unsigned char data[4] = {
        static_cast<unsigned char>(rgba.r * 255),
        static_cast<unsigned char>(rgba.g * 255),
        static_cast<unsigned char>(rgba.b * 255),
        static_cast<unsigned char>(rgba.a * 255)
    };
    Texture t;
    t.loadFromMemory(data, 1, 1);
    return t;
}

Texture Texture::makeCheckerboard(int size, glm::vec4 c1, glm::vec4 c2) {
    std::vector<unsigned char> buf(static_cast<size_t>(size * size * 4));
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            bool even = ((x + y) % 2 == 0);
            const glm::vec4& c = even ? c1 : c2;
            setPixel(buf, size*4, x, y,
                     static_cast<unsigned char>(c.r*255),
                     static_cast<unsigned char>(c.g*255),
                     static_cast<unsigned char>(c.b*255),
                     static_cast<unsigned char>(c.a*255));
        }
    }
    Texture t;
    t.loadFromMemory(buf.data(), size, size);
    return t;
}

// ── Board texture ─────────────────────────────────────────────────────────
// Generates a 15×15 Ludo board map encoded as a colour image.
// Each "tile" is texSize/15 pixels wide.

Texture Texture::makeBoardTexture(int texSize) {
    const int GRID = BOARD_SIZE;  // 15
    int tileSize = texSize / GRID;
    std::vector<unsigned char> buf(static_cast<size_t>(texSize * texSize * 4), 255);

    // Helper lambda: fill a tile (tx,ty) with a colour
    auto fillTile = [&](int tx, int ty, glm::vec4 c) {
        int px0 = tx * tileSize, py0 = ty * tileSize;
        unsigned char r = static_cast<unsigned char>(c.r*255);
        unsigned char g = static_cast<unsigned char>(c.g*255);
        unsigned char b = static_cast<unsigned char>(c.b*255);
        for (int dy = 0; dy < tileSize; ++dy) {
            for (int dx = 0; dx < tileSize; ++dx) {
                setPixel(buf, texSize*4, px0+dx, py0+dy, r, g, b);
            }
        }
    };

    glm::vec4 white  {0.97f, 0.97f, 0.97f, 1.f};
    glm::vec4 lgrey  {0.75f, 0.75f, 0.75f, 1.f};
    glm::vec4 wood   {0.72f, 0.53f, 0.28f, 1.f};   // board surround
    glm::vec4 center {0.95f, 0.95f, 0.80f, 1.f};   // center triangle

    // Player zone colours
    glm::vec4 red   {0.90f, 0.20f, 0.20f, 1.f};
    glm::vec4 blue  {0.20f, 0.40f, 0.90f, 1.f};
    glm::vec4 yellow{0.95f, 0.85f, 0.10f, 1.f};
    glm::vec4 green {0.10f, 0.75f, 0.20f, 1.f};

    // Fill entire board with white
    for (int y = 0; y < GRID; ++y)
        for (int x = 0; x < GRID; ++x)
            fillTile(x, y, white);

    // Corner home-base zones (6×6 corners)
    // Red: top-left (0-5, 0-5)
    for (int y=0;y<6;++y) for (int x=0;x<6;++x) fillTile(x,y, {0.98f,0.80f,0.80f,1.f});
    // Blue: top-right (9-14, 0-5)
    for (int y=0;y<6;++y) for (int x=9;x<15;++x) fillTile(x,y, {0.80f,0.85f,0.98f,1.f});
    // Yellow: bottom-right (9-14, 9-14)
    for (int y=9;y<15;++y) for (int x=9;x<15;++x) fillTile(x,y, {0.98f,0.98f,0.75f,1.f});
    // Green: bottom-left (0-5, 9-14)
    for (int y=9;y<15;++y) for (int x=0;x<6;++x) fillTile(x,y, {0.78f,0.95f,0.80f,1.f});

    // Home column stripes
    // Red HC: row 7, col 1-5
    for (int x=1;x<6;++x) fillTile(x,7, {0.90f,0.20f,0.20f,1.f});
    // Blue HC: col 7, row 1-5
    for (int y=1;y<6;++y) fillTile(7,y, {0.20f,0.40f,0.90f,1.f});
    // Yellow HC: row 7, col 9-13
    for (int x=9;x<14;++x) fillTile(x,7, {0.95f,0.85f,0.10f,1.f});
    // Green HC: col 7, row 9-13
    for (int y=9;y<14;++y) fillTile(7,y, {0.10f,0.75f,0.20f,1.f});

    // Center tile
    fillTile(7, 7, {0.90f,0.80f,0.55f,1.f});

    // Safe squares (star mark – light orange fill)
    auto markSafe = [&](int x, int y) {
        fillTile(x, y, {1.0f, 0.78f, 0.20f, 1.f});
    };
    const auto& path = fourPlayerPath();
    int safeIdx[] = {0, 8, 13, 21, 26, 34, 39, 47};
    for (int s : safeIdx) {
        auto p = path[static_cast<size_t>(s)];
        markSafe(p.y, p.x);
    }

    // Add a thin grid border between tiles
    unsigned char gb = 150;
    for (int y = 0; y < GRID; ++y) {
        for (int x = 0; x < GRID; ++x) {
            int px0 = x*tileSize, py0 = y*tileSize;
            for (int k = 0; k < tileSize && px0+k < texSize; ++k) {
                setPixel(buf, texSize*4, px0,   py0+k, gb,gb,gb);
                setPixel(buf, texSize*4, px0+k, py0,   gb,gb,gb);
            }
        }
    }

    Texture t;
    t.loadFromMemory(buf.data(), texSize, texSize);
    return t;
}

// ── Dice face texture ─────────────────────────────────────────────────────
// Horizontal atlas: faces 1-6 side by side, each faceSize×faceSize

Texture Texture::makeDiceFaceTexture(int faceSize) {
    int W = faceSize * 6, H = faceSize;
    std::vector<unsigned char> buf(static_cast<size_t>(W * H * 4), 255);

    // Dot positions for faces 1-6
    static const float DOTS[6][9][2] = {
        {{0.5f,0.5f}},
        {{0.25f,0.25f},{0.75f,0.75f}},
        {{0.25f,0.25f},{0.50f,0.50f},{0.75f,0.75f}},
        {{0.25f,0.25f},{0.75f,0.25f},{0.25f,0.75f},{0.75f,0.75f}},
        {{0.25f,0.25f},{0.75f,0.25f},{0.50f,0.50f},{0.25f,0.75f},{0.75f,0.75f}},
        {{0.25f,0.25f},{0.75f,0.25f},{0.25f,0.50f},{0.75f,0.50f},{0.25f,0.75f},{0.75f,0.75f}},
    };
    static const int DOTCOUNTS[6] = {1,2,3,4,5,6};

    float dotR = faceSize * 0.07f;
    for (int face = 0; face < 6; ++face) {
        int faceOffX = face * faceSize;
        // White background already set
        // Draw black dots
        for (int d = 0; d < DOTCOUNTS[face]; ++d) {
            float cx = DOTS[face][d][0] * faceSize + faceOffX;
            float cy = DOTS[face][d][1] * faceSize;
            for (int py = 0; py < faceSize; ++py) {
                for (int px = faceOffX; px < faceOffX + faceSize; ++px) {
                    float dx = px - cx, dy = py - cy;
                    if (dx*dx + dy*dy <= dotR*dotR) {
                        setPixel(buf, W*4, px, py, 30,30,30);
                    }
                }
            }
        }
        // Black border
        for (int k = 0; k < faceSize; ++k) {
            setPixel(buf, W*4, faceOffX+k, 0,          10,10,10);
            setPixel(buf, W*4, faceOffX+k, faceSize-1,  10,10,10);
            setPixel(buf, W*4, faceOffX,   k,           10,10,10);
            setPixel(buf, W*4, faceOffX+faceSize-1, k,  10,10,10);
        }
    }
    Texture t;
    t.loadFromMemory(buf.data(), W, H);
    return t;
}

} // namespace Ludo
