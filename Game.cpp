#include "Game.h"
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <fstream>

// ==================== PlayerState ====================

PlayerState::PlayerState()
    : x(5), y(1), dropDelay(500), score(0), lines(0), level(1),
      canHold(true), gameOver(false),
      currentBlock(nullptr), nextBlock(nullptr), holdBlock(nullptr) {
    initBoard();
}

PlayerState::~PlayerState() {
    delete currentBlock;
    delete nextBlock;
    delete holdBlock;
}

void PlayerState::initBoard() {
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (i == 0 || i == H - 1 || j == 0 || j == W - 1)
                board[i][j] = '#';
            else
                board[i][j] = ' ';
        }
    }
}

void PlayerState::reset() {
    delete currentBlock;
    delete nextBlock;
    delete holdBlock;

    x = 5;
    y = 1;
    dropDelay = 500;
    score = 0;
    lines = 0;
    level = 1;
    canHold = true;
    gameOver = false;

    initBoard();
    currentBlock = createBlockById(std::rand() % 7);
    nextBlock = createBlockById(std::rand() % 7);
    holdBlock = nullptr;
    lastDropTime = std::chrono::steady_clock::now();
}

// ==================== InputManager ====================

InputManager::InputManager() {
    resetState();
}

void InputManager::resetState() {
    auto now = std::chrono::steady_clock::now();
    for (int i = 0; i < 256; i++) {
        prevDown[i] = (GetAsyncKeyState(i) & 0x8000) != 0;
        lastRepeat[i] = now;
    }
}

bool InputManager::isJustPressed(int vk) {
    bool down = (GetAsyncKeyState(vk) & 0x8000) != 0;
    bool triggered = down && !prevDown[vk];
    prevDown[vk] = down;
    return triggered;
}

bool InputManager::isTriggered(int vk, int repeatMs) {
    bool down = (GetAsyncKeyState(vk) & 0x8000) != 0;
    auto now = std::chrono::steady_clock::now();

    if (down && !prevDown[vk]) {
        prevDown[vk] = true;
        lastRepeat[vk] = now;
        return true;
    }
    if (down && prevDown[vk]) {
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastRepeat[vk]).count();
        if (elapsed >= repeatMs) {
            lastRepeat[vk] = now;
            return true;
        }
    } else {
        prevDown[vk] = false;
    }
    return false;
}

// ==================== Game ====================

Game::Game() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    highScore = loadHighScore();
}

Blocks* Game::createRandomBlockById(int id) {
    return createBlockById((id % 7 + 7) % 7);
}

int Game::loadHighScore() const {
    std::ifstream in("highscore.txt");
    int hs = 0;
    if (in.is_open()) {
        in >> hs;
    }
    return hs;
}

void Game::saveHighScore(int newScore) {
    if (newScore > highScore) {
        highScore = newScore;
        std::ofstream out("highscore.txt");
        if (out.is_open()) {
            out << highScore;
        }
    }
}

bool Game::canMove(const PlayerState& p, int dx, int dy) const {
    if (!p.currentBlock) return false;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (p.currentBlock->getCell(i, j) != ' ') {
                int xt = p.x + j + dx;
                int yt = p.y + i + dy;
                if (xt < 1 || xt >= PlayerState::W - 1 || yt < 1 || yt >= PlayerState::H - 1)
                    return false;
                if (p.board[yt][xt] != ' ')
                    return false;
            }
        }
    }
    return true;
}

void Game::lockBlock(PlayerState& p) {
    if (!p.currentBlock) return;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            char c = p.currentBlock->getCell(i, j);
            if (c != ' ') {
                int by = p.y + i;
                int bx = p.x + j;
                if (by >= 1 && by < PlayerState::H - 1 && bx >= 1 && bx < PlayerState::W - 1) {
                    p.board[by][bx] = c;
                }
            }
        }
    }
}

int Game::clearLines(PlayerState& p) {
    int cleared = 0;
    for (int i = PlayerState::H - 2; i > 0; i--) {
        bool full = true;
        for (int j = 1; j < PlayerState::W - 1; j++) {
            if (p.board[i][j] == ' ') {
                full = false;
                break;
            }
        }
        if (full) {
            cleared++;
            for (int ii = i; ii > 1; ii--) {
                for (int jj = 1; jj < PlayerState::W - 1; jj++) {
                    p.board[ii][jj] = p.board[ii - 1][jj];
                }
            }
            for (int jj = 1; jj < PlayerState::W - 1; jj++) {
                p.board[1][jj] = ' ';
            }
            i++;
        }
    }

    if (cleared > 0) {
        int scoreTable[5] = { 0, 100, 300, 500, 800 };
        p.score += scoreTable[std::min(cleared, 4)] * p.level;
        p.lines += cleared;
        p.level = 1 + p.lines / 5;
        p.dropDelay = std::max(100, 500 - (p.level - 1) * 45);
    }
    return cleared;
}

void Game::rotateBlock(PlayerState& p) {
    if (!p.currentBlock) return;
    char backup[4][4];
    p.currentBlock->getShape(backup);

    p.currentBlock->rotate();

    int kicks[3] = { 0, -1, 1 };
    for (int k : kicks) {
        if (canMove(p, k, 0)) {
            p.x += k;
            return;
        }
    }
    p.currentBlock->setShape(backup);
}

