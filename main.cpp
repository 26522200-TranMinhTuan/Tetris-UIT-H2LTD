#include <iostream>
#include <algorithm>
#include <chrono>
#include <conio.h>
#include <ctime>
#include <cstdlib>
#include <windows.h>

#include "Block.h"
#include "Renderer.h"

using namespace std;

#define H 25
#define W 14

Blocks* createRandomBlock(int id) {
    return createBlockById((id % 7 + 7) % 7);
}

struct PlayerState {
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

    chrono::steady_clock::time_point lastDropTime;

    PlayerState() {
        x = 5;
        y = 1;
        dropDelay = 500;
        score = 0;
        lines = 0;
        level = 1;
        canHold = true;
        gameOver = false;
        initBoard();
        currentBlock = createRandomBlock(rand() % 7);
        nextBlock = createRandomBlock(rand() % 7);
        holdBlock = nullptr;
        lastDropTime = chrono::steady_clock::now();
    }

    ~PlayerState() {
        delete currentBlock;
        delete nextBlock;
        delete holdBlock;
    }

    void initBoard() {
        for (int i = 0; i < H; i++) {
            for (int j = 0; j < W; j++) {
                if (i == 0 || i == H - 1 || j == 0 || j == W - 1)
                    board[i][j] = '#';
                else
                    board[i][j] = ' ';
            }
        }
    }
};

bool canMove(const PlayerState& p, int dx, int dy) {
    if (!p.currentBlock) return false;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (p.currentBlock->getCell(i, j) != ' ') {
                int xt = p.x + j + dx;
                int yt = p.y + i + dy;
                if (xt < 1 || xt >= W - 1 || yt < 1 || yt >= H - 1) return false;
                if (p.board[yt][xt] != ' ') return false;
            }
        }
    }
    return true;
}

bool canRotate(const PlayerState& p) {
    return canMove(p, 0, 0);
}

void block2Board(PlayerState& p) {
    if (!p.currentBlock) return;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            char c = p.currentBlock->getCell(i, j);
            if (c != ' ') {
                int by = p.y + i;
                int bx = p.x + j;
                if (by >= 1 && by < H - 1 && bx >= 1 && bx < W - 1) {
                    p.board[by][bx] = c;
                }
            }
        }
    }
}

int removeLine(PlayerState& p) {
    int cleared = 0;
    for (int i = H - 2; i > 0; i--) {
        bool full = true;
        for (int j = 1; j < W - 1; j++) {
            if (p.board[i][j] == ' ') {
                full = false;
                break;
            }
        }
        if (full) {
            cleared++;
            for (int ii = i; ii > 1; ii--) {
                for (int jj = 1; jj < W - 1; jj++) {
                    p.board[ii][jj] = p.board[ii - 1][jj];
                }
            }
            for (int jj = 1; jj < W - 1; jj++) {
                p.board[1][jj] = ' ';
            }
            i++;
        }
    }

    if (cleared > 0) {
        int scoreTable[5] = { 0, 100, 300, 500, 800 };
        p.score += scoreTable[min(cleared, 4)] * p.level;
        p.lines += cleared;
        p.level = 1 + p.lines / 5;
        p.dropDelay = max(100, 500 - (p.level - 1) * 45);
    }
    return cleared;
}

void rotateBlock(PlayerState& p) {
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

void spawnNextBlock(PlayerState& p) {
    delete p.currentBlock;
    p.currentBlock = p.nextBlock;
    p.nextBlock = createRandomBlock(rand() % 7);
    p.x = 5;
    p.y = 1;
    p.canHold = true;

    if (!canMove(p, 0, 0)) {
        p.gameOver = true;
    }
}

void holdCurrentBlock(PlayerState& p) {
    if (!p.canHold || !p.currentBlock) return;
    p.canHold = false;
    p.currentBlock->resetOrientation();

    if (p.holdBlock == nullptr) {
        p.holdBlock = p.currentBlock;
        p.currentBlock = p.nextBlock;
        p.nextBlock = createRandomBlock(rand() % 7);
    } else {
        swap(p.currentBlock, p.holdBlock);
    }

    p.x = 5;
    p.y = 1;
    if (!canMove(p, 0, 0)) {
        p.gameOver = true;
    }
}

int getGhostY(const PlayerState& p) {
    int ghostY = p.y;
    while (canMove(p, 0, ghostY - p.y + 1)) {
        ghostY++;
    }
    return ghostY;
}

int main() {
    srand(static_cast<unsigned int>(time(0)));

    Renderer renderer;
    renderer.init();

    PlayerState p;

    while (!p.gameOver) {
        if (_kbhit()) {
            char c = static_cast<char>(tolower(_getch()));
            if (c == 'a' && canMove(p, -1, 0)) {
                p.x--;
            } else if (c == 'd' && canMove(p, 1, 0)) {
                p.x++;
            } else if ((c == 's' || c == 'x') && canMove(p, 0, 1)) {
                p.y++;
                p.score += 1;
            } else if (c == 'w') {
                rotateBlock(p);
            } else if (c == 'c') {
                holdCurrentBlock(p);
            } else if (c == ' ') {
                while (canMove(p, 0, 1)) {
                    p.y++;
                    p.score += 2;
                }
                block2Board(p);
                removeLine(p);
                spawnNextBlock(p);
                p.lastDropTime = chrono::steady_clock::now();
            } else if (c == 'q') {
                break;
            }
        }

        auto now = chrono::steady_clock::now();
        auto elapsed = chrono::duration_cast<chrono::milliseconds>(now - p.lastDropTime).count();
        if (elapsed >= p.dropDelay) {
            if (canMove(p, 0, 1)) {
                p.y++;
            } else {
                block2Board(p);
                removeLine(p);
                spawnNextBlock(p);
            }
            p.lastDropTime = now;
        }

        renderer.clearBuffer();
        renderer.drawBoard(
            2, 1,
            p.board,
            p.currentBlock,
            p.x, p.y,
            getGhostY(p),
            p.nextBlock,
            p.holdBlock,
            p.score, p.lines, p.level,
            "=== TETRIS - PLAYER 1 ==="
        );
        renderer.drawControlsHint(2, 28, "[A/D] Move  [W] Rotate  [S/X] Soft Drop  [SPACE] Hard Drop  [C] Hold  [Q] Quit");
        renderer.present();

        Sleep(16); 
    }

    if (p.gameOver) {
        renderer.drawGameOverBanner(2, 1, p.score);
        renderer.present();
        _getch();
    }

    return 0;
}