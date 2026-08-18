#pragma once

#include "platform/Display.h"
#include <SDL3/SDL.h>

class SDLDisplay : public Display
{
public:
    SDLDisplay();
    ~SDLDisplay() override;

    bool initialize(
        int width,
        int height,
        const char* title
    ) override;

    void present(
        const PixelBuffer& pixelBuffer
    ) override;

    void shutdown() override;

private:
    SDL_Window* window_;
    SDL_Renderer* renderer_;
    SDL_Texture* texture_;

    int width_;
    int height_;
};