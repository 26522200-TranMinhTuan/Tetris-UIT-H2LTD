#ifndef SOUND_H
#define SOUND_H

#include <windows.h>

// Module phat hieu ung am thanh nhe cho cac su kien game (SV3)
class SoundManager {
private:
    static bool& enabledFlag() {
        static bool enabled = true;
        return enabled;
    }

public:
    static void setEnabled(bool state) { enabledFlag() = state; }
    static bool isEnabled() { return enabledFlag(); }
    static void toggle() { enabledFlag() = !enabledFlag(); }

    static void playLineClear(int lines) {
        if (!enabledFlag() || lines <= 0) return;
        DWORD freq = (lines >= 4) ? 1046 : 784; // Am cao hon khi an Tetris 4 dong
        Beep(freq, 40);
    }

    static void playGameOver() {
        if (!enabledFlag()) return;
        Beep(330, 80);
        Beep(262, 120);
    }
};

#endif