cmake_minimum_required(VERSION 3.20)

project(MyRenderer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 REQUIRED CONFIG)

add_executable(my_renderer
    src/main.cpp

    src/core/PixelBuffer.cpp
    src/core/Profiler.cpp
    src/core/FrameLimiter.cpp

    src/renderer/CPURenderer.cpp

    src/platform/sdl/SDLDisplay.cpp
    src/platform/sdl/SDLInput.cpp
    src/platform/sdl/SDLPlatform.cpp
)

target_include_directories(my_renderer
    PRIVATE
        src
)

target_link_libraries(my_renderer
    PRIVATE
        SDL3::SDL3
)