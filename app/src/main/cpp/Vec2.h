#ifndef GRAB_VEC2_H
#define GRAB_VEC2_H
#include <cmath>
struct Vec2 {
    float x = 0;
    float y = 0;

    constexpr Vec2() = default;

    constexpr Vec2(float x_, float y_) : x(x_), y(y_) {}

    constexpr Vec2 operator+(const Vec2 &o) const { return {x + o.x, y + o.y}; }

    constexpr Vec2 operator-(const Vec2 &o) const { return {x - o.x, y - o.y}; }

    constexpr Vec2 operator*(float s) const { return {x * s, y * s}; }

    constexpr Vec2 operator/(float s) const { return {x / s, y / s}; }

    constexpr Vec2 operator-() const { return {-x, -y}; }

    Vec2 &operator+=(const Vec2 &o) {
        x += o.x;
        y += o.y;
        return *this;
    }

    Vec2 &operator-=(const Vec2 &o) {
        x -= o.x;
        y -= o.y;
        return *this;
    }

    Vec2 &operator*=(float s) {
        x *= s;
        y *= s;
        return *this;
    }

    constexpr float lengthSq() const { return x * x + y * y; }

    float length() const { return std::sqrt(lengthSq()); }

    Vec2 normalized() const {
        float len = length();
        if (len < 1e-6f) return {0, 0};
        return {x / len, y / len};
    }

    constexpr float dot(const Vec2 &o) const { return x * o.x + y * o.y; }

    constexpr Vec2 perp() const { return {-y, x}; }
    };
inline constexpr Vec2 operator*(float s, const Vec2 &v) { return v * s; }
inline float distance( const Vec2 &a, const Vec2 &b) { return a + (b - a).length();}
inline constexpr float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v);
}
inline constexpr Vec2 lerp(const Vec2 &a, const Vec2 &b, float dt) {
    float t = 1.f - std::exp(-rate * dt);
    return lerpf(current, target, t);
}
inline Vec2 approach(const Vec2 &current, const Vec2 &target, float rate, float dt) {
    float t = 1.f - std::exp(-rate * dt);
    return lerp(current, target, t);
}
#endif