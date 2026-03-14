#include "Application.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <algorithm>
#include <cmath>

namespace Ludo {

// ── GLFW error callback ────────────────────────────────────────────────────
static void glfwErrCb(int code, const char* msg) {
    std::cerr << "[GLFW] Error " << code << ": " << msg << "\n";
}

Application::Application() = default;

Application::~Application() {
    if (m_window) {
        GameUI::shutdown();
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }
}

bool Application::init(int width, int height, const std::string& title) {
    glfwSetErrorCallback(glfwErrCb);
    if (!glfwInit()) {
        std::cerr << "[App] glfwInit failed\n";
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    glfwWindowHint(GLFW_SAMPLES, 4);   // MSAA x4

    m_window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!m_window) {
        std::cerr << "[App] Failed to create GLFW window\n";
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);  // VSync

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "[App] Failed to load OpenGL via glad\n";
        return false;
    }
    std::cout << "[App] OpenGL " << glGetString(GL_VERSION)
              << " | " << glGetString(GL_RENDERER) << "\n";

    // Input manager
    m_input = std::make_unique<InputManager>(m_window);

    // Camera resize callback
    m_input->onResize = [this](int w, int h) {
        m_renderer.resize(w, h);
    };

    // Renderer
    if (!m_renderer.init(width, height, "assets/shaders")) {
        std::cerr << "[App] Renderer init failed\n";
        return false;
    }

    // ImGui
    GameUI::init(m_window);

    // Wire up game events
    m_game.events.onTurnStart = [](int /*pi*/) {};
    m_game.events.onDiceRolled= [](DiceResult) {};
    m_game.events.onPieceMoved= [this](int,int) { rebuildHighlights(); };
    m_game.events.onCapture   = [](int,int) {};
    m_game.events.onGameOver  = [this]() { /* handled in update */ };

    m_inMenu = true;
    return true;
}

// ── Main loop ─────────────────────────────────────────────────────────────

void Application::run() {
    double prevTime = glfwGetTime();

    while (!glfwWindowShouldClose(m_window) && m_running) {
        double now = glfwGetTime();
        float  dt  = static_cast<float>(now - prevTime);
        prevTime   = now;
        dt = std::min(dt, 0.05f);   // clamp to 50 ms

        glfwPollEvents();
        m_input->beginFrame();

        processInput(dt);
        update(dt);
        render();

        glfwSwapBuffers(m_window);
    }
}

// ── Input ─────────────────────────────────────────────────────────────────

void Application::processInput(float dt) {
    if (m_inMenu) return;

    const MouseState& ms = m_input->mouse();
    Camera& cam = m_renderer.camera();

    // Right mouse drag → orbit
    if (ms.buttons[1]) {
        cam.orbit(static_cast<float>(ms.dx) * 0.35f,
                  static_cast<float>(-ms.dy) * 0.35f);
    }
    // Middle mouse drag → pan
    if (ms.buttons[2]) {
        cam.pan(static_cast<float>(ms.dx)  * 0.02f,
                static_cast<float>(-ms.dy) * 0.02f);
    }
    // Scroll → zoom
    if (ms.scroll != 0.0) {
        cam.zoom(static_cast<float>(-ms.scroll) * 1.5f);
    }

    // Escape → pause
    if (m_input->isKeyPressed(GLFW_KEY_ESCAPE)) onTogglePause();

    // F5 quick save / F9 quick load
    if (m_input->isKeyPressed(GLFW_KEY_F5)) onSaveGame();
    if (m_input->isKeyPressed(GLFW_KEY_F9)) onLoadGame();

    cam.update(dt);
}

// ── Left-click piece picking ───────────────────────────────────────────────
// We register the mouse-button callback in the input manager and handle
// clicks here when appropriate.

