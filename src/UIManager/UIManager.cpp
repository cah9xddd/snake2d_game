#include "UIManager.h"

#include "imgui.h"
#include "imgui_impl_sdl2.h"
#include "imgui_impl_sdlrenderer2.h"

#include "GUI/GUI.h"
#include "GameManager/GameManager.h"
#include "Resources/Resources.h"

UIManager::UIManager(SDL_Window* window, SDL_Renderer* renderer)
{
#ifdef SDL_HINT_IME_SHOW_UI
    SDL_SetHint(SDL_HINT_IME_SHOW_UI, "1");
#endif

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io    = ImGui::GetIO();
    io.IniFilename = nullptr;    // don't leave imgui.ini next to the game

    ImGui::StyleColorsClassic();
    ImGui::GetStyle().WindowBorderSize = 0.f;

    // font size proportional to window height
    int width  = 0;
    int height = 0;
    SDL_GetWindowSize(window, &width, &height);
    const std::string font_path = AssetPath("fonts/OpenSans-Regular.ttf");
    if (io.Fonts->AddFontFromFileTTF(font_path.c_str(), static_cast<float>(height) / 15.f) == nullptr)
    {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Failed to load font '%s'", font_path.c_str());
        io.Fonts->AddFontDefault();
    }

    ImGui_ImplSDL2_InitForSDLRenderer(window, renderer);
    ImGui_ImplSDLRenderer2_Init(renderer);
}

UIManager::~UIManager()
{
    ImGui_ImplSDLRenderer2_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();
}

void UIManager::ProcessEvent(const SDL_Event& event)
{
    ImGui_ImplSDL2_ProcessEvent(&event);
}

void UIManager::PrepareUI()
{
    ImGui_ImplSDLRenderer2_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();

    switch (GameManager::GetInstance().GetGameState())
    {
        case GameState::MainMenu :
            GUI::ShowMainMenu();
            break;
        case GameState::Playing :
            GUI::ShowScoreWindow();
            break;
        case GameState::Lose :
            GUI::ShowScoreWindow();
            GUI::ShowRestartWindow(false);
            break;
        case GameState::Win :
            GUI::ShowScoreWindow();
            GUI::ShowRestartWindow(true);
            break;
        default :
            break;
    }
    ImGui::Render();
}

void UIManager::RenderUI(SDL_Renderer* renderer)
{
    ImGui_ImplSDLRenderer2_RenderDrawData(ImGui::GetDrawData(), renderer);
}
