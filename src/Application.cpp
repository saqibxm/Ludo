#include "Application.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>
#include <algorithm>
#include <cmath>

namespace Ludo {

static void glfwErrCb(int code, const char* msg) {
    std::cerr << "[GLFW] Error " << code << ": " << msg << "\n";
}

// ── Player-facing yaw: camera positioned "behind" each player's home area ──
float Application::playerFacingYaw(PlayerColor c) {
    // Board layout (overhead):  Red=top-left, Blue=top-right, Yellow=btm-right, Green=btm-left
    // Camera sits at yaw=45 looking from the Yellow (bottom-right) side by default.
    switch (c) {
        case PlayerColor::Red:    return 225.f;  // NW corner
        case PlayerColor::Blue:   return 135.f;  // NE corner
        case PlayerColor::Yellow: return  45.f;  // SE corner (default)
        case PlayerColor::Green:  return 315.f;  // SW corner
        default:                  return  45.f;
    }
}

// ── Constructor / Destructor ───────────────────────────────────────────────

Application::Application() = default;

Application::~Application() {
    if (m_window) {
        GameUI::shutdown();
        glfwDestroyWindow(m_window);
        glfwTerminate();
    }
}

// ── Init ─────────────────────────────────────────────────────────────────

bool Application::init(int width, int height, const std::string& title) {
    glfwSetErrorCallback(glfwErrCb);
    if (!glfwInit()) { std::cerr << "[App] glfwInit failed\n"; return false; }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif
    glfwWindowHint(GLFW_SAMPLES, 4);

    m_window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!m_window) {
        std::cerr << "[App] Failed to create window\n";
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(m_window);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress))) {
        std::cerr << "[App] glad init failed\n";
        return false;
    }
    std::cout << "[App] OpenGL " << glGetString(GL_VERSION)
              << " | " << glGetString(GL_RENDERER) << "\n";

    m_input = std::make_unique<InputManager>(m_window);
    m_input->onResize = [this](int w, int h) { m_renderer.resize(w, h); };

    if (!m_renderer.init(width, height, "assets/shaders")) {
        std::cerr << "[App] Renderer init failed\n";
        return false;
    }

    GameUI::init(m_window);

    // ── Wire game events ──────────────────────────────────────────────────
    m_game.events.onTurnStart = [this](int pi) {
        // Rotate camera to face the active human player
        const auto& players = m_game.players();
        int humanCount = 0;
        for (const auto& p : players) if (!p.isAI()) ++humanCount;

        if (humanCount > 1 && !players[static_cast<size_t>(pi)].isAI()) {
            float yaw = playerFacingYaw(players[static_cast<size_t>(pi)].color());
            m_renderer.camera().setTargetYaw(yaw);
            // Keep current pitch
        }
    };

    m_game.events.onDiceRolled = [](DiceResult) {};

    m_game.events.onPieceMoved = [this](int pi, int pieceIdx,
                                         glm::ivec2 fromGrid, glm::ivec2 toGrid) {
        // Start smooth movement animation
        m_pieceAnim.playerIdx  = pi;
        m_pieceAnim.pieceIdx   = pieceIdx;
        m_pieceAnim.fromWorld  = Renderer::gridToWorld(fromGrid);
        m_pieceAnim.toWorld    = Renderer::gridToWorld(toGrid);
        m_pieceAnim.fromWorld.y = Renderer::PIECE_Y;
        m_pieceAnim.toWorld.y   = Renderer::PIECE_Y;
        m_pieceAnim.progress   = 0.f;
        m_pieceAnim.active     = true;
        rebuildHighlights();
    };

    m_game.events.onCapture   = [](int, int) {};
    m_game.events.onGameOver  = [this]() { /* handled in update */ };

    m_inMenu = true;
    return true;
}

// ── Main loop ─────────────────────────────────────────────────────────────

