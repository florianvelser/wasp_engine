#include "SDLDisplay.h"

#include <iostream>

SDLDisplay::SDLDisplay()
    : window_(nullptr),
      renderer_(nullptr),
      texture_(nullptr),
      width_(0),
      height_(0)
{
}

SDLDisplay::~SDLDisplay()
{
    shutdown();
}

bool SDLDisplay::initialize(
    int width,
    int height,
    const char* title
)
{
    width_ = width;
    height_ = height;

    window_ = SDL_CreateWindow(
        title,
        width_,
        height_,
        0
    );

    if (!window_) {
        std::cerr << "SDL_CreateWindow failed: "
                  << SDL_GetError() << '\n';

        return false;
    }

    renderer_ = SDL_CreateRenderer(
        window_,
        nullptr
    );

    if (!renderer_) {
        std::cerr << "SDL_CreateRenderer failed: "
                  << SDL_GetError() << '\n';

        SDL_DestroyWindow(window_);
        window_ = nullptr;

        return false;
    }

    texture_ = SDL_CreateTexture(
        renderer_,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_STREAMING,
        width_,
        height_
    );

    if (!texture_) {
        std::cerr << "SDL_CreateTexture failed: "
                  << SDL_GetError() << '\n';

        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;

        SDL_DestroyWindow(window_);
        window_ = nullptr;

        return false;
    }

    std::cout << "SDLDisplay initialized!\n";

    return true;
}

void SDLDisplay::present(const PixelBuffer& pixelBuffer)
{
    SDL_UpdateTexture(
        texture_,
        nullptr,
        &pixelBuffer.getPixel(0, 0),
        pixelBuffer.getWidth() * sizeof(Pixel)
    );

    SDL_RenderClear(renderer_);

    SDL_RenderTexture(
        renderer_,
        texture_,
        nullptr,
        nullptr
    );

    SDL_RenderPresent(renderer_);
}

void SDLDisplay::shutdown()
{
    if (texture_) {
        SDL_DestroyTexture(texture_);
        texture_ = nullptr;
    }

    if (renderer_) {
        SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
    }

    if (window_) {
        SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
}