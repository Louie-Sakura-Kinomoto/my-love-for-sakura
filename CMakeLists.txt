
cmake_minimum_required(VERSION 3.24)

project(SakuraLoveEngine VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(RAYLIB_ROOT "C:/raylib/w64devkit")

find_path(RAYLIB_INCLUDE_DIR
    NAMES raylib.h
    PATHS "${RAYLIB_ROOT}/include"
    REQUIRED
)

find_library(RAYLIB_LIBRARY
    NAMES raylib
    PATHS "${RAYLIB_ROOT}/lib"
    REQUIRED
)

add_executable(sakura-love
    src/main.cpp
    src/application/app.cpp
    src/core/quote_service.cpp
    src/infrastructure/settings_repository.cpp
    src/ui/components.cpp
    src/ui/screens.cpp
)

target_include_directories(sakura-love PRIVATE
    include
    "${RAYLIB_INCLUDE_DIR}"
)

target_link_libraries(sakura-love PRIVATE
    "${RAYLIB_LIBRARY}"
    opengl32
    gdi32
    winmm
    winpthread
)

target_compile_options(sakura-love PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)