bool Application::pickPiece(double mx, double my) {
    if (m_game.state() != GameState::Playing ||
        m_game.turnPhase() != TurnPhase::SelectPiece) return false;
    if (m_game.currentMoves().empty()) return false;

    // Get viewport dimensions
    int vpW, vpH;
    glfwGetFramebufferSize(m_window, &vpW, &vpH);

    // Compute ray in world space using the camera matrices
    glm::mat4 proj = m_renderer.camera().projectionMatrix();
    glm::mat4 view = m_renderer.camera().viewMatrix();
    glm::mat4 invPV = glm::inverse(proj * view);

    float ndcX = (static_cast<float>(mx) / vpW) * 2.f - 1.f;
    float ndcY = 1.f - (static_cast<float>(my) / vpH) * 2.f;

    glm::vec4 rayNear = invPV * glm::vec4(ndcX, ndcY, -1.f, 1.f);
    glm::vec4 rayFar  = invPV * glm::vec4(ndcX, ndcY,  1.f, 1.f);
    rayNear /= rayNear.w;
    rayFar  /= rayFar.w;

    glm::vec3 rayO = glm::vec3(rayNear);
    glm::vec3 rayD = glm::normalize(glm::vec3(rayFar) - rayO);

    // Intersect with y=0 plane
    if (std::abs(rayD.y) < 1e-6f) return false;
    float t = -rayO.y / rayD.y;
    if (t < 0) return false;
    glm::vec3 hit = rayO + t * rayD;

    // Convert world → grid
    constexpr float CS = 1.3f; // CELL_SIZE
    int col = static_cast<int>(std::floor(hit.x / CS + 7.5f));
    int row = static_cast<int>(std::floor(hit.z / CS + 7.5f));
    glm::ivec2 cell{row, col};

    // Find a move whose destination matches this cell
    const Player& act = m_game.players()[static_cast<size_t>(m_game.activePlayer())];
    for (const auto& mo : m_game.currentMoves()) {
        const Piece& pc = act.piece(mo.pieceIndex);
        glm::ivec2 destCell;
        if (mo.enterBoard) {
            int entryIdx = ENTRY_INDEX_4P[static_cast<int>(act.color())];
            destCell = fourPlayerPath()[static_cast<size_t>(entryIdx)];
        } else if (mo.finishes) {
            destCell = {7, 7};
        } else {
            // Approximate: just match the piece's current cell for selection
            destCell = pc.gridPos();
        }

        if (destCell == cell || pc.gridPos() == cell) {
            onSelectMove(mo);
            return true;
        }
    }
    return false;
}

// ── Update ────────────────────────────────────────────────────────────────

void Application::update(float dt) {
    if (m_statusTimer > 0.f) m_statusTimer -= dt;

    // Register mouse-click handler each frame via the input manager
    // (handled inline here after polling)
    // Check for left-click to pick piece
    static bool prevLMB = false;
    bool curLMB = m_input->isMouseButtonDown(0);
    if (curLMB && !prevLMB && !m_paused && !m_inMenu) {
        // Only if ImGui is NOT capturing mouse
        ImGuiIO& io = ImGui::GetIO();
        if (!io.WantCaptureMouse) {
            double mx, my;
            glfwGetCursorPos(m_window, &mx, &my);
            pickPiece(mx, my);
        }
    }
    prevLMB = curLMB;

    if (m_inMenu || m_paused) return;

    m_game.update(dt);
    m_renderer.camera().update(dt);

    // Piece animation timer
    if (m_animT > 0.f) {
        m_animT = std::max(0.f, m_animT - dt / m_animDuration);
    }
}

// ── Render ────────────────────────────────────────────────────────────────

