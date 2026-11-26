#pragma once

#include "SDL2/SDL.h"

#include "Resources/Resources.h"

class Background {
public:
    explicit Background(SDL_Renderer* renderer);

    void Render(SDL_Renderer* renderer) const;

private:
    TexturePtr background_texture;
    TexturePtr game_name_texture;
};
