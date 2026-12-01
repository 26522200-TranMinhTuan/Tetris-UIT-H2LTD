#include "Renderer.h"

// Hang so bo cuc khung giao dien Console 96x30 (SV4 - UI/Multiplayer)
namespace LayoutUI {
    static const int SCREEN_W   = 96;
    static const int SCREEN_H   = 30;
    static const int MENU_BOX_X = 16;
    static const int MENU_BOX_Y = 2;
    static const int MENU_BOX_W = 64;
    static const int MENU_BOX_H = 25;
}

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

    SetConsoleTitleA("TETRIS OOP - 1P & 2P PvP Edition");
    clearBuffer();
    present();
}

void Renderer::clearBuffer() {
    for (int i = 0; i < SCREEN_H * SCREEN_W; i++) {
        buffer[i].Char.AsciiChar = ' ';
        buffer[i].Attributes = 7;
    }
}

// Co che Double Buffering: ghi toan bo mang CHAR_INFO len Console trong 1 lan goi WriteConsoleOutputA
// giup loai bo hoan toan hien tuong nhap nhay (flickering) khi ve song song 2 ban co 1v1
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

// Anh xa tung loai khoi Tetromino (I, O, T, S, Z, J, L), Ghost Piece va dong rac sang ma mau Console do tuong phan cao
WORD Renderer::getColorForType(char type) const {
    switch (type) {
        case 'I': return FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;  // Cyan
        case 'O': return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;   // Yellow
        case 'T': return FOREGROUND_RED | FOREGROUND_BLUE | FOREGROUND_INTENSITY;    // Magenta
        case 'S': return FOREGROUND_GREEN | FOREGROUND_INTENSITY;                    // Green
        case 'Z': return FOREGROUND_RED | FOREGROUND_INTENSITY;                      // Red
        case 'J': return FOREGROUND_BLUE | FOREGROUND_INTENSITY;                     // Blue
        case 'L': return FOREGROUND_RED | FOREGROUND_GREEN;                          // Gold
        case 'G': return FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE;        // Garbage
        case '#': return FOREGROUND_INTENSITY;                                       // Border
        default:  return 7;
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
                putText(startX + j * 2, startY + i, "[]", getColorForType(c));
            }
        }
    }
}

