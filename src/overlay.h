#pragma once

#include <windows.h>

#include "config.h"

HWND CreateOverlayWindow(HINSTANCE instance, WNDPROC wndProc);
void ApplyOverlayMask(HWND hwnd, const RECT& cropRect, BYTE alpha);
void RemoveOverlayMask(HWND hwnd);
RECT GetPrimaryMonitorRect();
RECT ClampCropToRect(const RECT& bounds, const CropRect& crop);
