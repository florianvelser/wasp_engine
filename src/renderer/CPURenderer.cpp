#include "CPURenderer.h"

CPURenderer::CPURenderer()
{
}

void CPURenderer::render(PixelBuffer& target)
{
    // Buffer löschen
    for (int y = 0; y < target.getHeight(); ++y) {
        for (int x = 0; x < target.getWidth(); ++x) {
            target.getPixel(x, y) = {
                0,
                0,
                0,
                255
            };
        }
    }

    // Grünen Pixel in die Mitte zeichnen
    target.getPixel(
        target.getWidth() / 2,
        target.getHeight() / 2
    ) = {
        0,
        255,
        0,
        255
    };
}