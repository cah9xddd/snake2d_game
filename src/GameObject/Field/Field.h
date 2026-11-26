// This is a personal academic project. Dear PVS-Studio, please check it.

// PVS-Studio Static Code Analyzer for C, C++, C#, and Java:
// https://pvs-studio.com
#pragma once

#include "SDL2/SDL.h"

class Field {
public:
    void Render(SDL_Renderer* renderer) const;
};
