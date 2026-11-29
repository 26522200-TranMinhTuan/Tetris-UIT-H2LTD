#pragma once
#include <windows.h>
#include <string>
#include "Block.h"

class Renderer {
public:
    static const int BOARD_H = 25;
    static const int BOARD_W = 14;
    static const int SCREEN_W = 100;
    static const int SCREEN_H = 30;

private:
    HANDLE hConsole;
    CHAR_INFO buffer[SCREEN_H * SCREEN_W];

public:
    Renderer();

    void init();
    void clearBuffer();
    void present();

    void putChar(int x, int y, char ch, WORD attr);
    void putText(int x, int y, const std::string& text, WORD attr);
    void drawBox(int x, int y, int w, int h, WORD attr);

    WORD getColorForType(char type) const;
    void drawMiniBlock(int startX, int startY, const Blocks* blk);

    void drawBoard(
        int offsetX,
        int offsetY,
        const char board[BOARD_H][BOARD_W],
        const Blocks* currentBlock,
        int curX,
        int curY,
        int ghostY,
        const Blocks* nextBlock,
        const Blocks* holdBlock,
        int score,
        int lines,
        int level,
        const std::string& title
    );

    void drawControlsHint(int x, int y, const std::string& hint);
    void drawGameOverBanner(int offsetX, int offsetY, int finalScore);
};