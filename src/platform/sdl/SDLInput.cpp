#include "SDLInput.h"

SDLInput::SDLInput()
    : quitRequested_(false)
{
}

void SDLInput::update()
{
    SDL_Event event;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            quitRequested_ = true;
        }
    }
}

bool SDLInput::quitRequested() const
{
    return quitRequested_;
}