<<<<<<< HEAD
# Irlen Screen Overlay (Windows)

A Windows tool that darkens the entire screen and keeps only one visible reading/work area.

## Personal Goal

This project was created to adapt a 27" monitor to an Irlen overlay sheet size (13" to 14"), reducing peripheral light impact outside the useful area.  
The goal is to keep only a proportional focus region visible and darken everything around it.

## Why this matters

When the whole screen remains bright, peripheral light outside the proportional Irlen reading zone can increase discomfort and reduce focus.  
This tool exists to keep a controlled visible area and suppress surrounding light distraction.

## Features

- Fullscreen black overlay.
- Transparent cutout ("hole") for reading/work.
- Two modes:
  - **Manual mode**: fixed crop area, adjustable with hotkeys.
  - **Auto mode**: follows the active non-maximized window.
- Global hotkeys.
- Configurable startup state through `config.ini`.

## System Flow

```mermaid
flowchart TD
  appStart[AppStart] --> loadConfig[LoadConfig config.ini]
  loadConfig --> createOverlay[CreateOverlayWindow topmost layered]
  createOverlay --> registerHotkeys[RegisterHotKey global]
  registerHotkeys --> initState[InitMode manual_or_auto]
  initState --> applyInitialMask[ApplyOverlayMask with crop]
  applyInitialMask --> eventLoop[MessageLoop]

  eventLoop -->|WM_HOTKEY ToggleOverlay| toggleOverlay[Show_or_Hide overlay]
  eventLoop -->|WM_HOTKEY SwitchMode| switchMode[Manual_or_Auto]
  eventLoop -->|WM_HOTKEY AdjustCrop| adjustCrop[Move_or_Resize manual crop]
  eventLoop -->|WM_TIMER 50ms| autoTrack[Try track active window]

  switchMode --> updateCrop[UpdateCropForMode]
  adjustCrop --> updateCrop
  autoTrack --> updateCrop

  updateCrop -->|manual| clampManual[ClampCropToScreen]
  updateCrop -->|auto| findWindow[FindTrackWindow ignore overlay]

  findWindow --> validWindow{Window valid and normal}
  validWindow -->|yes| readRect[GetWindowRect]
  validWindow -->|no| keepPrevious[Keep previous crop]

  readRect --> clampAuto[ClampCropToScreen]
  clampManual --> applyMask[ApplyOverlayMask]
  clampAuto --> applyMask
  keepPrevious --> applyMask

  toggleOverlay --> eventLoop
  applyMask --> eventLoop
```

## Tech Stack

- C++17
- WinAPI (`user32` / `gdi32`)
- Optional build systems:
  - Visual Studio + CMake
  - Portable Zig (`zig c++`)

## Repository Name Suggestion

Recommended repository name for discoverability:

`irlen-screen-overlay-windows`

## Requirements

- Windows 10/11
- Git
- One build option:
  - **Option A (recommended):** Visual Studio 2022 + CMake
  - **Option B:** Portable Zig (no full IDE install)

## Clone

```bash
git clone https://github.com/YOUR_USERNAME/irlen-screen-overlay-windows.git
cd irlen-screen-overlay-windows
```

## Build - Option A (Visual Studio + CMake)

1. Install Visual Studio 2022 with:
   - `Desktop development with C++`
2. Open:
   - `x64 Native Tools Command Prompt for VS 2022`
3. Build:

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
```

Output executable:

- `build\Release\irlen_overlay.exe`

## Build - Option B (Portable Zig)

1. Download and extract Zig (example path: `D:\tools\zig\zig.exe`).
2. Build inside the project directory:

```powershell
& "D:\tools\zig\zig.exe" c++ -std=c++17 -municode -DUNICODE -D_UNICODE -DWIN32_LEAN_AND_MEAN -DNOMINMAX .\src\main.cpp .\src\overlay.cpp .\src\tracker.cpp .\src\hotkeys.cpp .\src\config.cpp -o .\irlen_overlay.exe -lgdi32 -luser32
```

Output executable:

- `.\irlen_overlay.exe`

## Run

```powershell
.\irlen_overlay.exe
```

Keep `config.ini` in the same folder as the executable.

## Default Hotkeys

- `Ctrl + Alt + O` -> toggle overlay on/off
- `Ctrl + Alt + M` -> switch manual/auto mode
- `Ctrl + Alt + Shift + Arrow keys` -> move crop (manual mode)
- `Ctrl + Alt + Shift + J/L` -> decrease/increase crop width
- `Ctrl + Alt + Shift + K/I` -> decrease/increase crop height

## Configuration (`config.ini`)

- `overlay.enabled` -> start enabled/disabled
- `overlay.mode` -> `manual` or `auto`
- `overlay.black_alpha` -> darkening intensity (0-255)
- `crop.x/y/width/height` -> initial crop rectangle
- `hotkeys.*` -> key/modifier bindings

## Auto Mode Behavior

- Tracks active window when valid and non-maximized.
- Ignores the overlay window itself.
- Uses fallback search in z-order when needed.
- Keeps previous crop when no valid target window is found.

## Troubleshooting

### `cmake` not recognized

Use the Visual Studio Developer terminal or add CMake to PATH.

### `CMAKE_CXX_COMPILER not set` / `nmake not found`

Missing C++ toolchain. Use Visual Studio Build Tools or Portable Zig.

### `undefined symbol: WinMain` (Zig)

Compile with `-municode`.

### Auto mode does not follow window

- Ensure target window is non-maximized.
- Test with standard apps (Explorer/Notepad).
- Ensure overlay is ON and mode is AUTO (`Ctrl + Alt + M`).

## Technical Limitation

On LCD/LED monitors, software cannot physically turn off surrounding pixels.  
This app draws black over surrounding areas to reduce perceived light distraction.
=======
flowchart TD
  appStart[AppStart] --> loadConfig[LoadConfig config.ini]
  loadConfig --> createOverlay[CreateOverlayWindow topmost layered]
  createOverlay --> registerHotkeys[RegisterHotKey global]
  registerHotkeys --> initState[InitMode manual_or_auto]
  initState --> applyInitialMask[ApplyOverlayMask with crop]
  applyInitialMask --> eventLoop[MessageLoop]

  eventLoop -->|WM_HOTKEY ToggleOverlay| toggleOverlay[Show_or_Hide overlay]
  eventLoop -->|WM_HOTKEY SwitchMode| switchMode[Manual_or_Auto]
  eventLoop -->|WM_HOTKEY AdjustCrop| adjustCrop[Move_or_Resize manual crop]
  eventLoop -->|WM_TIMER 50ms| autoTrack[Try track active window]

  switchMode --> updateCrop[UpdateCropForMode]
  adjustCrop --> updateCrop
  autoTrack --> updateCrop

  updateCrop -->|manual| clampManual[ClampCropToScreen]
  updateCrop -->|auto| findWindow[FindTrackWindow ignore overlay]

  findWindow --> validWindow{Window valid and normal}
  validWindow -->|yes| readRect[GetWindowRect]
  validWindow -->|no| keepPrevious[Keep previous crop]

  readRect --> clampAuto[ClampCropToScreen]
  clampManual --> applyMask[ApplyOverlayMask]
  clampAuto --> applyMask
  keepPrevious --> applyMask

  toggleOverlay --> eventLoop
  applyMask --> eventLoop
>>>>>>> 833212a (Revise README with flowchart and remove old content)
