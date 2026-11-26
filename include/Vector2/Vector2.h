#pragma once
#include <cmath>
#include <ostream>

template<typename T>
struct Vector2 {
    T x {};
    T y {};

    constexpr Vector2() = default;

    constexpr Vector2(T xx, T yy) : x(xx), y(yy) {}

    T GetLength() const { return static_cast<T>(std::sqrt(x * x + y * y)); }

    friend constexpr Vector2 operator+ (Vector2 a, Vector2 b) { return { a.x + b.x, a.y + b.y }; }

    friend constexpr Vector2 operator- (Vector2 a, Vector2 b) { return { a.x - b.x, a.y - b.y }; }

    friend constexpr Vector2 operator* (Vector2 a, T s) { return { a.x * s, a.y * s }; }

    friend constexpr Vector2 operator/ (Vector2 a, T s) { return { a.x / s, a.y / s }; }

    friend constexpr bool operator== (const Vector2& a, const Vector2& b) = default;

    friend std::ostream& operator<< (std::ostream& out, const Vector2& v) { return out << v.x << '/' << v.y; }
};
