// This is a personal academic project. Dear PVS-Studio, please check it.

// PVS-Studio Static Code Analyzer for C, C++, C#, and Java:
// https://pvs-studio.com
#include "GameManager.h"

GameManager& GameManager::GetInstance()
{
    // Meyers singleton: created on first use, destroyed automatically at exit
    static GameManager instance;
    return instance;
}

bool GameManager::IsInside(Vector2<int> square)
{
    return square.x >= 0 && square.y >= 0 && square.x < SIZE_X && square.y < SIZE_Y;
}

void GameManager::SetSquare(Vector2<int> square, Cell value)
{
    field[square.x][square.y] = value;
}

Cell GameManager::GetSquare(Vector2<int> square) const
{
    return field[square.x][square.y];
}

std::vector<Vector2<int>> GameManager::GetEmptySquares() const
{
    std::vector<Vector2<int>> result;
    for (int x = 0; x < SIZE_X; ++x)
    {
        for (int y = 0; y < SIZE_Y; ++y)
        {
            if (field[x][y] == Cell::Empty) { result.emplace_back(x, y); }
        }
    }
    return result;
}

Vector2<float> GameManager::GetSquareSize() const
{
    return square_size;
}

/// @brief must be called every time the window size changes
void GameManager::RefreshSquareSize(SDL_Window* window)
{
    int size_x = 0;
    int size_y = 0;
    SDL_GetWindowSize(window, &size_x, &size_y);

    // right 1/8 of the window is reserved for the score panel
    const auto width  = static_cast<float>(size_x);
    const auto height = static_cast<float>(size_y);
    square_size.x     = (width - width / 8.f) / static_cast<float>(SIZE_X);
    square_size.y     = height / static_cast<float>(SIZE_Y);
}

void GameManager::RestartGame()
{
    for (auto& column : field) { column.fill(Cell::Empty); }
    score     = 0;
    food_left = SIZE_X * SIZE_Y - START_LENGTH;
}

void GameManager::SetDifficulty(Difficulty new_difficulty)
{
    difficulty = new_difficulty;
}

Difficulty GameManager::GetDifficulty() const
{
    return difficulty;
}

void GameManager::SetGameState(GameState new_game_state)
{
    game_state = new_game_state;
}

GameState GameManager::GetGameState() const
{
    return game_state;
}

int GameManager::GetScore() const
{
    return score;
}

void GameManager::AddToScore(int num)
{
    score += num;
}

int GameManager::GetFoodLeft() const
{
    return food_left;
}

void GameManager::DecreaseFoodLeft()
{
    --food_left;
}
