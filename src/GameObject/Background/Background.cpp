#include "Background.h"

Background::Background(SDL_Renderer* renderer) :
    background_texture(LoadTexture(renderer, "sprites/background.jpg")),
    game_name_texture(LoadTexture(renderer, "sprites/name.png"))
{}

void Background::Render(SDL_Renderer* renderer) const
{
    int width  = 0;
    int height = 0;
    SDL_GetWindowSize(SDL_RenderGetWindow(renderer), &width, &height);
    const auto w = static_cast<float>(width);
    const auto h = static_cast<float>(height);

    const SDL_FRect full_screen { 0.f, 0.f, w, h };
    SDL_RenderCopyF(renderer, background_texture.get(), nullptr, &full_screen);

    const SDL_FRect title { w * 0.25f, h * 0.1f, w * 0.5f, h * 0.2f };
    SDL_RenderCopyF(renderer, game_name_texture.get(), nullptr, &title);
}
