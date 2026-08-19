#include "CPURenderer.h"

#include <chrono>
#include <cmath>

CPURenderer::CPURenderer(Profiler& profiler)
    : profiler(profiler)
{
}

void CPURenderer::render(PixelBuffer& target)
{
    profiler.begin("Clear");

    target.clear({
        0,
        0,
        0,
        255
    });

    profiler.end("Clear");


    profiler.begin("Animation");

    static const auto startTime =
        std::chrono::steady_clock::now();

    const auto now =
        std::chrono::steady_clock::now();

    const float time =
        std::chrono::duration<float>(
            now - startTime
        ).count();

    constexpr float speed = 2.0f;

    const float animation =
        std::sin(time * speed);

    const int centerX =
        target.getWidth() / 2;

    const int centerY =
        target.getHeight() / 2;

    const int amplitude =
        target.getWidth() / 3;

    const int circleX =
        centerX +
        static_cast<int>(animation * amplitude);

    const int circleY = centerY;

    profiler.end("Animation");


    profiler.begin("Circle");

    const int radius = 20;

    for (int y = circleY - radius - 1;
         y <= circleY + radius + 1;
         ++y)
    {
        for (int x = circleX - radius - 1;
             x <= circleX + radius + 1;
             ++x)
        {
            if (x < 0 || x >= target.getWidth() ||
                y < 0 || y >= target.getHeight())
            {
                continue;
            }

            const float dx = x - circleX;
            const float dy = y - circleY;

            const float distance =
                std::sqrt(dx * dx + dy * dy);

            float alpha =
                radius + 0.5f - distance;

            if (alpha <= 0.0f)
                continue;

            if (alpha > 1.0f)
                alpha = 1.0f;

            target.getPixel(x, y) = {
                255,
                0,
                0,
                static_cast<std::uint8_t>(alpha * 255.0f)
            };
        }
    }

    profiler.end("Circle");
}