void Game::spawnNextBlock(PlayerState& p) {
    delete p.currentBlock;
    p.currentBlock = p.nextBlock;
    p.nextBlock = createRandomBlockById(std::rand() % 7);
    p.x = 5;
    p.y = 1;
    p.canHold = true;

    if (!canMove(p, 0, 0)) {
        p.gameOver = true;
    }
}

void Game::holdCurrentBlock(PlayerState& p) {
    if (!p.canHold || !p.currentBlock) return;
    p.canHold = false;
    p.currentBlock->resetOrientation();

    if (p.holdBlock == nullptr) {
        p.holdBlock = p.currentBlock;
        p.currentBlock = p.nextBlock;
        p.nextBlock = createRandomBlockById(std::rand() % 7);
    } else {
        std::swap(p.currentBlock, p.holdBlock);
    }

    p.x = 5;
    p.y = 1;
    if (!canMove(p, 0, 0)) {
        p.gameOver = true;
    }
}

int Game::getGhostY(const PlayerState& p) const {
    int ghostY = p.y;
    while (canMove(p, 0, ghostY - p.y + 1)) {
        ghostY++;
    }
    return ghostY;
}

void Game::addGarbageLines(PlayerState& target, int count) {
    if (count <= 0 || target.gameOver) return;

    int hole = 1 + (std::rand() % (PlayerState::W - 2));

    for (int k = 0; k < count; k++) {
        for (int j = 1; j < PlayerState::W - 1; j++) {
            if (target.board[1][j] != ' ') {
                target.gameOver = true;
                return;
            }
        }

        for (int i = 1; i < PlayerState::H - 2; i++) {
            for (int j = 1; j < PlayerState::W - 1; j++) {
                target.board[i][j] = target.board[i + 1][j];
            }
        }

        for (int j = 1; j < PlayerState::W - 1; j++) {
            target.board[PlayerState::H - 2][j] = (j == hole) ? ' ' : 'G';
        }

        if (!canMove(target, 0, 0)) {
            if (target.y > 1) {
                target.y--;
            }
            if (!canMove(target, 0, 0)) {
                target.gameOver = true;
                return;
            }
        }
    }
}

void Game::updatePlayerControls(PlayerState& p, PlayerState* opponent,
                                int vkLeft, int vkRight, int vkRotate,
                                int vkSoftDrop, int vkHardDrop, int vkHold) {
    if (p.gameOver) return;

    if (input.isTriggered(vkLeft, 100) && canMove(p, -1, 0)) {
        p.x--;
    }
    if (input.isTriggered(vkRight, 100) && canMove(p, 1, 0)) {
        p.x++;
    }
    if (input.isJustPressed(vkRotate)) {
        rotateBlock(p);
    }
    if (input.isTriggered(vkSoftDrop, 55) && canMove(p, 0, 1)) {
        p.y++;
        p.score += 1;
    }
    if (input.isJustPressed(vkHold)) {
        holdCurrentBlock(p);
    }
    if (input.isJustPressed(vkHardDrop)) {
        while (canMove(p, 0, 1)) {
            p.y++;
            p.score += 2;
        }
        lockBlock(p);
        int cleared = clearLines(p);
        if (opponent && cleared >= 2) {
            int garbage = (cleared == 4) ? 4 : (cleared - 1);
            addGarbageLines(*opponent, garbage);
        }
        spawnNextBlock(p);
        p.lastDropTime = std::chrono::steady_clock::now();
    }
}

void Game::updatePlayerGravity(PlayerState& p, PlayerState* opponent) {
    if (p.gameOver) return;

    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - p.lastDropTime).count();

    if (elapsed >= p.dropDelay) {
        if (canMove(p, 0, 1)) {
            p.y++;
        } else {
            lockBlock(p);
            int cleared = clearLines(p);
            if (opponent && cleared >= 2) {
                int garbage = (cleared == 4) ? 4 : (cleared - 1);
                addGarbageLines(*opponent, garbage);
            }
            spawnNextBlock(p);
        }
        p.lastDropTime = now;
    }
}

