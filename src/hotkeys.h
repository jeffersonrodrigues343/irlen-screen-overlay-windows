#pragma once

#include <windows.h>

#include "config.h"

enum HotkeyId {
    HK_TOGGLE_OVERLAY = 1,
    HK_SWITCH_MODE,
    HK_MOVE_LEFT,
    HK_MOVE_RIGHT,
    HK_MOVE_UP,
    HK_MOVE_DOWN,
    HK_RESIZE_W_DEC,
    HK_RESIZE_W_INC,
    HK_RESIZE_H_DEC,
    HK_RESIZE_H_INC,
};

bool RegisterAppHotkeys(HWND hwnd, const AppConfig& cfg);
void UnregisterAppHotkeys(HWND hwnd);
