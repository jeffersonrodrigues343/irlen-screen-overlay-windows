#include "tracker.h"

namespace {

bool IsWindowDesmaximized(HWND hwnd) {
    WINDOWPLACEMENT placement{};
    placement.length = sizeof(placement);
    if (!GetWindowPlacement(hwnd, &placement)) {
        return false;
    }
    return placement.showCmd == SW_SHOWNORMAL;
}

bool IsTrackCandidate(HWND hwnd, HWND overlayHwnd) {
    if (!hwnd || hwnd == overlayHwnd) {
        return false;
    }

    if (!IsWindowVisible(hwnd) || IsIconic(hwnd)) {
        return false;
    }

    return IsWindowDesmaximized(hwnd);
}

HWND FindTrackWindow(HWND overlayHwnd) {
    HWND hwnd = GetForegroundWindow();

    if (IsTrackCandidate(hwnd, overlayHwnd)) {
        return hwnd;
    }

    // If foreground is the overlay, walk z-order for next visible normal window.
    for (int i = 0; i < 32 && hwnd; ++i) {
        hwnd = GetWindow(hwnd, GW_HWNDNEXT);
        if (IsTrackCandidate(hwnd, overlayHwnd)) {
            return hwnd;
        }
    }

    return nullptr;
}

} // namespace

bool TryGetTrackedWindowCrop(HWND overlayHwnd, RECT& cropOut) {
    HWND hwnd = FindTrackWindow(overlayHwnd);
    if (!hwnd) {
        return false;
    }

    RECT rect{};
    if (!GetWindowRect(hwnd, &rect)) {
        return false;
    }

    if ((rect.right - rect.left) < 50 || (rect.bottom - rect.top) < 50) {
        return false;
    }

    cropOut = rect;
    return true;
}
