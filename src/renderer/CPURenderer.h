#pragma once

#include "core/Renderer.h"

class CPURenderer : public Renderer
{
public:
    CPURenderer();

    void render(PixelBuffer& target) override;
};