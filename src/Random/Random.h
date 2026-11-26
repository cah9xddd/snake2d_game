#pragma once
#include <chrono>
#include <random>

inline std::mt19937& Rng()
{
    // random_device alone may be deterministic on some toolchains, so mix in the
    // clock
    static std::mt19937 rng { std::random_device {}()
                              ^ static_cast<unsigned>(
                                  std::chrono::steady_clock::now().time_since_epoch().count()) };
    return rng;
}

/// @return random integer in [min, max]
inline int RandomInt(int min, int max)
{
    return std::uniform_int_distribution<int> { min, max }(Rng());
}
