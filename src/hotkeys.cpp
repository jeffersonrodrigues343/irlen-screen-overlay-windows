#include "hotkeys.h"

namespace {

bool RegisterOne(HWND hwnd, int id, UINT mod, UINT vk) {
    return RegisterHotKey(hwnd, id, mod | MOD_NOREPEAT, vk) == TRUE;
}

} // namespace

bool RegisterAppHotkeys(HWND hwnd, const AppConfig& cfg) {
    bool ok = true;

    ok = ok && RegisterOne(hwnd, HK_TOGGLE_OVERLAY, cfg.toggleOverlay.modifiers, cfg.toggleOverlay.vk);
    ok = ok && RegisterOne(hwnd, HK_SWITCH_MODE, cfg.switchMode.modifiers, cfg.switchMode.vk);

    const UINT adjustMod = MOD_CONTROL | MOD_ALT | MOD_SHIFT;
    ok = ok && RegisterOne(hwnd, HK_MOVE_LEFT, adjustMod, VK_LEFT);
    ok = ok && RegisterOne(hwnd, HK_MOVE_RIGHT, adjustMod, VK_RIGHT);
    ok = ok && RegisterOne(hwnd, HK_MOVE_UP, adjustMod, VK_UP);
    ok = ok && RegisterOne(hwnd, HK_MOVE_DOWN, adjustMod, VK_DOWN);

    ok = ok && RegisterOne(hwnd, HK_RESIZE_W_DEC, adjustMod, 'J');
    ok = ok && RegisterOne(hwnd, HK_RESIZE_W_INC, adjustMod, 'L');
    ok = ok && RegisterOne(hwnd, HK_RESIZE_H_DEC, adjustMod, 'K');
    ok = ok && RegisterOne(hwnd, HK_RESIZE_H_INC, adjustMod, 'I');

    return ok;
}

void UnregisterAppHotkeys(HWND hwnd) {
    for (int id = HK_TOGGLE_OVERLAY; id <= HK_RESIZE_H_INC; ++id) {
        UnregisterHotKey(hwnd, id);
    }
}
