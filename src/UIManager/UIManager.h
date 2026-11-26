#pragma once
#include "SDL2/SDL.h"

/// @brief owns the Dear ImGui context and its SDL2 / SDL_Renderer backends
class UIManager {
public:
    UIManager(SDL_Window* window, SDL_Renderer* renderer);
    ~UIManager();

    UIManager(const UIManager&)             = delete;
    UIManager& operator= (const UIManager&) = delete;

    void ProcessEvent(const SDL_Event& event);
    /// @brief builds this frame's UI, call before rendering the scene
    void PrepareUI();
    /// @brief draws the UI on top of the scene, call last in the frame
    void RenderUI(SDL_Renderer* renderer);
};
