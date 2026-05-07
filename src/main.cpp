#include <windows.h>

#include <algorithm>
#include <string>

#include "config.h"
#include "hotkeys.h"
#include "overlay.h"
#include "tracker.h"

namespace {

constexpr UINT_PTR kTrackTimerId = 1;
constexpr UINT kTrackTimerMs = 50;

struct AppState {
    AppConfig config{};
    bool overlayEnabled = true;
    OverlayMode mode = OverlayMode::Manual;
    RECT currentCrop{};
    RECT screenBounds{};
};

AppState g_state;
HWND g_overlayHwnd = nullptr;

void ShowOrHideOverlay(HWND hwnd) {
    if (!g_state.overlayEnabled) {
        ShowWindow(hwnd, SW_HIDE);
        return;
    }

    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    SetWindowPos(hwnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    ApplyOverlayMask(hwnd, g_state.currentCrop, g_state.config.blackAlpha);
}

void UpdateManualCropFromAdjust(int hotkeyId) {
    const int move = g_state.config.moveStep;
    const int size = g_state.config.resizeStep;

    switch (hotkeyId) {
        case HK_MOVE_LEFT:
            g_state.config.manualCrop.x -= move;
            break;
        case HK_MOVE_RIGHT:
            g_state.config.manualCrop.x += move;
            break;
        case HK_MOVE_UP:
            g_state.config.manualCrop.y -= move;
            break;
        case HK_MOVE_DOWN:
            g_state.config.manualCrop.y += move;
            break;
        case HK_RESIZE_W_DEC:
            g_state.config.manualCrop.width = std::max(50, g_state.config.manualCrop.width - size);
            break;
        case HK_RESIZE_W_INC:
            g_state.config.manualCrop.width += size;
            break;
        case HK_RESIZE_H_DEC:
            g_state.config.manualCrop.height = std::max(50, g_state.config.manualCrop.height - size);
            break;
        case HK_RESIZE_H_INC:
            g_state.config.manualCrop.height += size;
            break;
        default:
            break;
    }

    g_state.currentCrop = ClampCropToRect(g_state.screenBounds, g_state.config.manualCrop);
}

void UpdateCropForMode() {
    if (g_state.mode == OverlayMode::Manual) {
        g_state.currentCrop = ClampCropToRect(g_state.screenBounds, g_state.config.manualCrop);
        return;
    }

    RECT tracked{};
    if (TryGetTrackedWindowCrop(g_overlayHwnd, tracked)) {
        CropRect c{};
        c.x = tracked.left;
        c.y = tracked.top;
        c.width = tracked.right - tracked.left;
        c.height = tracked.bottom - tracked.top;
        g_state.currentCrop = ClampCropToRect(g_state.screenBounds, c);
    }
}

std::wstring ResolveIniPath() {
    wchar_t modulePath[MAX_PATH]{};
    GetModuleFileNameW(nullptr, modulePath, MAX_PATH);

    std::wstring full(modulePath);
    const size_t slash = full.find_last_of(L"\\/");
    std::wstring base = (slash == std::wstring::npos) ? L"." : full.substr(0, slash);
    return base + L"\\config.ini";
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_CREATE:
            SetTimer(hwnd, kTrackTimerId, kTrackTimerMs, nullptr);
            return 0;
        case WM_HOTKEY:
            if (wParam == HK_TOGGLE_OVERLAY) {
                g_state.overlayEnabled = !g_state.overlayEnabled;
            } else if (wParam == HK_SWITCH_MODE) {
                g_state.mode = (g_state.mode == OverlayMode::Manual) ? OverlayMode::Auto : OverlayMode::Manual;
            } else {
                UpdateManualCropFromAdjust(static_cast<int>(wParam));
            }

            UpdateCropForMode();
            ShowOrHideOverlay(hwnd);
            return 0;
        case WM_TIMER:
            if (wParam == kTrackTimerId && g_state.mode == OverlayMode::Auto && g_state.overlayEnabled) {
                RECT previous = g_state.currentCrop;
                UpdateCropForMode();
                if (!EqualRect(&previous, &g_state.currentCrop)) {
                    ApplyOverlayMask(hwnd, g_state.currentCrop, g_state.config.blackAlpha);
                }
            }
            return 0;
        case WM_DESTROY:
            KillTimer(hwnd, kTrackTimerId);
            UnregisterAppHotkeys(hwnd);
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}

} // namespace

int WINAPI wWinMain(HINSTANCE hInstance, HINSTANCE, PWSTR, int) {
    const std::wstring iniPath = ResolveIniPath();
    g_state.config = LoadConfig(iniPath);
    g_state.overlayEnabled = g_state.config.enabled;
    g_state.mode = g_state.config.mode;
    g_state.screenBounds = GetPrimaryMonitorRect();
    g_state.currentCrop = ClampCropToRect(g_state.screenBounds, g_state.config.manualCrop);

    HWND hwnd = CreateOverlayWindow(hInstance, WndProc);
    g_overlayHwnd = hwnd;
    if (!hwnd) {
        return 1;
    }

    if (!RegisterAppHotkeys(hwnd, g_state.config)) {
        DestroyWindow(hwnd);
        return 2;
    }

    UpdateCropForMode();
    ShowOrHideOverlay(hwnd);

    MSG msg{};
    while (GetMessageW(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
    }

    return static_cast<int>(msg.wParam);
}