void Application::run() {
    double prevTime = glfwGetTime();
    while (!glfwWindowShouldClose(m_window) && m_running) {
        double now = glfwGetTime();
        float  dt  = std::min(static_cast<float>(now - prevTime), 0.05f);  // cap at 50 ms to prevent physics instability during pauses
        prevTime   = now;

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

    bool rightDown = ms.buttons[1];

    // Right-mouse drag → orbit
    if (rightDown) {
        cam.orbit(static_cast<float>(ms.dx)  *  0.35f,
                  static_cast<float>(-ms.dy) *  0.35f);
        m_rightReleaseTimer = 0.f;   // reset while held
    } else if (m_rightWasDown) {
        // Just released: start the reset-delay timer
        m_rightReleaseTimer = CAMERA_RESET_DELAY;
    }
    m_rightWasDown = rightDown;

    // After the delay, snap camera back to current player's facing yaw
    if (!rightDown && m_rightReleaseTimer > 0.f) {
        m_rightReleaseTimer -= dt;
        if (m_rightReleaseTimer <= 0.f) {
            m_rightReleaseTimer = 0.f;
            int pi = m_game.activePlayer();
            if (pi >= 0 && pi < static_cast<int>(m_game.players().size())) {
                cam.setTargetYaw(playerFacingYaw(
                    m_game.players()[static_cast<size_t>(pi)].color()));
                cam.setTargetPitch(55.f);
            } else {
                cam.resetView();
            }
        }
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

    if (m_input->isKeyPressed(GLFW_KEY_ESCAPE)) onTogglePause();
    if (m_input->isKeyPressed(GLFW_KEY_F5))     onSaveGame();
    if (m_input->isKeyPressed(GLFW_KEY_F9))     onLoadGame();

    cam.update(dt);
}

// ── Piece picking (ray-cast) ───────────────────────────────────────────────

bool Application::pickPiece(double mx, double my) {
    if (m_game.state() != GameState::Playing ||
        m_game.turnPhase() != TurnPhase::SelectPiece) return false;
    if (m_game.currentMoves().empty()) return false;

    int vpW, vpH;
    glfwGetFramebufferSize(m_window, &vpW, &vpH);

    glm::mat4 invPV = glm::inverse(
        m_renderer.camera().projectionMatrix() * m_renderer.camera().viewMatrix());

    float ndcX = (static_cast<float>(mx) / vpW) * 2.f - 1.f;
    float ndcY = 1.f - (static_cast<float>(my) / vpH) * 2.f;

    glm::vec4 rN = invPV * glm::vec4(ndcX, ndcY, -1.f, 1.f);
    glm::vec4 rF = invPV * glm::vec4(ndcX, ndcY,  1.f, 1.f);
    rN /= rN.w; rF /= rF.w;

    glm::vec3 ro = glm::vec3(rN);
    glm::vec3 rd = glm::normalize(glm::vec3(rF) - ro);

    if (std::abs(rd.y) < 1e-6f) return false;
    float t = -ro.y / rd.y;
    if (t < 0) return false;
    glm::vec3 hit = ro + t * rd;

    constexpr float CS = Renderer::CELL_SIZE;
    int col = static_cast<int>(std::floor(hit.x / CS + 7.5f));
    int row = static_cast<int>(std::floor(hit.z / CS + 7.5f));
    glm::ivec2 cell{row, col};

    const Player& act = m_game.players()[static_cast<size_t>(m_game.activePlayer())];
    for (const auto& mo : m_game.currentMoves()) {
        const Piece& pc = act.piece(mo.pieceIndex);

        glm::ivec2 destCell;
        if (mo.enterBoard) {
            int ei = ENTRY_INDEX_4P[static_cast<int>(act.color())];
            destCell = fourPlayerPath()[static_cast<size_t>(ei)];
        } else if (mo.finishes) {
            destCell = {7, 7};
        } else {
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

    m_elapsedTime += dt;

    // Piece movement animation progress
    if (m_pieceAnim.active) {
        m_pieceAnim.progress += dt * m_animPieceSpeed;
        if (m_pieceAnim.progress >= 1.f) {
            m_pieceAnim.progress = 1.f;
            m_pieceAnim.active   = false;
        }
    }

    // Left-click piece picking (not captured by ImGui)
    static bool prevLMB = false;
    bool curLMB = m_input->isMouseButtonDown(0);
    if (curLMB && !prevLMB && !m_paused && !m_inMenu) {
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
}

// ── Render ────────────────────────────────────────────────────────────────

void Application::render() {
    GameUI::newFrame();

    if (m_inMenu) {
        glClearColor(0.08f, 0.09f, 0.12f, 1.f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        if (m_ui.drawMainMenu(m_pendingConfig)) {
            m_game.newGame(m_pendingConfig);
            m_inMenu = false;
            rebuildHighlights();
        }
    } else {
        m_renderer.render(m_game, m_renderer.camera(), m_highlights,
                          m_elapsedTime, m_pieceAnim);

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
    if (m_game.rollDice()) rebuildHighlights();
}

void Application::onSelectMove(const MoveOption& mo) {
    // onPieceMoved event (fired inside selectMove) sets up m_pieceAnim
    m_game.selectMove(mo);
    rebuildHighlights();
}

void Application::onSaveGame() {
    std::string err;
    if (!GameSave::save(m_game, m_saveFile, err))
        std::cerr << "[App] Save failed: " << err << "\n";
    else
        std::cout << "[App] Saved → " << m_saveFile << "\n";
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

void Application::onQuit()        { m_running = false; }
void Application::onNewGame()     { m_inMenu  = true; }
void Application::onTogglePause() { m_paused  = !m_paused; }

// ── Rebuild highlights from current legal moves ───────────────────────────

void Application::rebuildHighlights() {
    m_highlights.clear();
    if (m_game.state() != GameState::Playing ||
        m_game.turnPhase() != TurnPhase::SelectPiece) return;

    const Player& act = m_game.players()[static_cast<size_t>(m_game.activePlayer())];
    if (act.isAI()) return;

    for (const auto& mo : m_game.currentMoves()) {
        const Piece& pc = act.piece(mo.pieceIndex);

        // Source cell highlight (green)
        m_highlights.push_back({pc.gridPos(), {0.15f, 1.f, 0.15f, 0.55f}});

        // Destination cell
        glm::ivec2 dest;
        if (mo.enterBoard) {
            int ei = ENTRY_INDEX_4P[static_cast<int>(act.color())];
            dest = fourPlayerPath()[static_cast<size_t>(ei)];
        } else if (mo.finishes) {
            dest = {7, 7};
        } else if (mo.enterHomeCol) {
            int ci = static_cast<int>(act.color());
            int traveled = (pc.pathPos() - ENTRY_INDEX_4P[ci] + MAIN_PATH_4P) % MAIN_PATH_4P;
            int overflow = mo.dieValue - (50 - traveled);
            dest = homeColSquare4P(act.color(), overflow > 0 ? overflow : 0);
        } else if (pc.inHomeCol()) {
            int newHC = pc.homeColPos() + mo.dieValue;
            dest = homeColSquare4P(act.color(), std::min(newHC, HOME_COL_LENGTH));
        } else {
            int newPos = (pc.pathPos() + mo.dieValue) % MAIN_PATH_4P;
            dest = fourPlayerPath()[static_cast<size_t>(newPos)];
        }

        glm::vec4 c = mo.capture  ? glm::vec4{1.f, 0.15f, 0.15f, 0.60f} :
                      mo.finishes ? glm::vec4{0.15f, 0.15f, 1.f,  0.60f} :
                                    glm::vec4{1.f,   0.85f, 0.f,  0.55f};
        m_highlights.push_back({dest, c});
    }
}

} // namespace Ludo
