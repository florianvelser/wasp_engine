#pragma once

#include "core/PixelBuffer.h"

class Display
{
public:
    virtual ~Display() = default;

    virtual bool initialize(
        int width,
        int height,
        const char* title
    ) = 0;

    virtual void present(
        const PixelBuffer& pixelBuffer
    ) = 0;

    virtual void shutdown() = 0;
};