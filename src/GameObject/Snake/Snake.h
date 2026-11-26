#pragma once
#include <chrono>
#include <deque>

#include "SDL2/SDL.h"

#include "GameManager/GameManager.h"
#include "Resources/Resources.h"

class Snake {
public:
    explicit Snake(SDL_Renderer* renderer);

    /// @brief Create snake for new game
    /// @param difficulty sets speed of snake
    void Create(Difficulty difficulty = Difficulty::Normal);

    /// @brief moves the snake when it's time; sets GameState::Lose on collision
    void Update(std::chrono::milliseconds delta_time);
    void HandleInput(const SDL_Event& event);
    void Render(SDL_Renderer* renderer) const;

    /// @brief snake grows by one segment on its next step
    void Grow();
    /// @brief swaps head and tail; snake keeps moving away from its old body
    void Reverse();

    Vector2<int> GetHeadCoordinates() const;

private:
    /// @return false if the snake crashed
    bool Step();
    void TryChangeDirection(Vector2<int> new_dir);

    std::chrono::milliseconds time_between_movements { static_cast<int>(Difficulty::Normal) };
    std::chrono::milliseconds passed_time { 0 };

    std::deque<Vector2<int>> body;    // front() is the head
    int                      pending_growth = 0;

    Vector2<int> direction { 1, 0 };
    Vector2<int> new_direction { 1, 0 };

    TexturePtr head_texture;
    TexturePtr body_texture;
};
