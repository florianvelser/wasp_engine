#pragma once

#include "core/PixelBuffer.h"
#include "core/Profiler.h"

class CPURenderer
{
public:
    explicit CPURenderer(Profiler& profiler);

    void render(PixelBuffer& target);

private:
    Profiler& profiler;
};