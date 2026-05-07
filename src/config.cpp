#include "config.h"

#include <algorithm>

namespace {

int ReadInt(const std::wstring& path, const wchar_t* section, const wchar_t* key, int fallback) {
    return GetPrivateProfileIntW(section, key, fallback, path.c_str());
}

std::wstring ReadString(const std::wstring& path, const wchar_t* section, const wchar_t* key, const wchar_t* fallback) {
    wchar_t buffer[128]{};
    GetPrivateProfileStringW(section, key, fallback, buffer, static_cast<DWORD>(std::size(buffer)), path.c_str());
    return std::wstring(buffer);
}

OverlayMode ParseMode(const std::wstring& value) {
    if (value == L"auto") {
        return OverlayMode::Auto;
    }
    return OverlayMode::Manual;
}

} // namespace

AppConfig LoadConfig(const std::wstring& iniPath) {
    AppConfig cfg{};

    cfg.enabled = ReadInt(iniPath, L"overlay", L"enabled", 1) != 0;
    cfg.mode = ParseMode(ReadString(iniPath, L"overlay", L"mode", L"manual"));
    cfg.blackAlpha = static_cast<BYTE>(std::clamp(ReadInt(iniPath, L"overlay", L"black_alpha", 255), 0, 255));

    cfg.manualCrop.x = ReadInt(iniPath, L"crop", L"x", 180);
    cfg.manualCrop.y = ReadInt(iniPath, L"crop", L"y", 120);
    cfg.manualCrop.width = std::max(200, ReadInt(iniPath, L"crop", L"width", 1500));
    cfg.manualCrop.height = std::max(120, ReadInt(iniPath, L"crop", L"height", 860));

    cfg.toggleOverlay.modifiers = static_cast<UINT>(ReadInt(iniPath, L"hotkeys", L"toggle_overlay_mod", MOD_CONTROL | MOD_ALT));
    cfg.toggleOverlay.vk = static_cast<UINT>(ReadInt(iniPath, L"hotkeys", L"toggle_overlay_vk", 'O'));

    cfg.switchMode.modifiers = static_cast<UINT>(ReadInt(iniPath, L"hotkeys", L"switch_mode_mod", MOD_CONTROL | MOD_ALT));
    cfg.switchMode.vk = static_cast<UINT>(ReadInt(iniPath, L"hotkeys", L"switch_mode_vk", 'M'));

    cfg.moveStep = std::max(1, ReadInt(iniPath, L"hotkeys", L"move_step", 20));
    cfg.resizeStep = std::max(1, ReadInt(iniPath, L"hotkeys", L"resize_step", 20));

    return cfg;
}
