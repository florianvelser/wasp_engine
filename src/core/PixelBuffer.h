#pragma once

#include <cstdint>
#include <vector>

struct Pixel
{
    std::uint8_t r;
    std::uint8_t g;
    std::uint8_t b;
    std::uint8_t a;
};

class PixelBuffer
{
public:
    PixelBuffer(int width, int height);

    int getWidth() const;
    int getHeight() const;

    Pixel& getPixel(int x, int y);
    const Pixel& getPixel(int x, int y) const;

    Pixel* data();
    const Pixel* data() const;

    void clear(const Pixel& color);

private:
    int width;
    int height;
    std::vector<Pixel> pixels;
};