void Application::render() {
    GameUI::newFrame();

    if (m_inMenu) {
        // Clear to background colour
        glClearColor(0.10f, 0.10f, 0.12f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (m_ui.drawMainMenu(m_pendingConfig)) {
            m_game.newGame(m_pendingConfig);
            m_inMenu = false;
            rebuildHighlights();
        }
    } else {
        m_renderer.render(m_game, m_renderer.camera(), m_highlights, m_animT);

        if (m_paused) {
            m_ui.drawPauseMenu(
                [this]{ onTogglePause(); },
                [this]{ onSaveGame(); },
                [this]{ onLoadGame(); },
                [this]{ onQuit(); });
        } else if (m_game.isGameOver()) {
            m_ui.drawGameOver(m_game,
                [this]{ onNewGame(); },
                [this]{ onQuit(); });
        } else {
            m_ui.drawHUD(m_game,
                [this]{ onRollDice(); },
                [this](const MoveOption& mo){ onSelectMove(mo); },
                [this]{ onSaveGame(); },
                [this]{ onLoadGame(); },
                [this]{ onQuit(); });
        }

#ifdef LUDO_DEBUG
        m_debugUI.draw(m_game, m_renderer);
#endif
    }

    GameUI::render();
}

// ── Action handlers ───────────────────────────────────────────────────────

void Application::onRollDice() {
    if (m_game.rollDice()) {
        rebuildHighlights();
    }
}

void Application::onSelectMove(const MoveOption& mo) {
    if (m_game.selectMove(mo)) {
        m_animT = 1.f;
        rebuildHighlights();
    }
}

void Application::onSaveGame() {
    std::string err;
    if (!GameSave::save(m_game, m_saveFile, err))
        std::cerr << "[App] Save failed: " << err << "\n";
    else
        std::cout << "[App] Game saved to " << m_saveFile << "\n";
}

void Application::onLoadGame() {
    std::string err;
    if (!GameSave::load(m_game, m_saveFile, err))
        std::cerr << "[App] Load failed: " << err << "\n";
    else {
        m_inMenu = false;
        rebuildHighlights();
    }
}

void Application::onQuit() { m_running = false; }

void Application::onNewGame() {
    m_inMenu = true;
}

void Application::onTogglePause() { m_paused = !m_paused; }

void Application::rebuildHighlights() {
    m_highlights.clear();
    if (m_game.state() != GameState::Playing ||
        m_game.turnPhase() != TurnPhase::SelectPiece) return;

    const Player& act = m_game.players()[static_cast<size_t>(m_game.activePlayer())];
    if (act.isAI()) return;

    glm::vec4 hlColor{1.f, 1.f, 0.f, 0.4f};

    for (const auto& mo : m_game.currentMoves()) {
        const Piece& pc = act.piece(mo.pieceIndex);

        // Highlight the piece's current cell (source)
        m_highlights.push_back({pc.gridPos(), {0.2f, 1.f, 0.2f, 0.5f}});

        // Highlight destination
        glm::ivec2 dest;
        if (mo.enterBoard) {
            int ei = ENTRY_INDEX_4P[static_cast<int>(act.color())];
            dest = fourPlayerPath()[static_cast<size_t>(ei)];
        } else if (mo.finishes) {
            dest = {7, 7};
        } else if (mo.enterHomeCol) {
            int ci = static_cast<int>(act.color());
            int distToHE = 50;
            int traveled = (pc.pathPos() - ENTRY_INDEX_4P[ci] + MAIN_PATH_4P) % MAIN_PATH_4P;
            int overflow = mo.dieValue - (distToHE - traveled);
            dest = homeColSquare4P(act.color(), overflow > 0 ? overflow : 0);
        } else if (pc.inHomeCol()) {
            int newHC = pc.homeColPos() + mo.dieValue;
            dest = homeColSquare4P(act.color(), std::min(newHC, HOME_COL_LENGTH));
        } else {
            int newPos = (pc.pathPos() + mo.dieValue) % MAIN_PATH_4P;
            dest = fourPlayerPath()[static_cast<size_t>(newPos)];
        }

        glm::vec4 c = mo.capture ? glm::vec4{1.f,0.2f,0.2f,0.5f} :
                      mo.finishes? glm::vec4{0.2f,0.2f,1.f,0.5f} :
                                   hlColor;
        m_highlights.push_back({dest, c});
    }
}

} // namespace Ludo
