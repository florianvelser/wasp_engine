#include "renderer/CPURenderer.h"
#include "platform/sdl/SDLPlatform.h"
#include "core/PixelBuffer.h"
#include "core/Profiler.h"
#include "core/FrameLimiter.h"

int main()
{
    const int width = 800;
    const int height = 600;

    Profiler profiler;
    FrameLimiter frameLimiter(144.0);

    CPURenderer renderer(profiler);
    SDLPlatform platform;

    Display& display = platform.display();
    Input& input = platform.input();

    if (!display.initialize(width, height, "My Renderer"))
    {
        return 1;
    }

    PixelBuffer pixelBuffer(width, height);

    while (!input.quitRequested())
    {
        frameLimiter.beginFrame();
        profiler.beginFrame();

        profiler.begin("Input");
        input.update();
        profiler.end("Input");

        profiler.begin("Render");
        renderer.render(pixelBuffer);
        profiler.end("Render");

        profiler.begin("Present");
        display.present(pixelBuffer);
        profiler.end("Present");

        profiler.endFrame();
        frameLimiter.endFrame();

        profiler.update();
    }

    display.shutdown();

    return 0;
}