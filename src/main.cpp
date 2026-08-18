#include "renderer/CPURenderer.h"
#include "platform/sdl/SDLPlatform.h"
#include "core/PixelBuffer.h"

int main()
{
    const int width = 800;
    const int height = 600;

    CPURenderer renderer;
    SDLPlatform platform;

    Display& display = platform.display();
    Input& input = platform.input();

    if (!display.initialize(width, height, "My Renderer")) {
        return 1;
    }

    PixelBuffer pixelBuffer(width, height);

    while (!input.quitRequested())
    {
        input.update();

        renderer.render(pixelBuffer);

        display.present(pixelBuffer);
    }

    display.shutdown();

    return 0;
}