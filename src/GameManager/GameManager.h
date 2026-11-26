// This is a personal academic project. Dear PVS-Studio, please check it.

// PVS-Studio Static Code Analyzer for C, C++, C#, and Java:
// https://pvs-studio.com
#pragma once
#include <array>
#include <vector>

#include "SDL2/SDL.h"

#include "Vector2/Vector2.h"

enum class GameState {
    MainMenu,
    Playing,
    Lose,
    Win,
    NewGame,
    Exit,
};

// time in milliseconds between snake steps
enum class Difficulty {
    Easy   = 200,
    Normal = 150,
    Hard   = 100,
};

enum class Cell {
    Empty,
    Snake,
    Food,
};

class GameManager {
public:
    static GameManager& GetInstance();

    GameManager(const GameManager&)             = delete;
    GameManager& operator= (const GameManager&) = delete;

    static constexpr int SIZE_X       = 28;
    static constexpr int SIZE_Y       = 18;
    static constexpr int START_LENGTH = 3;

    static bool IsInside(Vector2<int> square);

    void                      SetSquare(Vector2<int> square, Cell value);
    Cell                      GetSquare(Vector2<int> square) const;
    std::vector<Vector2<int>> GetEmptySquares() const;

    Vector2<float> GetSquareSize() const;
    void           RefreshSquareSize(SDL_Window* window);

    void RestartGame();

    Difficulty GetDifficulty() const;
    void       SetDifficulty(Difficulty new_difficulty);

    GameState GetGameState() const;
    void      SetGameState(GameState new_game_state);

    int  GetScore() const;
    void AddToScore(int num);

    int  GetFoodLeft() const;
    void DecreaseFoodLeft();

private:
    GameManager()  = default;
    ~GameManager() = default;

    Difficulty difficulty = Difficulty::Normal;
    GameState  game_state = GameState::MainMenu;

    int score     = 0;
    int food_left = SIZE_X * SIZE_Y - START_LENGTH;

    Vector2<float> square_size;

    std::array<std::array<Cell, SIZE_Y>, SIZE_X> field {};
};
