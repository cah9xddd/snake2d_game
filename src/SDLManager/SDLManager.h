#pragma once

#include "SDL2/SDL.h"

/// @brief owns SDL, SDL_image, the window and the renderer
class SDLManager {
public:
    /// @param w,h window size, ignored in fullscreen mode
    SDLManager(const char* game_title, int w = 1280, int h = 720, bool fullscreen = true);
    ~SDLManager();

    SDLManager(const SDLManager&)             = delete;
    SDLManager& operator= (const SDLManager&) = delete;

    SDL_Window*   GetWindow() const;
    SDL_Renderer* GetRenderer() const;
    bool          IsInitialized() const;

private:
    bool Init(const char* game_title, int w, int h, bool fullscreen);

    bool sdl_initialized = false;
    bool img_initialized = false;
    bool initialized     = false;

    SDL_Window*   window   = nullptr;
    SDL_Renderer* renderer = nullptr;
};
