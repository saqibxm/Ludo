#include "Texture.hpp"
#include "../core/Types.hpp"
#include <cmath>
#include <algorithm>
#include <iostream>
#include <vector>
#include <set>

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
// Generates a 15×15 Ludo board colour image at texSize × texSize pixels.

Texture Texture::makeBoardTexture(int texSize) {
    const int G  = BOARD_SIZE;     // 15
    const int ts = texSize / G;    // tile size in pixels
    int stride   = texSize * 4;
    std::vector<unsigned char> buf(static_cast<size_t>(texSize * texSize * 4), 255);

    // ── Pixel primitives ──────────────────────────────────────────────────
    auto sp = [&](int x, int y, unsigned char r, unsigned char g, unsigned char b) {
        if (x >= 0 && x < texSize && y >= 0 && y < texSize)
            setPixel(buf, stride, x, y, r, g, b);
    };
    auto fillRect = [&](int x0, int y0, int x1, int y1,
                         unsigned char r, unsigned char g, unsigned char b) {
        for (int y = y0; y <= y1; ++y)
            for (int x = x0; x <= x1; ++x) sp(x, y, r, g, b);
    };
    auto fillCircle = [&](int cx, int cy, int rad,
                           unsigned char r, unsigned char g, unsigned char b) {
        for (int y = cy - rad; y <= cy + rad; ++y)
            for (int x = cx - rad; x <= cx + rad; ++x)
                if ((x-cx)*(x-cx) + (y-cy)*(y-cy) <= rad*rad) sp(x, y, r, g, b);
    };
    // Ring (hollow circle)
    auto drawRing = [&](int cx, int cy, int rad, int thickness,
                         unsigned char r, unsigned char g, unsigned char b) {
        int inner2 = (rad - thickness) * (rad - thickness);
        int outer2 = rad * rad;
        for (int y = cy - rad; y <= cy + rad; ++y)
            for (int x = cx - rad; x <= cx + rad; ++x) {
                int d2 = (x-cx)*(x-cx) + (y-cy)*(y-cy);
                if (d2 >= inner2 && d2 <= outer2) sp(x, y, r, g, b);
            }
    };
    // Fill one grid tile with solid colour + thin border
    auto fillTile = [&](int tx, int ty,
                         unsigned char r, unsigned char g, unsigned char b,
                         int bw = 2,
                         unsigned char br = 80, unsigned char bg = 80, unsigned char bb = 80) {
        int px0 = tx * ts, py0 = ty * ts;
        fillRect(px0, py0, px0 + ts - 1, py0 + ts - 1, r, g, b);
        for (int k = 0; k < bw; ++k) {
            for (int i = 0; i < ts; ++i) {
                sp(px0 + k,         py0 + i,         br, bg, bb);
                sp(px0 + ts - 1 - k, py0 + i,        br, bg, bb);
                sp(px0 + i,         py0 + k,         br, bg, bb);
                sp(px0 + i,         py0 + ts - 1 - k, br, bg, bb);
            }
        }
    };

    // ── Colour palette ────────────────────────────────────────────────────
    // Home zone fill colours (vivid)
    unsigned char rR=220, rG=35, rB=35;       // Red
    unsigned char bR=20, bG=55, bB=215;       // Blue
    unsigned char yR=230, yG=195, yB=10;      // Yellow
    unsigned char gR=15, gG=180, gB=40;       // Green

    // Pastel tint for home zone inner areas
    auto lighten = [](unsigned char c, unsigned char amount) -> unsigned char {
        return static_cast<unsigned char>(std::min(255, static_cast<int>(c) + amount));
    };

    // ── 1. Base: cream board background ──────────────────────────────────
    fillRect(0, 0, texSize-1, texSize-1, 248, 245, 230);

    // ── 2. Track cells (white) ────────────────────────────────────────────
    // Fill all 15×15 cells with white/light track colour, border applied by fillTile
    const auto& path = fourPlayerPath();
    // Collect track cell set
    std::set<std::pair<int,int>> trackCells;
    for (const auto& p : path) trackCells.insert({p.x, p.y});
    // Also home columns
    for (int i = 0; i < HOME_COL_LENGTH; ++i) {
        for (int ci = 0; ci < MAX_PLAYERS_4P; ++ci) {
            auto hc = homeColSquare4P(static_cast<PlayerColor>(ci), i);
            trackCells.insert({hc.x, hc.y});
        }
    }
    // Center cell
    trackCells.insert({7, 7});

    for (auto& [row, col] : trackCells)
        fillTile(col, row, 248, 248, 248,  2,  100, 100, 100);

    // ── 3. Home-base corner zones ─────────────────────────────────────────
    // Red: rows 0-5, cols 0-5 (top-left)
    for (int y = 0; y < 6; ++y)
        for (int x = 0; x < 6; ++x)
            fillTile(x, y, lighten(rR,60), lighten(rG,110), lighten(rB,110), 1, rR,rG,rB);

    // Blue: rows 0-5, cols 9-14 (top-right)
    for (int y = 0; y < 6; ++y)
        for (int x = 9; x < 15; ++x)
            fillTile(x, y, lighten(bR,100), lighten(bG,100), lighten(bB,70), 1, bR,bG,bB);

    // Yellow: rows 9-14, cols 9-14 (bottom-right)
    for (int y = 9; y < 15; ++y)
        for (int x = 9; x < 15; ++x)
            fillTile(x, y, lighten(yR,30), lighten(yG,50), lighten(yB,120), 1, yR,yG,yB);

    // Green: rows 9-14, cols 0-5 (bottom-left)
    for (int y = 9; y < 15; ++y)
        for (int x = 0; x < 6; ++x)
            fillTile(x, y, lighten(gR,115), lighten(gG,60), lighten(gB,80), 1, gR,gG,gB);

    // ── 4. Home-zone inner circle areas (large coloured circle per zone) ──
    // Each zone has a big circle in the inner 4×4 area, plus 4 small piece-spawn circles
    struct ZoneInfo { int ox, oy; unsigned char r,g,b; };
    ZoneInfo zones[4] = {
        {0,   0,   rR, rG, rB},   // Red   top-left
        {9,   0,   bR, bG, bB},   // Blue  top-right
        {9,   9,   yR, yG, yB},   // Yellow bottom-right
        {0,   9,   gR, gG, gB},   // Green  bottom-left
    };
    for (auto& z : zones) {
        int mid = z.ox * ts + 3 * ts;  // centre of the 6×6 zone in X pixels
        int miy = z.oy * ts + 3 * ts;  // centre in Y pixels
        // Large background circle
        fillCircle(mid, miy, ts*2 + ts/2, z.r, z.g, z.b);
        // White inner circle (ring area where pieces rest)
        fillCircle(mid, miy, ts*2,
                   lighten(z.r,80), lighten(z.g,80), lighten(z.b,80));
        // Black outline
        drawRing(mid, miy, ts*2 + ts/2, 3, 40, 40, 40);
        // 4 piece-spawn circles
        int offsets[4][2] = {{-ts, -ts}, {ts, -ts}, {-ts, ts}, {ts, ts}};
        for (auto& o : offsets) {
            int cx = mid + o[0], cy = miy + o[1];
            fillCircle(cx, cy, ts/2 - 2, 255, 255, 255);
            drawRing(cx, cy, ts/2 - 2, 3, 40, 40, 40);
        }
    }

    // ── 5. Home column stripes (vivid colour fills) ────────────────────────
    // Red HC: row 7, cols 1-5
    for (int x = 1; x < 6; ++x) fillTile(x, 7, rR, rG, rB, 1, 80,30,30);
    // Blue HC: col 7, rows 1-5
    for (int y = 1; y < 6; ++y) fillTile(7, y, bR, bG, bB, 1, 20,30,90);
    // Yellow HC: row 7, cols 9-13
    for (int x = 9; x < 14; ++x) fillTile(x, 7, yR, yG, yB, 1, 90,80,10);
    // Green HC: col 7, rows 9-13
    for (int y = 9; y < 14; ++y) fillTile(7, y, gR, gG, gB, 1, 10,70,20);

    // ── 6. Center finishing tile (golden gradient) ─────────────────────────
    {
        int px0 = 7*ts, py0 = 7*ts;
        // Base: rich gold
        fillRect(px0, py0, px0+ts-1, py0+ts-1, 230, 185, 30);
        // Gradient: lighter toward centre
        int half = ts / 2;
        for (int dy = 0; dy < ts; ++dy)
            for (int dx = 0; dx < ts; ++dx) {
                float dist = std::sqrt(static_cast<float>((dx-half)*(dx-half)+(dy-half)*(dy-half)));
                float t = 1.f - std::min(1.f, dist / half);
                int cr = static_cast<int>(230 + t * 20);
                int cg = static_cast<int>(185 + t * 50);
                int cb = static_cast<int>(30  + t * 20);
                sp(px0+dx, py0+dy, (unsigned char)std::min(255,cr),
                                   (unsigned char)std::min(255,cg),
                                   (unsigned char)std::min(255,cb));
            }
        drawRing(px0 + half, py0 + half, half - 2, 3, 180, 140, 20);
        drawRing(7*ts + half, 7*ts + half, half/2,  2, 160, 120, 10);
    }

    // ── 7. Safe-square star markers (gold tile + dot) ─────────────────────
    constexpr int SAFE_IDX[] = {0, 8, 13, 21, 26, 34, 39, 47};
    for (int s : SAFE_IDX) {
        auto p = path[static_cast<size_t>(s)];
        int px0 = p.y * ts, py0 = p.x * ts;
        int half = ts / 2;
        // Gold background
        fillRect(px0+2, py0+2, px0+ts-3, py0+ts-3, 255, 205, 30);
        // Draw a simple 4-pointed star by overlapping two rectangles
        int bw = ts/6, bl = ts - 6;
        fillRect(px0 + half - bw, py0 + 3,
                 px0 + half + bw, py0 + ts - 4,
                 220, 160, 10);
        fillRect(px0 + 3, py0 + half - bw,
                 px0 + ts - 4, py0 + half + bw,
                 220, 160, 10);
        fillCircle(px0 + half, py0 + half, bw + 1, 180, 120, 0);
    }

    // ── 8. Home-entry squares (small coloured inset) ─────────────────────
    // These are the squares just before home columns – mark with player colour
    static const int ENTRY_BEFORE_HC[4][2] = {{7,0},{0,7},{7,14},{14,7}};
    unsigned char eColors[4][3] = {{rR,rG,rB},{bR,bG,bB},{yR,yG,yB},{gR,gG,gB}};
    for (int i = 0; i < 4; ++i) {
        int row = ENTRY_BEFORE_HC[i][0], col = ENTRY_BEFORE_HC[i][1];
        int px0 = col*ts, py0 = row*ts;
        int half = ts/2;
        fillRect(px0+3, py0+3, px0+ts-4, py0+ts-4, 248,248,248);
        fillCircle(px0+half, py0+half, half-4, eColors[i][0], eColors[i][1], eColors[i][2]);
    }

    Texture t;
    t.loadFromMemory(buf.data(), texSize, texSize);
    return t;
}

