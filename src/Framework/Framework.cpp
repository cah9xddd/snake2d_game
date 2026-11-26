// This is a personal academic project. Dear PVS-Studio, please check it.

// PVS-Studio Static Code Analyzer for C, C++, C#, and Java:
// https://pvs-studio.com
#include "Framework.h"

#include "GameManager/GameManager.h"

Framework::Framework(const char* game_title, int w, int h, bool fullscreen) :
    sdl_manager(std::make_unique<SDLManager>(game_title, w, h, fullscreen))
{
    if (!sdl_manager->IsInitialized()) { return; }

    SDL_Window*   window   = sdl_manager->GetWindow();
    SDL_Renderer* renderer = sdl_manager->GetRenderer();

    GameManager::GetInstance().RefreshSquareSize(window);

    ui_manager = std::make_unique<UIManager>(window, renderer);
    background = std::make_unique<Background>(renderer);
    field      = std::make_unique<Field>();
    snake      = std::make_unique<Snake>(renderer);
    food       = std::make_unique<Food>(renderer);

    timer       = Timer();
    init_failed = false;
    is_running  = true;
}

void Framework::HandleEvents()
{
    auto& gm = GameManager::GetInstance();

    SDL_Event event;
    while (SDL_PollEvent(&event))
    {
        ui_manager->ProcessEvent(event);

        switch (event.type)
        {
            case SDL_QUIT :
                is_running = false;
                break;
            case SDL_WINDOWEVENT :
                if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)
                {
                    gm.RefreshSquareSize(sdl_manager->GetWindow());
                }
                break;
            case SDL_KEYDOWN :
                if (event.key.repeat != 0) { break; }
                if (event.key.keysym.scancode == SDL_SCANCODE_ESCAPE)
                {
                    if (gm.GetGameState() == GameState::MainMenu) { is_running = false; }
                    else { gm.SetGameState(GameState::MainMenu); }
                }
                else if (event.key.keysym.scancode == SDL_SCANCODE_F1
                         && gm.GetGameState() != GameState::MainMenu)
                {
                    gm.SetGameState(GameState::NewGame);
                }
                break;
            default :
                break;
        }

        if (gm.GetGameState() == GameState::Playing) { snake->HandleInput(event); }
    }
}

void Framework::Update()
{
    auto& gm = GameManager::GetInstance();

    timer.Tick();
    const auto dt = timer.GetDeltaTime();

    switch (gm.GetGameState())
    {
        case GameState::Playing :
            snake->Update(dt);
            if (gm.GetGameState() != GameState::Playing) { break; }    // crashed
            if (snake->GetHeadCoordinates() == food->GetCoordinates()) { OnFoodEaten(); }
            food->Update(dt);
            break;
        case GameState::NewGame :
            StartNewGame();
            break;
        case GameState::Exit :
            is_running = false;
            break;
        default :
            break;
    }
}

void Framework::StartNewGame()
{
    auto& gm = GameManager::GetInstance();
    gm.RestartGame();
    snake->Create(gm.GetDifficulty());
    food->CreateNewFood();
    gm.SetGameState(GameState::Playing);
}

void Framework::OnFoodEaten()
{
    auto& gm = GameManager::GetInstance();

    gm.AddToScore(food->GetPoints());
    gm.DecreaseFoodLeft();
    if (gm.GetFoodLeft() == 0)
    {
        gm.SetGameState(GameState::Win);
        return;
    }

    if (food->GetFoodType() == FoodType::Reverse) { snake->Reverse(); }
    snake->Grow();
    if (!food->CreateNewFood()) { gm.SetGameState(GameState::Win); }
}

void Framework::Render()
{
    SDL_Renderer* renderer = sdl_manager->GetRenderer();

    ui_manager->PrepareUI();

    SDL_SetRenderDrawColor(renderer, 15, 15, 15, 255);
    SDL_RenderClear(renderer);

    if (GameManager::GetInstance().GetGameState() == GameState::MainMenu) { background->Render(renderer); }
    else
    {
        field->Render(renderer);
        food->Render(renderer);
        snake->Render(renderer);
    }

    ui_manager->RenderUI(renderer);
    SDL_RenderPresent(renderer);
}
