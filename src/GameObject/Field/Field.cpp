// This is a personal academic project. Dear PVS-Studio, please check it.

// PVS-Studio Static Code Analyzer for C, C++, C#, and Java:
// https://pvs-studio.com
#include "Field.h"

#include "GameManager/GameManager.h"

void Field::Render(SDL_Renderer* renderer) const
{
    const Vector2<float> square_size = GameManager::GetInstance().GetSquareSize();
    // computed every frame, so it follows window size changes
    const SDL_FRect field { 0.f, 0.f, static_cast<float>(GameManager::SIZE_X) * square_size.x,
                            static_cast<float>(GameManager::SIZE_Y) * square_size.y };

    // background for grid
    SDL_SetRenderDrawColor(renderer, 15, 15, 15, 255);
    SDL_RenderFillRectF(renderer, &field);

    // grid lines, 3 px thick
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
    for (int i = 0; i <= GameManager::SIZE_X; ++i)
    {
        const float x = square_size.x * static_cast<float>(i);
        for (float d = -1.f; d <= 1.f; d += 1.f)
        {
            SDL_RenderDrawLineF(renderer, x + d, 0.f, x + d, field.h);
        }
    }
    for (int i = 0; i <= GameManager::SIZE_Y; ++i)
    {
        const float y = square_size.y * static_cast<float>(i);
        for (float d = -1.f; d <= 1.f; d += 1.f)
        {
            SDL_RenderDrawLineF(renderer, 0.f, y + d, field.w, y + d);
        }
    }
}
