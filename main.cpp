#include <iostream>
#include <conio.h>
#include <ctime>
#include <cstdlib>
#include "Block.h"

using namespace std;

#define H 20
#define W 15

char board[H][W] = {};
int x, y;
int dropDelay = 500;
Blocks* currentBlock = nullptr;

bool canRotate(const Blocks* blk) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (blk->getCell(i, j) != ' ') {
                int xt = x + j, yt = y + i;
                if (xt < 1 || xt >= W - 1 || yt < 1 || yt >= H - 1) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}

bool canMove(int dx, int dy) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock->getCell(i, j) != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W - 1 || yt >= H - 1) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}

void block2Board() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock->getCell(i, j) != ' ')
                board[y + i][x + j] = currentBlock->getCell(i, j);
}

void boardDelBlock() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (currentBlock->getCell(i, j) != ' ')
                board[y + i][x + j] = ' ';
}

void initBoard() {
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (i == 0 || i == H - 1 || j == 0 || j == W - 1) board[i][j] = '#';
            else board[i][j] = ' ';
}

void draw() {
    system("cls");
    for (int i = 0; i < H; i++, cout << endl) {
        for (int j = 0; j < W; j++) {
            if (board[i][j] == '#') cout << "##";
            else if (board[i][j] != ' ') cout << "[]";
            else cout << "  ";
        }
    }
}

void removeLine() {
    int i, j;
    for (i = H - 2; i > 0; i--) {
        for (j = 1; j < W - 1; j++)
            if (board[i][j] == ' ') break;
        if (j == W - 1) {
            dropDelay -= 50;
            if (dropDelay < 100) dropDelay = 100;
            for (int ii = i; ii > 1; ii--)
                for (int jj = 1; jj < W - 1; jj++)
                    board[ii][jj] = board[ii - 1][jj];
            for (int jj = 1; jj < W - 1; jj++)
                board[1][jj] = ' ';
            i++;
            draw();
            _sleep(200);
        }
    }
}

void rotateBlock() {
    char backup[4][4];
    currentBlock->getShape(backup);

    currentBlock->rotate();

    if (!canRotate(currentBlock)) {
        currentBlock->setShape(backup);
    }
}

int main() {
    srand(time(0));
    x = 5;
    y = 1;
    currentBlock = createRandomBlock();
    initBoard();

    while (1) {
        boardDelBlock();
        if (kbhit()) {
            char c = getch();
            if (c == 'w') rotateBlock();
            if (c == 'a' && canMove(-1, 0)) x--;
            if (c == 'd' && canMove(1, 0)) x++;
            if (c == 'x' && canMove(0, 1)) y++;
            if (c == 'q') break;
        }
        if (canMove(0, 1)) y++;
        else {
            block2Board();
            removeLine();
            delete currentBlock;
            x = 5;
            y = 1;
            currentBlock = createRandomBlock();
            if (!canMove(0, 0)) {
                block2Board();
                draw();
                cout << "GAME OVER!" << endl;
                break;
            }
        }
        block2Board();
        draw();
        _sleep(dropDelay);
    }

    delete currentBlock;
    return 0;
}