void Game::runSinglePlayer() {
    while (true) {
        PlayerState p;
        p.reset();
        bool paused = false;
        bool backToMenu = false;
        input.resetState();

        while (!p.gameOver && !backToMenu) {
            if (input.isJustPressed(VK_ESCAPE)) {
                backToMenu = true;
                break;
            }
            if (input.isJustPressed('P')) {
                paused = !paused;
                p.lastDropTime = std::chrono::steady_clock::now();
            }

            if (!paused) {
                updatePlayerControls(p, nullptr, 'A', 'D', 'W', 'S', VK_SPACE, 'C');
                updatePlayerGravity(p, nullptr);
            }

            renderer.clearBuffer();
            renderer.drawBoard(
                27, 1,
                p.board,
                p.currentBlock,
                p.x, p.y,
                getGhostY(p),
                p.nextBlock,
                p.holdBlock,
                p.score, p.lines, p.level,
                "TETRIS 1P | BEST: " + std::to_string(highScore),
                FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY,
                false
            );
            renderer.drawControlsHint(10, 28, "[A/D] Move  [W] Rotate  [S] Soft  [SPACE] Hard  [C] Hold  [P] Pause  [ESC] Menu");

            if (paused) {
                renderer.drawPauseBanner();
            }
            renderer.present();
            Sleep(16);
        }

        if (backToMenu) return;

        bool isNewRecord = (p.score > highScore);
        saveHighScore(p.score);

        renderer.drawResultBanner(
            isNewRecord ? "NEW HIGH SCORE!" : "GAME OVER!",
            "FINAL SCORE: " + std::to_string(p.score) + "  |  LINES: " + std::to_string(p.lines),
            "BEST RECORD: " + std::to_string(highScore)
        );
        renderer.present();

        input.resetState();
        while (true) {
            if (input.isJustPressed(VK_RETURN)) break;      // Chơi lại
            if (input.isJustPressed(VK_ESCAPE)) return;     // Về menu
            Sleep(16);
        }
    }
}

void Game::runTwoPlayers() {
    while (true) {
        PlayerState p1, p2;
        p1.reset();
        p2.reset();
        bool paused = false;
        bool backToMenu = false;
        input.resetState();

        while (!p1.gameOver && !p2.gameOver && !backToMenu) {
            if (input.isJustPressed(VK_ESCAPE)) {
                backToMenu = true;
                break;
            }
            if (input.isJustPressed('P')) {
                paused = !paused;
                auto now = std::chrono::steady_clock::now();
                p1.lastDropTime = now;
                p2.lastDropTime = now;
            }

            if (!paused) {
                updatePlayerControls(p1, &p2, 'A', 'D', 'W', 'S', VK_SPACE, 'C');
                updatePlayerControls(p2, &p1, VK_LEFT, VK_RIGHT, VK_UP, VK_DOWN, VK_RETURN, 'M');

                updatePlayerGravity(p1, &p2);
                updatePlayerGravity(p2, &p1);
            }

            renderer.clearBuffer();

            renderer.putText(35, 0, "=== TETRIS 1v1 BATTLE ===", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

            renderer.drawBoard(
                15, 1,
                p1.board,
                p1.currentBlock,
                p1.x, p1.y,
                getGhostY(p1),
                p1.nextBlock,
                p1.holdBlock,
                p1.score, p1.lines, p1.level,
                "PLAYER 1 (WASD)",
                FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY,
                true
            );

            renderer.drawVsDivider();

            renderer.drawBoard(
                53, 1,
                p2.board,
                p2.currentBlock,
                p2.x, p2.y,
                getGhostY(p2),
                p2.nextBlock,
                p2.holdBlock,
                p2.score, p2.lines, p2.level,
                "PLAYER 2 (ARROWS)",
                FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY,
                false
            );

            renderer.drawControlsHint(2, 28, "P1: [A/D] Move  [W] Rotate  [S] Soft  [SPACE] Hard  [C] Hold");
            renderer.drawControlsHint(73, 28, "[P] Pause  [ESC] Menu");
            renderer.drawControlsHint(2, 29, "P2: [</>] Move  [^] Rotate  [v] Soft  [ENTER] Hard  [M] Hold");
            renderer.drawControlsHint(74, 29, "2+ Lines -> Garbage!");

            if (paused) {
                renderer.drawPauseBanner();
            }
            renderer.present();
            Sleep(16);
        }

        if (backToMenu) return;

        std::string winnerText;
        if (p1.gameOver && p2.gameOver) {
            winnerText = "DRAW MATCH!";
        } else if (p1.gameOver) {
            winnerText = "PLAYER 2 WINS!";
        } else {
            winnerText = "PLAYER 1 WINS!";
        }

        renderer.drawResultBanner(
            winnerText,
            "P1 SCORE: " + std::to_string(p1.score) + "   vs   P2 SCORE: " + std::to_string(p2.score),
            "Clear 2+ lines to send garbage!"
        );
        renderer.present();

        input.resetState();
        while (true) {
            if (input.isJustPressed(VK_RETURN)) break;      // Đấu ván mới
            if (input.isJustPressed(VK_ESCAPE)) return;     // Về menu
            Sleep(16);
        }
    }
}

void Game::run() {
    renderer.init();
    int selected = 0;
    input.resetState();

    while (true) {
        if (input.isJustPressed('W') || input.isJustPressed(VK_UP)) {
            selected = (selected + 2) % 3;
        }
        if (input.isJustPressed('S') || input.isJustPressed(VK_DOWN)) {
            selected = (selected + 1) % 3;
        }
        if (input.isJustPressed(VK_RETURN) || input.isJustPressed(VK_SPACE)) {
            if (selected == 0) {
                runSinglePlayer();
                input.resetState();
            } else if (selected == 1) {
                runTwoPlayers();
                input.resetState();
            } else {
                break;
            }
        }
        if (input.isJustPressed(VK_ESCAPE)) {
            break;
        }

        renderer.drawMenu(selected, highScore);
        renderer.present();
        Sleep(16);
    }
}