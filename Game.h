#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <chrono>
#include <string>
#include "Block.h"
#include "Renderer.h"

struct PlayerState {
    static const int H = Renderer::BOARD_H;
    static const int W = Renderer::BOARD_W;

    char board[H][W];
    int x;
    int y;
    int dropDelay;
    int score;
    int lines;
    int level;
    int pendingGarbage;
    bool canHold;
    bool gameOver;

    bool isGrounded;
    int lockResets;
    std::chrono::steady_clock::time_point lockTimer;
    std::chrono::steady_clock::time_point lastDropTime;

    Blocks* currentBlock;
    Blocks* nextBlock;
    Blocks* holdBlock;

    PlayerState();
    ~PlayerState();

    PlayerState(const PlayerState&) = delete;
    PlayerState& operator=(const PlayerState&) = delete;

    void initBoard();
    void reset();
};

class InputManager {
private:
    bool prevDown[256];
    bool dasCharged[256];
    std::chrono::steady_clock::time_point lastRepeat[256];

public:
    InputManager();
    void resetState();
    bool isJustPressed(int vk);
    bool isTriggered(int vk, int dasMs, int arrMs);
};

class Game {
private:
    Renderer renderer;
    InputManager input;
    int highScore;

    // Core board, spawn & input timing configuration (SV1 + SV5)
    static const int SPAWN_X = 5;
    static const int SPAWN_Y = 1;
    static const int DEFAULT_DAS_MS = 150;
    static const int DEFAULT_ARR_MS = 45;
    static const int LOCK_DELAY_MS  = 450; // Unified lock delay threshold
    static const int MAX_LOCK_RESETS = 15;

    Blocks* createRandomBlockById(int id);
    bool canMove(const PlayerState& p, int dx, int dy) const;
    void lockBlock(PlayerState& p);
    int clearLines(PlayerState& p);
    void updateSpeedByLevel(PlayerState& p);
    void rotateBlock(PlayerState& p);
    void spawnNextBlock(PlayerState& p);
    void holdCurrentBlock(PlayerState& p);
    int getGhostY(const PlayerState& p) const;
    void addGarbageLines(PlayerState& target, int count);
    void resolvePieceLock(PlayerState& p, PlayerState* opponent);

    void handlePlayerInput(PlayerState& p, PlayerState* opponent,
                           int vkLeft, int vkRight, int vkRotate,
                           int vkSoftDrop, int vkHardDrop, int vkHold);
    void updatePlayerPhysics(PlayerState& p, PlayerState* opponent);

    int loadHighScore() const;
    void saveHighScore(int newScore);

    void runSoloMode();
    void runVersusMode();

public:
    Game();
    void run();
};