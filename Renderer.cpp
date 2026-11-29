#include "Renderer.h"

Renderer::Renderer() {
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    clearBuffer();
}

void Renderer::init() {
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    SMALL_RECT tinyWindow = { 0, 0, 1, 1 };
    SetConsoleWindowInfo(hConsole, TRUE, &tinyWindow);

    COORD bufferSize = { static_cast<SHORT>(SCREEN_W), static_cast<SHORT>(SCREEN_H) };
    SetConsoleScreenBufferSize(hConsole, bufferSize);

    SMALL_RECT windowSize = { 0, 0, static_cast<SHORT>(SCREEN_W - 1), static_cast<SHORT>(SCREEN_H - 1) };
    SetConsoleWindowInfo(hConsole, TRUE, &windowSize);

    SetConsoleTitleA("TETRIS OOP - C++ Console");
    clearBuffer();
    present();
}

void Renderer::clearBuffer() {
    for (int i = 0; i < SCREEN_H * SCREEN_W; i++) {
        buffer[i].Char.AsciiChar = ' ';
        buffer[i].Attributes = 7;
    }
}

void Renderer::present() {
    COORD bufSize = { static_cast<SHORT>(SCREEN_W), static_cast<SHORT>(SCREEN_H) };
    COORD bufCoord = { 0, 0 };
    SMALL_RECT writeRegion = { 0, 0, static_cast<SHORT>(SCREEN_W - 1), static_cast<SHORT>(SCREEN_H - 1) };
    WriteConsoleOutputA(hConsole, buffer, bufSize, bufCoord, &writeRegion);
}

void Renderer::putChar(int x, int y, char ch, WORD attr) {
    if (x < 0 || x >= SCREEN_W || y < 0 || y >= SCREEN_H) return;
    int idx = y * SCREEN_W + x;
    buffer[idx].Char.AsciiChar = ch;
    buffer[idx].Attributes = attr;
}

void Renderer::putText(int x, int y, const std::string& text, WORD attr) {
    for (size_t i = 0; i < text.size(); i++) {
        putChar(x + static_cast<int>(i), y, text[i], attr);
    }
}

void Renderer::drawBox(int x, int y, int w, int h, WORD attr) {
    if (w < 2 || h < 2) return;
    putChar(x, y, '+', attr);
    putChar(x + w - 1, y, '+', attr);
    putChar(x, y + h - 1, '+', attr);
    putChar(x + w - 1, y + h - 1, '+', attr);

    for (int i = 1; i < w - 1; i++) {
        putChar(x + i, y, '-', attr);
        putChar(x + i, y + h - 1, '-', attr);
    }
    for (int j = 1; j < h - 1; j++) {
        putChar(x, y + j, '|', attr);
        putChar(x + w - 1, y + j, '|', attr);
    }
}

WORD Renderer::getColorForType(char type) const {
    switch (type) {
        case 'I': return FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;  // Cyan
        case 'O': return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;   // Yellow
        case 'T': return FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;    // Magenta
        case 'S': return FOREGROUND_GREEN | FOREGROUND_INTENSITY;                    // Green
        case 'Z': return FOREGROUND_RED | FOREGROUND_INTENSITY;                      // Red
        case 'J': return FOREGROUND_BLUE | FOREGROUND_INTENSITY;                     // Blue
        case 'L': return FOREGROUND_RED | FOREGROUND_GREEN;                          // Orange/Gold
        case '#': return FOREGROUND_INTENSITY;                                       // Gray border
        default:  return 7;                                                          // White
    }
}

void Renderer::drawMiniBlock(int startX, int startY, const Blocks* blk) {
    if (!blk) {
        putText(startX + 2, startY + 1, "----", FOREGROUND_INTENSITY);
        return;
    }

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            char c = blk->getCell(i, j);
            if (c != ' ') {
                WORD color = getColorForType(c);
                putText(startX + j * 2, startY + i, "[]", color);
            }
        }
    }
}

void Renderer::drawBoard(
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
) {
    putText(offsetX, offsetY, title, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    int boardY = offsetY + 1;

    for (int i = 0; i < BOARD_H; i++) {
        for (int j = 0; j < BOARD_W; j++) {
            char cell = board[i][j];
            int sx = offsetX + j * 2;
            int sy = boardY + i;

            if (cell == '#') {
                putText(sx, sy, "##", getColorForType('#'));
            } else if (cell != ' ') {
                putText(sx, sy, "[]", getColorForType(cell));
            } else {
                putText(sx, sy, "  ", 7);
            }
        }
    }

    if (currentBlock && ghostY >= curY) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                char c = currentBlock->getCell(i, j);
                if (c != ' ') {
                    int by = ghostY + i;
                    int bx = curX + j;
                    if (by >= 1 && by < BOARD_H - 1 && bx >= 1 && bx < BOARD_W - 1) {
                        putText(offsetX + bx * 2, boardY + by, "..", FOREGROUND_INTENSITY);
                    }
                }
            }
        }
    }

    if (currentBlock) {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                char c = currentBlock->getCell(i, j);
                if (c != ' ') {
                    int by = curY + i;
                    int bx = curX + j;
                    if (by >= 1 && by < BOARD_H - 1 && bx >= 1 && bx < BOARD_W - 1) {
                        putText(offsetX + bx * 2, boardY + by, "[]", getColorForType(c));
                    }
                }
            }
        }
    }

    int panelX = offsetX + BOARD_W * 2 + 2;

    drawBox(panelX, boardY, 14, 7, 7);
    putText(panelX + 4, boardY, " NEXT ", FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    drawMiniBlock(panelX + 3, boardY + 2, nextBlock);

    drawBox(panelX, boardY + 8, 14, 7, 7);
    putText(panelX + 4, boardY + 8, " HOLD ", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    drawMiniBlock(panelX + 3, boardY + 10, holdBlock);

    drawBox(panelX, boardY + 16, 14, 9, 7);
    putText(panelX + 3, boardY + 16, " STATS ", FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    putText(panelX + 2, boardY + 18, "SCORE:", 7);
    putText(panelX + 2, boardY + 19, std::to_string(score), FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    putText(panelX + 2, boardY + 21, "LINES: " + std::to_string(lines), 7);
    putText(panelX + 2, boardY + 23, "LEVEL: " + std::to_string(level), FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
}

void Renderer::drawControlsHint(int x, int y, const std::string& hint) {
    putText(x, y, hint, FOREGROUND_INTENSITY);
}

void Renderer::drawGameOverBanner(int offsetX, int offsetY, int finalScore) {
    int boxX = offsetX + 4;
    int boxY = offsetY + 9;
    drawBox(boxX, boxY, 20, 6, FOREGROUND_RED | FOREGROUND_INTENSITY);
    for (int i = 1; i < 5; i++) {
        putText(boxX + 1, boxY + i, "                  ", 7);
    }
    putText(boxX + 5, boxY + 1, "GAME OVER!", FOREGROUND_RED | FOREGROUND_INTENSITY);
    putText(boxX + 3, boxY + 3, "SCORE: " + std::to_string(finalScore), FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    putText(boxX + 2, boxY + 4, "Press any key...", 7);
}