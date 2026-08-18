#pragma once

#include "platform/sdl/SDLDisplay.h"
#include "platform/sdl/SDLInput.h"
#include "platform/Platform.h"

class SDLPlatform : public Platform
{
public:
    SDLPlatform();
    ~SDLPlatform() override;

    Display& display() override;
    Input& input() override;

private:
    SDLDisplay display_;
    SDLInput input_;
};