// ── Dice face texture ─────────────────────────────────────────────────────
// Horizontal atlas: faces 1-6 side by side, each faceSize × faceSize pixels.
// Ivory background with dark dots for a classic bone-dice look.

Texture Texture::makeDiceFaceTexture(int faceSize) {
    int W = faceSize * 6, H = faceSize;
    std::vector<unsigned char> buf(static_cast<size_t>(W * H * 4));

    // Fill with ivory background
    for (int i = 0; i < W * H; ++i) {
        buf[static_cast<size_t>(i*4)]   = 245;
        buf[static_cast<size_t>(i*4+1)] = 242;
        buf[static_cast<size_t>(i*4+2)] = 228;
        buf[static_cast<size_t>(i*4+3)] = 255;
    }

    auto sp4 = [&](int x, int y, unsigned char r, unsigned char g, unsigned char b) {
        if (x >= 0 && x < W && y >= 0 && y < H)
            setPixel(buf, W*4, x, y, r, g, b);
    };
    auto fillCirc = [&](int cx, int cy, int rad,
                         unsigned char r, unsigned char g, unsigned char b) {
        for (int y = cy - rad; y <= cy + rad; ++y)
            for (int x = cx - rad; x <= cx + rad; ++x)
                if ((x-cx)*(x-cx) + (y-cy)*(y-cy) <= rad*rad) sp4(x, y, r, g, b);
    };
    auto drawBorder = [&](int x0, int y0, int w, int h, int bw,
                           unsigned char r, unsigned char g, unsigned char b) {
        for (int k = 0; k < bw; ++k) {
            for (int i = 0; i < w; ++i) { sp4(x0+i,y0+k,r,g,b); sp4(x0+i,y0+h-1-k,r,g,b); }
            for (int i = 0; i < h; ++i) { sp4(x0+k,y0+i,r,g,b); sp4(x0+w-1-k,y0+i,r,g,b); }
        }
    };

    // Dot positions for each face (normalised 0-1 within the face)
    static const float DOTS[6][6][2] = {
        {{0.50f,0.50f}},                                              // 1
        {{0.27f,0.27f},{0.73f,0.73f}},                               // 2
        {{0.27f,0.27f},{0.50f,0.50f},{0.73f,0.73f}},                 // 3
        {{0.27f,0.27f},{0.73f,0.27f},{0.27f,0.73f},{0.73f,0.73f}},   // 4
        {{0.27f,0.27f},{0.73f,0.27f},{0.50f,0.50f},{0.27f,0.73f},{0.73f,0.73f}}, // 5
        {{0.27f,0.27f},{0.73f,0.27f},{0.27f,0.50f},{0.73f,0.50f},{0.27f,0.73f},{0.73f,0.73f}}, // 6
    };
    static const int DOTCNT[6] = {1,2,3,4,5,6};

    int dotRad = std::max(2, faceSize / 9);   // nicely sized dots

    for (int face = 0; face < 6; ++face) {
        int ox = face * faceSize;
        // Rounded-rect effect: just slightly different background at corners
        // Dark border
        drawBorder(ox, 0, faceSize, faceSize, 3, 30, 30, 30);
        // Dots (dark red for face 1 like a traditional die, black for rest)
        unsigned char dr = 20, dg = 20, db = 20;
        if (face == 0) { dr = 180; dg = 20; db = 20; }  // face 1: red dot (traditional)
        for (int d = 0; d < DOTCNT[face]; ++d) {
            int cx = ox + static_cast<int>(DOTS[face][d][0] * faceSize);
            int cy =      static_cast<int>(DOTS[face][d][1] * faceSize);
            fillCirc(cx, cy, dotRad, dr, dg, db);
            // Highlight on dot
            fillCirc(cx - dotRad/3, cy - dotRad/3, dotRad/3, 80, 80, 80);
        }
    }
    Texture t;
    t.loadFromMemory(buf.data(), W, H);
    return t;
}

} // namespace Ludo
