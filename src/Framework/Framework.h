// This is a personal academic project. Dear PVS-Studio, please check it.

// PVS-Studio Static Code Analyzer for C, C++, C#, and Java:
// https://pvs-studio.com
#pragma once
#include <memory>

#include "GameObject/Background/Background.h"
#include "GameObject/Field/Field.h"
#include "GameObject/Food/Food.h"
#include "GameObject/Snake/Snake.h"
#include "SDLManager/SDLManager.h"
#include "Timer/Timer.h"
#include "UIManager/UIManager.h"

class Framework {
public:
    Framework(const char* game_title, int w, int h, bool fullscreen);

    void HandleEvents();
    void Update();
    void Render();

    bool Running() const { return is_running; }

    bool InitFailed() const { return init_failed; }

private:
    void StartNewGame();
    void OnFoodEaten();

    bool is_running  = false;
    bool init_failed = true;

    // Members are destroyed in reverse order: textures and UI go away
    // before the renderer and SDL itself, so keep sdl_manager first.
    std::unique_ptr<SDLManager> sdl_manager;
    std::unique_ptr<UIManager>  ui_manager;

    Timer timer;

    std::unique_ptr<Background> background;
    std::unique_ptr<Field>      field;
    std::unique_ptr<Snake>      snake;
    std::unique_ptr<Food>       food;
};
