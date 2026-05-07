#include "overlay.h"

#include <algorithm>

namespace {

constexpr wchar_t kOverlayClassName[] = L"IrlenOverlayWindow";

RECT CropRectToRECT(const CropRect& crop) {
    RECT r{};
    r.left = crop.x;
    r.top = crop.y;
    r.right = crop.x + std::max(1, crop.width);
    r.bottom = crop.y + std::max(1, crop.height);
    return r;
}

} // namespace

HWND CreateOverlayWindow(HINSTANCE instance, WNDPROC wndProc) {
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = wndProc;
    wc.hInstance = instance;
    wc.lpszClassName = kOverlayClassName;
    wc.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    wc.hbrBackground = reinterpret_cast<HBRUSH>(GetStockObject(BLACK_BRUSH));

    RegisterClassExW(&wc);

    RECT bounds = GetPrimaryMonitorRect();
    HWND hwnd = CreateWindowExW(
        WS_EX_LAYERED | WS_EX_TOPMOST | WS_EX_TOOLWINDOW,
        kOverlayClassName,
        L"",
        WS_POPUP,
        bounds.left,
        bounds.top,
        bounds.right - bounds.left,
        bounds.bottom - bounds.top,
        nullptr,
        nullptr,
        instance,
        nullptr
    );

    return hwnd;
}

RECT GetPrimaryMonitorRect() {
    RECT r{};
    r.left = 0;
    r.top = 0;
    r.right = GetSystemMetrics(SM_CXSCREEN);
    r.bottom = GetSystemMetrics(SM_CYSCREEN);
    return r;
}

RECT ClampCropToRect(const RECT& bounds, const CropRect& crop) {
    RECT desired = CropRectToRECT(crop);

    const int boundWidth = bounds.right - bounds.left;
    const int boundHeight = bounds.bottom - bounds.top;

    const LONG width = std::clamp<LONG>(desired.right - desired.left, 50L, static_cast<LONG>(boundWidth));
    const LONG height = std::clamp<LONG>(desired.bottom - desired.top, 50L, static_cast<LONG>(boundHeight));

    const LONG left = std::clamp<LONG>(desired.left, bounds.left, bounds.right - width);
    const LONG top = std::clamp<LONG>(desired.top, bounds.top, bounds.bottom - height);

    RECT out{};
    out.left = left;
    out.top = top;
    out.right = left + width;
    out.bottom = top + height;
    return out;
}

void ApplyOverlayMask(HWND hwnd, const RECT& cropRect, BYTE alpha) {
    RECT overlayRect{};
    GetWindowRect(hwnd, &overlayRect);

    const int width = overlayRect.right - overlayRect.left;
    const int height = overlayRect.bottom - overlayRect.top;

    RECT localCrop = cropRect;
    OffsetRect(&localCrop, -overlayRect.left, -overlayRect.top);

    HRGN full = CreateRectRgn(0, 0, width, height);
    HRGN hole = CreateRectRgn(localCrop.left, localCrop.top, localCrop.right, localCrop.bottom);
    HRGN mask = CreateRectRgn(0, 0, 0, 0);

    CombineRgn(mask, full, hole, RGN_DIFF);
    SetWindowRgn(hwnd, mask, TRUE);

    SetLayeredWindowAttributes(hwnd, 0, alpha, LWA_ALPHA);

    DeleteObject(full);
    DeleteObject(hole);
}

void RemoveOverlayMask(HWND hwnd) {
    SetWindowRgn(hwnd, nullptr, TRUE);
}


