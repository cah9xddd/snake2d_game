// This is a personal academic project. Dear PVS-Studio, please check it.

// PVS-Studio Static Code Analyzer for C, C++, C#, and Java:
// https://pvs-studio.com
#pragma once
#include <chrono>

#include "SDL2/SDL.h"

#include "Resources/Resources.h"
#include "Vector2/Vector2.h"

enum class FoodType {
    Normal,     // snake grows
    Reverse,    // snake grows and swaps head with tail
};

class Food {
public:
    explicit Food(SDL_Renderer* renderer);

    void Render(SDL_Renderer* renderer) const;
    void Update(std::chrono::milliseconds delta_time);

    /// @brief places food on a random empty square
    /// @return false if there are no empty squares left
    bool CreateNewFood();

    FoodType     GetFoodType() const;
    int          GetPoints() const;
    Vector2<int> GetCoordinates() const;

private:
    FoodType type = FoodType::Normal;

    Vector2<int> coordinates;

    // pulse animation
    bool  shrinking = true;
    float scale     = 1.f;

    TexturePtr food_texture;
    TexturePtr reverse_food_texture;
};
