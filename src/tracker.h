#pragma once

#include <windows.h>

bool TryGetTrackedWindowCrop(HWND overlayHwnd, RECT& cropOut);
