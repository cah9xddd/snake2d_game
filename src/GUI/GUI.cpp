// This is a personal academic project. Dear PVS-Studio, please check it.

// PVS-Studio Static Code Analyzer for C, C++, C#, and Java:
// https://pvs-studio.com
#include "GUI.h"

#include <string>

#include "imgui.h"

#include "GameManager/GameManager.h"

namespace {
constexpr ImGuiWindowFlags FIXED_WINDOW_FLAGS =
    ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings;

/// @brief draws text horizontally centered in the current window at height y
void CenteredText(const std::string& text, float y)
{
    const float text_width = ImGui::CalcTextSize(text.c_str()).x;
    ImGui::SetCursorPos(ImVec2((ImGui::GetWindowSize().x - text_width) * 0.5f, y));
    ImGui::TextUnformatted(text.c_str());
}

/// @brief draws a button horizontally centered in the current window at height
/// y
bool CenteredButton(const char* label, ImVec2 size, float y)
{
    ImGui::SetCursorPos(ImVec2((ImGui::GetWindowSize().x - size.x) * 0.5f, y));
    return ImGui::Button(label, size);
}
}    // namespace

void GUI::ShowScoreWindow()
{
    const ImVec2 viewport_size = ImGui::GetMainViewport()->WorkSize;

    // right 1/8 of the screen
    ImGui::SetNextWindowSize(ImVec2(viewport_size.x / 8.f, viewport_size.y));
    ImGui::SetNextWindowPos(ImVec2(viewport_size.x - viewport_size.x / 8.f, 0.f));
    ImGui::Begin("Score", nullptr, FIXED_WINDOW_FLAGS);

    const float center_y = ImGui::GetWindowSize().y * 0.5f;
    CenteredText("SCORE", center_y - ImGui::GetFontSize());
    CenteredText(std::to_string(GameManager::GetInstance().GetScore()), center_y);

    ImGui::End();
}

void GUI::ShowRestartWindow(bool is_win)
{
    const ImVec2 viewport_size = ImGui::GetMainViewport()->WorkSize;

    ImGui::SetNextWindowSize(ImVec2(viewport_size.x / 2.f, viewport_size.y / 2.f));
    ImGui::SetNextWindowPos(ImVec2(viewport_size.x / 4.f, viewport_size.y / 4.f));
    ImGui::Begin("Restart", nullptr, FIXED_WINDOW_FLAGS);

    const ImVec2 window_size = ImGui::GetWindowSize();
    const ImVec2 button_size = { window_size.x / 2.f, window_size.y / 5.f };
    const float  font_size   = ImGui::GetFontSize();

    CenteredText(is_win ? "YOU WIN!" : "GAME OVER", window_size.y * 0.06f);
    CenteredText("SCORE : " + std::to_string(GameManager::GetInstance().GetScore()),
                 window_size.y * 0.06f + font_size * 1.1f);

    if (CenteredButton("RESTART", button_size, window_size.y * 0.5f - button_size.y / 2.f))
    {
        GameManager::GetInstance().SetGameState(GameState::NewGame);
    }
    if (CenteredButton("EXIT", button_size, window_size.y * 0.5f + button_size.y / 1.5f))
    {
        GameManager::GetInstance().SetGameState(GameState::Exit);
    }

    ImGui::End();
}

void GUI::ShowMainMenu()
{
    auto&        gm            = GameManager::GetInstance();
    const ImVec2 viewport_size = ImGui::GetMainViewport()->WorkSize;

    ImGui::SetNextWindowSize(viewport_size);
    ImGui::SetNextWindowPos(ImVec2(0.f, 0.f));
    ImGui::Begin("MainMenu", nullptr, FIXED_WINDOW_FLAGS);

    bool check_easy   = gm.GetDifficulty() == Difficulty::Easy;
    bool check_normal = gm.GetDifficulty() == Difficulty::Normal;
    bool check_hard   = gm.GetDifficulty() == Difficulty::Hard;

    const float checkbox_y   = viewport_size.y * 0.45f;
    const float normal_width = ImGui::CalcTextSize("NORMAL").x;

    ImGui::SetCursorPos(ImVec2(viewport_size.x * 0.30f, checkbox_y));
    if (ImGui::Checkbox("EASY", &check_easy)) { gm.SetDifficulty(Difficulty::Easy); }

    ImGui::SetCursorPos(ImVec2(viewport_size.x * 0.5f - normal_width / 2.f, checkbox_y));
    if (ImGui::Checkbox("NORMAL", &check_normal)) { gm.SetDifficulty(Difficulty::Normal); }

    ImGui::SetCursorPos(ImVec2(viewport_size.x * 0.5f + normal_width, checkbox_y));
    if (ImGui::Checkbox("HARD", &check_hard)) { gm.SetDifficulty(Difficulty::Hard); }

    const ImVec2 button_size = { viewport_size.x / 4.f, viewport_size.y / 8.f };
    const float  play_y      = viewport_size.y * 0.6f;

    if (CenteredButton("PLAY", button_size, play_y)) { gm.SetGameState(GameState::NewGame); }
    if (CenteredButton("EXIT", button_size, play_y + button_size.y * 1.5f))
    {
        gm.SetGameState(GameState::Exit);
    }

    ImGui::End();
}
