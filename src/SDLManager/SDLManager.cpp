#include "SDLManager.h"

#include "SDL2/SDL_image.h"

SDLManager::SDLManager(const char* game_title, int w, int h, bool fullscreen)
{
    initialized = Init(game_title, w, h, fullscreen);
}

SDLManager::~SDLManager()
{
    // destroy only what was actually created: Init may have failed half-way
    if (renderer) { SDL_DestroyRenderer(renderer); }
    if (window) { SDL_DestroyWindow(window); }
    if (img_initialized) { IMG_Quit(); }
    if (sdl_initialized) { SDL_Quit(); }
}

SDL_Window* SDLManager::GetWindow() const
{
    return window;
}

SDL_Renderer* SDLManager::GetRenderer() const
{
    return renderer;
}

bool SDLManager::IsInitialized() const
{
    return initialized;
}

bool SDLManager::Init(const char* game_title, int w, int h, bool fullscreen)
{
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_TIMER) != 0)
    {
        SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Failed to initialize SDL: %s", SDL_GetError());
        return false;
    }
    sdl_initialized = true;

    if (!SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "1"))
    {
        SDL_LogWarn(SDL_LOG_CATEGORY_APPLICATION, "Linear texture filtering not enabled!");
    }

    const Uint32 flags = fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : SDL_WINDOW_RESIZABLE;
    window = SDL_CreateWindow(game_title, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h, flags);
    if (window == nullptr)
    {
        SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Failed to create window: %s", SDL_GetError());
        return false;
    }
    SDL_SetWindowMinimumSize(window, 1280, 720);

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (renderer == nullptr)
    {
        SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "Failed to create renderer: %s", SDL_GetError());
        return false;
    }

    const int img_flags = IMG_INIT_PNG | IMG_INIT_JPG;
    if ((IMG_Init(img_flags) & img_flags) != img_flags)
    {
        SDL_LogCritical(SDL_LOG_CATEGORY_APPLICATION, "SDL_image could not initialize: %s", IMG_GetError());
        return false;
    }
    img_initialized = true;

    return true;
}
