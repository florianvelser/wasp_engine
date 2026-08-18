#include "SDLPlatform.h"

#include <SDL3/SDL.h>
#include <iostream>

SDLPlatform::SDLPlatform()
    : display_(),
      input_()
{
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL_Init failed: "
                  << SDL_GetError() << '\n';
    }
}

SDLPlatform::~SDLPlatform()
{
    SDL_Quit();
}

Display& SDLPlatform::display()
{
    return display_;
}

Input& SDLPlatform::input()
{
    return input_;
}