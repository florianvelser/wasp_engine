#include "renderer/CPURenderer.h"
#include "platform/sdl/SDLPlatform.h"
#include "core/PixelBuffer.h"
#include "core/Profiler.h"

int main()
{
    const int width = 800;
    const int height = 600;

    Profiler profiler;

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
        profiler.begin("Input");
        input.update();
        profiler.end("Input");

        profiler.begin("Render");
        renderer.render(pixelBuffer);
        profiler.end("Render");

        profiler.begin("Present");
        display.present(pixelBuffer);
        profiler.end("Present");

        profiler.update();
    }

    display.shutdown();

    return 0;
}