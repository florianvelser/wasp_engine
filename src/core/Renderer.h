#pragma once
#include "core/PixelBuffer.h"

class Renderer
{
public:
    virtual ~Renderer() = default;

    virtual void render(PixelBuffer& target) = 0;
};