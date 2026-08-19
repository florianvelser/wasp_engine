# My Renderer

My Renderer is a small C++20 project built around a modular rendering architecture. The codebase is intentionally split into renderer-agnostic core abstractions, interchangeable renderer implementations, and interchangeable display/input backends.

SDL3 is only the currently implemented way to present a pixel buffer on screen. Because the platform layer is abstracted, a different backend could be added later without changing the renderer itself. The same idea applies to rendering: the current CPU renderer is only one implementation of the renderer interface, and a GPU renderer could be added later without rewriting the rest of the application.

## Requirements

- A C++20-compatible compiler
- CMake
- SDL3 with CMake package configuration

## Architecture

The project is organized around a few small interfaces that keep the system modular:

- `core` contains the renderer-independent building blocks.
  - `PixelBuffer` stores RGBA pixels in memory.
  - `Renderer` defines the abstract interface for anything that produces a `PixelBuffer`.
- `renderer` contains rendering implementations.
  - `CPURenderer` is the current implementation and is responsible only for producing pixel data.
  - A future GPU-based renderer could implement the same interface without affecting the rest of the project.
- `platform` contains abstractions for display and input.
  - `Display` defines how a `PixelBuffer` is shown on screen.
  - `Input` defines event polling and quit handling.
  - `Platform` groups display and input into a single abstraction.
- `platform/sdl` contains the current SDL3 backend.
  - `SDLDisplay` presents the pixel buffer in an SDL window.
  - `SDLInput` processes SDL events.
  - `SDLPlatform` wires both together.

### Runtime Flow

1. `main.cpp` creates the current `CPURenderer` and `SDLPlatform` implementations.
2. `SDLPlatform` exposes a `Display` and an `Input` interface.
3. `CPURenderer` fills a `PixelBuffer` each frame and returns it through the renderer abstraction.
4. `SDLDisplay` copies that buffer into an SDL texture and presents it.
5. `SDLInput` processes events and stops the loop when a quit event is received.

This structure allows the renderer and the platform backend to evolve independently.

## Build

The project uses separate build directories for Debug and Release configurations.


### Debug
Configure and build the Debug version with:
```bash
cmake -S . -B build-debug -DCMAKE_BUILD_TYPE=Debug
cmake --build build-debug
```

### Release
Configure and build the Release version with:

```bash
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release
cmake --build build-release
```

## Run

After a successful build, start the Debug version with:

```bash
./build-debug/my_renderer
```

Or start the Release version with:
```bash
./build-release/my_renderer
```

## Current Behavior

The application currently opens an 800x600 SDL window and renders a simple green pixel in the center on a black background.


## Profiler
The profiler will log the time the different phases took:
```
================ PROFILER ================
FPS:          143.97
Uncapped FPS: 2544.97
RAM:          195.52 MB
Peak RAM:     195.52 MB

Phases:
  Circle         :     0.02 ms
  Present        :     0.26 ms
  Animation      :     0.00 ms
  Clear          :     0.08 ms
  Render         :     0.10 ms
  Input          :     0.03 ms
===========================================
```