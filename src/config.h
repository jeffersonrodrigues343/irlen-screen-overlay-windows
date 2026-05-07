#pragma once

#include <windows.h>
#include <string>

struct CropRect {
    int x;
    int y;
    int width;
    int height;
};

enum class OverlayMode {
    Manual,
    Auto,
};

struct HotkeyBinding {
    UINT modifiers;
    UINT vk;
};

struct AppConfig {
    bool enabled;
    OverlayMode mode;
    BYTE blackAlpha;
    CropRect manualCrop;
    HotkeyBinding toggleOverlay;
    HotkeyBinding switchMode;
    int moveStep;
    int resizeStep;
};

AppConfig LoadConfig(const std::wstring& iniPath);
