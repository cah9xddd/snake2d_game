// we provide our own main(), no SDL2main library needed
#define SDL_MAIN_HANDLED
#include "SDL2/SDL.h"

#include "Framework/Framework.h"

#if !SDL_VERSION_ATLEAST(2, 0, 18)
#  error This game requires SDL 2.0.18+ (SDL_RenderGeometry, SDL_GetTicks64)
#endif

int main(int /*argc*/, char* /*argv*/[])
{
    SDL_SetMainReady();

    Framework framework("SNAKE2D", 1920, 1080, true);

    while (framework.Running())
    {
        framework.HandleEvents();
        framework.Update();
        framework.Render();
    }
    return framework.InitFailed() ? 1 : 0;
}
