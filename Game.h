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
    bool canHold;
    bool gameOver;

    Blocks* currentBlock;
    Blocks* nextBlock;
    Blocks* holdBlock;

    std::chrono::steady_clock::time_point lastDropTime;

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
    std::chrono::steady_clock::time_point lastRepeat[256];

public:
    InputManager();
    void resetState();
    bool isJustPressed(int vk);
    bool isTriggered(int vk, int repeatMs);
};

class Game {
private:
    Renderer renderer;
    InputManager input;
    int highScore;

    Blocks* createRandomBlockById(int id);
    bool canMove(const PlayerState& p, int dx, int dy) const;
    void lockBlock(PlayerState& p);
    int clearLines(PlayerState& p);
    void rotateBlock(PlayerState& p);
    void spawnNextBlock(PlayerState& p);
    void holdCurrentBlock(PlayerState& p);
    int getGhostY(const PlayerState& p) const;
    void addGarbageLines(PlayerState& target, int count);

    void updatePlayerControls(PlayerState& p, PlayerState* opponent,
                              int vkLeft, int vkRight, int vkRotate,
                              int vkSoftDrop, int vkHardDrop, int vkHold);
    void updatePlayerGravity(PlayerState& p, PlayerState* opponent);

    int loadHighScore() const;
    void saveHighScore(int newScore);

    void runSinglePlayer();
    void runTwoPlayers();

public:
    Game();
    void run();
};