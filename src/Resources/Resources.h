#pragma once
#include <memory>
#include <string>

#include "SDL2/SDL.h"
#include "SDL2/SDL_image.h"

struct TextureDeleter {
    void operator() (SDL_Texture* texture) const noexcept { SDL_DestroyTexture(texture); }
};

using TexturePtr = std::unique_ptr<SDL_Texture, TextureDeleter>;

/// @brief Absolute path to a file inside assets/ next to the executable,
///        so the game works no matter which working directory it was started
///        from
inline std::string AssetPath(const std::string& relative)
{
    static const std::string base = []
    {
        std::string result;
        if (char* path = SDL_GetBasePath())
        {
            result = path;
            SDL_free(path);
        }
        return result;
    }();
    return base + "assets/" + relative;
}

inline TexturePtr LoadTexture(SDL_Renderer* renderer, const std::string& relative)
{
    const std::string path = AssetPath(relative);
    TexturePtr        texture { IMG_LoadTexture(renderer, path.c_str()) };
    if (!texture)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to load texture '%s': %s", path.c_str(),
                     IMG_GetError());
    }
    return texture;
}
