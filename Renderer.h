#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <string>
#include "Block.h"

// Bang mau Console chuan hoa cho giao dien & khoi gach (SV3 - Sound/Theme)
namespace ThemeColor {
    static const WORD BORDER_DEFAULT = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;
    static const WORD TITLE_ACCENT   = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    static const WORD GHOST_PIECE    = FOREGROUND_INTENSITY;
    static const WORD GARBAGE_BLOCK  = FOREGROUND_RED | FOREGROUND_INTENSITY;
    static const WORD INFO_HIGHLIGHT = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
}

class Renderer {
public:
    static const int BOARD_H = 25;
    static const int BOARD_W = 14;
    static const int SCREEN_W = 96;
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
        int boardX,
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
        const std::string& title,
        WORD titleColor = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY,
        bool panelOnLeft = false
    );

    void drawVsDivider();
    void drawGarbageGauge(int x, int bottomY, int garbageCount);
    void drawControlsHint(int x, int y, const std::string& hint);
    void drawGameOverBanner(int offsetX, int offsetY, int finalScore);
    void drawMenu(int selectedIndex, int highScore);
    void drawPauseBanner();
    void drawResultBanner(const std::string& headline, const std::string& detail1, const std::string& detail2);
};