void Renderer::drawBoard(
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
    WORD titleColor,
    bool panelOnLeft
) {
    int titleX = boardX + (BOARD_W * 2 - static_cast<int>(title.size())) / 2;
    putText(titleX, offsetY, title, titleColor);

    int boardY = offsetY + 1;

    for (int i = 0; i < BOARD_H; i++) {
        for (int j = 0; j < BOARD_W; j++) {
            char cell = board[i][j];
            int sx = boardX + j * 2;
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
                if (currentBlock->getCell(i, j) != ' ') {
                    int by = ghostY + i;
                    int bx = curX + j;
                    if (by >= 1 && by < BOARD_H - 1 && bx >= 1 && bx < BOARD_W - 1) {
                        putText(boardX + bx * 2, boardY + by, "..", FOREGROUND_INTENSITY);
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
                        putText(boardX + bx * 2, boardY + by, "[]", getColorForType(c));
                    }
                }
            }
        }
    }

    const int panelW = 12;
    int panelX = panelOnLeft ? (boardX - panelW - 1) : (boardX + BOARD_W * 2 + 1);

    drawBox(panelX, boardY, panelW, 7, 7);
    putText(panelX + 3, boardY, " NEXT ", FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    drawMiniBlock(panelX + 2, boardY + 2, nextBlock);

    drawBox(panelX, boardY + 8, panelW, 7, 7);
    putText(panelX + 3, boardY + 8, " HOLD ", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    drawMiniBlock(panelX + 2, boardY + 10, holdBlock);

    drawBox(panelX, boardY + 16, panelW, 9, 7);
    putText(panelX + 2, boardY + 16, " STATS ", FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    putText(panelX + 2, boardY + 18, "SCORE:", 7);
    putText(panelX + 2, boardY + 19, std::to_string(score), FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    putText(panelX + 2, boardY + 21, "LN: " + std::to_string(lines), 7);
    putText(panelX + 2, boardY + 23, "LV: " + std::to_string(level), FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
}

void Renderer::drawVsDivider() {
    WORD barColor = FOREGROUND_INTENSITY;
    WORD boxColor = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    WORD textColor = FOREGROUND_RED | FOREGROUND_INTENSITY;

    for (int y = 2; y <= 26; y++) {
        if (y < 12 || y > 14) {
            putText(47, y, "||", barColor);
        }
    }

    drawBox(45, 12, 6, 3, boxColor);
    putText(46, 13, " VS ", textColor);
}

// Hien thi canh bao so dong rac dang cho (pendingGarbage) tai cot bao dong 1v1
void Renderer::drawGarbageGauge(int x, int bottomY, int garbageCount) {
    if (garbageCount <= 0) return;
    int maxBars = (garbageCount > 20) ? 20 : garbageCount;
    WORD warnColor = FOREGROUND_RED | FOREGROUND_INTENSITY;

    for (int i = 0; i < maxBars; i++) {
        putChar(x, bottomY - i, '!', warnColor);
    }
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
    putText(boxX + 2, boxY + 4, "Press ENTER...", 7);
}

void Renderer::drawMenu(int selectedIndex, int highScore) {
    clearBuffer();

    WORD cyan = FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    WORD yellow = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    WORD green = FOREGROUND_GREEN | FOREGROUND_INTENSITY;

    drawBox(LayoutUI::MENU_BOX_X, LayoutUI::MENU_BOX_Y, LayoutUI::MENU_BOX_W, LayoutUI::MENU_BOX_H, cyan);

    putText(30, 4, " _____ _____ _____ ____  ___ ____  ", yellow);
    putText(30, 5, "|_   _| ____|_   _|  _ \\|_ _/ ___| ", yellow);
    putText(30, 6, "  | | |  _|   | | | |_) || |\\___ \\ ", yellow);
    putText(30, 7, "  | | | |___  | | |  _ < | | ___) |", yellow);
    putText(30, 8, "  |_| |_____| |_| |_| \\_\\___|____/ ", yellow);

    // Ket hop tieu de can giua nhom UIT-Nhom11 (SV4) voi theme mau nhan (SV3)
    putText(27, 10, "=== UIT-Nhom11 | OOP C++ EDITION (25x14) ===", ThemeColor::INFO_HIGHLIGHT);
    putText(36, 12, "1P HIGH SCORE: " + std::to_string(highScore), green);

    const std::string items[3] = {
        "1. SINGLE PLAYER (1P CLASSIC)",
        "2. TWO PLAYERS BATTLE (1v1 PvP)",
        "3. EXIT GAME"
    };

    for (int i = 0; i < 3; i++) {
        int y = 15 + i * 2;
        if (i == selectedIndex) {
            putText(28, y, ">> " + items[i] + " <<", yellow);
        } else {
            putText(31, y, items[i], 7);
        }
    }

    putText(19, 22, "P1: [A/D] Move [W] Rot [S] Soft [SPACE] Hard [C] Hold", FOREGROUND_INTENSITY);
    putText(19, 23, "P2: [</>] Move [^] Rot [v] Soft [ENTER] Hard [M] Hold", FOREGROUND_INTENSITY);
    putText(24, 24, "System: [P] Pause/Resume  |  [ESC] Back to Menu", FOREGROUND_INTENSITY);
    putText(26, 25, "Use [W/S] or [UP/DOWN] + [ENTER] to select", cyan);
}

void Renderer::drawPauseBanner() {
    int bx = 32, by = 11, bw = 32, bh = 7;
    drawBox(bx, by, bw, bh, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    for (int i = 1; i < bh - 1; i++) {
        putText(bx + 1, by + i, std::string(bw - 2, ' '), 7);
    }
    putText(bx + 10, by + 2, "GAME PAUSED", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    putText(bx + 5, by + 4, "[P] Resume   [ESC] Menu", 7);
}

void Renderer::drawResultBanner(const std::string& headline, const std::string& detail1, const std::string& detail2) {
    int bx = 26, by = 10, bw = 44, bh = 9;
    WORD gold = FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    drawBox(bx, by, bw, bh, gold);
    for (int i = 1; i < bh - 1; i++) {
        putText(bx + 1, by + i, std::string(bw - 2, ' '), 7);
    }

    int headX = bx + (bw - static_cast<int>(headline.size())) / 2;
    int d1X = bx + (bw - static_cast<int>(detail1.size())) / 2;
    int d2X = bx + (bw - static_cast<int>(detail2.size())) / 2;

    putText(headX, by + 2, headline, gold);
    putText(d1X, by + 4, detail1, 7);
    putText(d2X, by + 5, detail2, FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    putText(bx + 7, by + 7, "[ENTER] Play Again   [ESC] Menu", FOREGROUND_INTENSITY);
}