// This is a personal academic project. Dear PVS-Studio, please check it.

// PVS-Studio Static Code Analyzer for C, C++, C#, and Java:
// https://pvs-studio.com
#include "Food.h"

#include "GameManager/GameManager.h"
#include "Random/Random.h"

namespace {
constexpr float MIN_SCALE = 0.8f;
constexpr float MAX_SCALE = 1.1f;
// full pulse 0.8 -> 1.1 takes 1.2 seconds
constexpr float SCALE_PER_MS = 1.f / 4000.f;
}    // namespace

Food::Food(SDL_Renderer* renderer) :
    food_texture(LoadTexture(renderer, "sprites/apple.png")),
    reverse_food_texture(LoadTexture(renderer, "sprites/reverse.png"))
{}

bool Food::CreateNewFood()
{
    auto&      gm    = GameManager::GetInstance();
    const auto empty = gm.GetEmptySquares();
    if (empty.empty()) { return false; }

    coordinates = empty[RandomInt(0, static_cast<int>(empty.size()) - 1)];
    gm.SetSquare(coordinates, Cell::Food);

    scale     = MAX_SCALE;
    shrinking = true;

    // every 4th food on average is a reverse one
    type = RandomInt(0, 3) == 3 ? FoodType::Reverse : FoodType::Normal;
    return true;
}

FoodType Food::GetFoodType() const
{
    return type;
}

int Food::GetPoints() const
{
    return type == FoodType::Reverse ? 20 : 10;
}

Vector2<int> Food::GetCoordinates() const
{
    return coordinates;
}

void Food::Render(SDL_Renderer* renderer) const
{
    const Vector2<float> square_size = GameManager::GetInstance().GetSquareSize();
    // keep the sprite centered in its square while it pulses
    const float offset = (1.f - scale) / 2.f;

    const SDL_FRect rect { square_size.x * (static_cast<float>(coordinates.x) + offset),
                           square_size.y * (static_cast<float>(coordinates.y) + offset),
                           square_size.x * scale, square_size.y * scale };
    SDL_Texture*    texture = type == FoodType::Normal ? food_texture.get() : reverse_food_texture.get();
    SDL_RenderCopyF(renderer, texture, nullptr, &rect);
}

void Food::Update(std::chrono::milliseconds delta_time)
{
    const float step = static_cast<float>(delta_time.count()) * SCALE_PER_MS;
    scale += shrinking ? -step : step;

    if (scale <= MIN_SCALE)
    {
        scale     = MIN_SCALE;
        shrinking = false;
    }
    else if (scale >= MAX_SCALE)
    {
        scale     = MAX_SCALE;
        shrinking = true;
    }
}
