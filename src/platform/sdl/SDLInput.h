#pragma once

#include "platform/Input.h"
#include <SDL3/SDL.h>

class SDLInput : public Input
{
public:
    SDLInput();

    void update() override;

    bool quitRequested() const override;

private:
    bool quitRequested_;
};