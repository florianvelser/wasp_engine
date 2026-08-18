#include "PixelBuffer.h"

PixelBuffer::PixelBuffer(int width, int height)
    : width(width),
      height(height),
      pixels(width * height)
{
}

int PixelBuffer::getWidth() const
{
    return width;
}

int PixelBuffer::getHeight() const
{
    return height;
}

Pixel& PixelBuffer::getPixel(int x, int y)
{
    return pixels[y * width + x];
}

const Pixel& PixelBuffer::getPixel(int x, int y) const
{
    return pixels[y * width + x];
}