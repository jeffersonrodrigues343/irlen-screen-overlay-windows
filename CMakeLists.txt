cmake_minimum_required(VERSION 3.20)
project(IrlenOverlayWinAPI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(irlen_overlay
    src/main.cpp
    src/overlay.cpp
    src/tracker.cpp
    src/hotkeys.cpp
    src/config.cpp
)

target_compile_definitions(irlen_overlay PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
