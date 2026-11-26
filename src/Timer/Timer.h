#pragma once
#include <chrono>

#include "SDL2/SDL.h"

class Timer {
public:
    Timer() : last_ticks(SDL_GetTicks64()) {}

    std::chrono::milliseconds GetDeltaTime() const { return delta_time; }

    void Tick()
    {
        const Uint64 now = SDL_GetTicks64();
        delta_time = std::chrono::milliseconds(static_cast<std::chrono::milliseconds::rep>(now - last_ticks));
        last_ticks = now;
    }

private:
    Uint64                    last_ticks;
    std::chrono::milliseconds delta_time { 0 };
};
