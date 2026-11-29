#include <iostream>
#include <conio.h>
#include <ctime>
#include <cstdlib>
#include <windows.h>
#include "Block.h"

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
    bool gameOver;

    Blocks* currentBlock;
    Blocks* nextBlock;
    Blocks* holdBlock;

    PlayerState() {
        x = 5;
        y = 1;
        dropDelay = 500;
        score = 0;
        lines = 0;
        gameOver = false;
        initBoard();
        currentBlock = createRandomBlock(rand() % 7);
        nextBlock = createRandomBlock(rand() % 7);
        holdBlock = nullptr;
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

bool canRotate(const PlayerState& p) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (p.currentBlock->getCell(i, j) != ' ') {
                int xt = p.x + j;
                int yt = p.y + i;
                if (xt < 1 || xt >= W - 1 || yt < 1 || yt >= H - 1) return false;
                if (p.board[yt][xt] != ' ') return false;
            }
        }
    }
    return true;
}

bool canMove(const PlayerState& p, int dx, int dy) {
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

void block2Board(PlayerState& p) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (p.currentBlock->getCell(i, j) != ' ') {
                int by = p.y + i;
                int bx = p.x + j;
                if (by >= 1 && by < H - 1 && bx >= 1 && bx < W - 1) {
                    p.board[by][bx] = p.currentBlock->getCell(i, j);
                }
            }
        }
    }
}

void boardDelBlock(PlayerState& p) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (p.currentBlock->getCell(i, j) != ' ') {
                int by = p.y + i;
                int bx = p.x + j;
                if (by >= 1 && by < H - 1 && bx >= 1 && bx < W - 1) {
                    p.board[by][bx] = ' ';
                }
            }
        }
    }
}

void draw(const PlayerState& p) {
    system("cls");
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            if (p.board[i][j] == '#') cout << "##";
            else if (p.board[i][j] != ' ') cout << "[]";
            else cout << "  ";
        }
        if (i == 2) cout << "   SCORE: " << p.score;
        if (i == 4) cout << "   LINES: " << p.lines;
        if (i == 6 && p.nextBlock) cout << "   NEXT : " << p.nextBlock->getType();
        if (i == 8) cout << "   SPEED: " << p.dropDelay << "ms";
        cout << endl;
    }
}

void removeLine(PlayerState& p) {
    int i, j;
    for (i = H - 2; i > 0; i--) {
        for (j = 1; j < W - 1; j++) {
            if (p.board[i][j] == ' ') break;
        }
        if (j == W - 1) {
            p.score += 100;
            p.lines++;
            p.dropDelay -= 50;
            if (p.dropDelay < 100) p.dropDelay = 100;

            for (int ii = i; ii > 1; ii--) {
                for (int jj = 1; jj < W - 1; jj++) {
                    p.board[ii][jj] = p.board[ii - 1][jj];
                }
            }
            for (int jj = 1; jj < W - 1; jj++) {
                p.board[1][jj] = ' ';
            }
            i++;
            draw(p);
            Sleep(200);
        }
    }
}

void rotateBlock(PlayerState& p) {
    char backup[4][4];
    p.currentBlock->getShape(backup);

    p.currentBlock->rotate();

    if (!canRotate(p)) {
        p.currentBlock->setShape(backup);
    }
}

void spawnNextBlock(PlayerState& p) {
    delete p.currentBlock;
    p.currentBlock = p.nextBlock;
    p.nextBlock = createRandomBlock(rand() % 7);
    p.x = 5;
    p.y = 1;

    if (!canMove(p, 0, 0)) {
        p.gameOver = true;
    }
}

int main() {
    srand(static_cast<unsigned int>(time(0)));
    PlayerState p;

    while (!p.gameOver) {
        boardDelBlock(p);

        if (_kbhit()) {
            char c = _getch();
            if (c == 'w') rotateBlock(p);
            if (c == 'a' && canMove(p, -1, 0)) p.x--;
            if (c == 'd' && canMove(p, 1, 0)) p.x++;
            if ((c == 'x' || c == 's') && canMove(p, 0, 1)) p.y++;
            if (c == 'q') break;
        }

        if (canMove(p, 0, 1)) {
            p.y++;
        } else {
            block2Board(p);
            removeLine(p);
            spawnNextBlock(p);
            if (p.gameOver) {
                block2Board(p);
                draw(p);
                cout << "GAME OVER! Final Score: " << p.score << endl;
                break;
            }
        }

        block2Board(p);
        draw(p);
        Sleep(p.dropDelay);
    }

    return 0;
}