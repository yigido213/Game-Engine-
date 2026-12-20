#pragma once

#include "ge/core/Types.h"

#include <cmath>

namespace ge {

inline constexpr f32 kPi      = 3.14159265358979323846f;
inline constexpr f32 kEpsilon = 1e-6f;

[[nodiscard]] constexpr f32 radians(f32 deg) { return deg * (kPi / 180.0f); }
[[nodiscard]] constexpr f32 degrees(f32 rad) { return rad * (180.0f / kPi); }
[[nodiscard]] constexpr f32 lerp(f32 a, f32 b, f32 t) { return a + (b - a) * t; }

// ------------------------------------------------------------------ Vec2
struct Vec2 {
    f32 x = 0.0f;
    f32 y = 0.0f;

    constexpr Vec2& operator+=(const Vec2& o) { x += o.x; y += o.y; return *this; }
    constexpr Vec2& operator-=(const Vec2& o) { x -= o.x; y -= o.y; return *this; }
    constexpr Vec2& operator*=(f32 s) { x *= s; y *= s; return *this; }
    constexpr Vec2& operator/=(f32 s) { x /= s; y /= s; return *this; }
    friend constexpr bool operator==(const Vec2&, const Vec2&) = default;
};

[[nodiscard]] constexpr Vec2 operator+(Vec2 a, const Vec2& b) { return a += b; }
[[nodiscard]] constexpr Vec2 operator-(Vec2 a, const Vec2& b) { return a -= b; }
[[nodiscard]] constexpr Vec2 operator-(const Vec2& a) { return {-a.x, -a.y}; }
[[nodiscard]] constexpr Vec2 operator*(Vec2 a, f32 s) { return a *= s; }
[[nodiscard]] constexpr Vec2 operator*(f32 s, Vec2 a) { return a *= s; }
[[nodiscard]] constexpr Vec2 operator/(Vec2 a, f32 s) { return a /= s; }
[[nodiscard]] constexpr f32 dot(const Vec2& a, const Vec2& b) { return a.x * b.x + a.y * b.y; }
[[nodiscard]] constexpr f32 lengthSq(const Vec2& a) { return dot(a, a); }
[[nodiscard]] inline f32 length(const Vec2& a) { return std::sqrt(lengthSq(a)); }
/// Uzunlugu 0'a cok yakinsa sifir vektor dondurur.
[[nodiscard]] inline Vec2 normalize(const Vec2& a) {
    const f32 len = length(a);
    return len < kEpsilon ? Vec2{} : a / len;
}

// ------------------------------------------------------------------ Vec3
struct Vec3 {
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;

    constexpr Vec3& operator+=(const Vec3& o) { x += o.x; y += o.y; z += o.z; return *this; }
    constexpr Vec3& operator-=(const Vec3& o) { x -= o.x; y -= o.y; z -= o.z; return *this; }
    constexpr Vec3& operator*=(f32 s) { x *= s; y *= s; z *= s; return *this; }
    constexpr Vec3& operator/=(f32 s) { x /= s; y /= s; z /= s; return *this; }
    friend constexpr bool operator==(const Vec3&, const Vec3&) = default;
};

[[nodiscard]] constexpr Vec3 operator+(Vec3 a, const Vec3& b) { return a += b; }
[[nodiscard]] constexpr Vec3 operator-(Vec3 a, const Vec3& b) { return a -= b; }
[[nodiscard]] constexpr Vec3 operator-(const Vec3& a) { return {-a.x, -a.y, -a.z}; }
[[nodiscard]] constexpr Vec3 operator*(Vec3 a, f32 s) { return a *= s; }
[[nodiscard]] constexpr Vec3 operator*(f32 s, Vec3 a) { return a *= s; }
[[nodiscard]] constexpr Vec3 operator/(Vec3 a, f32 s) { return a /= s; }
[[nodiscard]] constexpr f32 dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
[[nodiscard]] constexpr Vec3 cross(const Vec3& a, const Vec3& b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
[[nodiscard]] constexpr f32 lengthSq(const Vec3& a) { return dot(a, a); }
[[nodiscard]] inline f32 length(const Vec3& a) { return std::sqrt(lengthSq(a)); }
/// Uzunlugu 0'a cok yakinsa sifir vektor dondurur.
[[nodiscard]] inline Vec3 normalize(const Vec3& a) {
    const f32 len = length(a);
    return len < kEpsilon ? Vec3{} : a / len;
}
[[nodiscard]] constexpr Vec3 lerp(const Vec3& a, const Vec3& b, f32 t) { return a + (b - a) * t; }

// ------------------------------------------------------------------ Vec4
struct Vec4 {
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;
    f32 w = 0.0f;

    constexpr Vec4& operator+=(const Vec4& o) { x += o.x; y += o.y; z += o.z; w += o.w; return *this; }
    constexpr Vec4& operator-=(const Vec4& o) { x -= o.x; y -= o.y; z -= o.z; w -= o.w; return *this; }
    constexpr Vec4& operator*=(f32 s) { x *= s; y *= s; z *= s; w *= s; return *this; }
    constexpr Vec4& operator/=(f32 s) { x /= s; y /= s; z /= s; w /= s; return *this; }
    friend constexpr bool operator==(const Vec4&, const Vec4&) = default;
};

[[nodiscard]] constexpr Vec4 operator+(Vec4 a, const Vec4& b) { return a += b; }
[[nodiscard]] constexpr Vec4 operator-(Vec4 a, const Vec4& b) { return a -= b; }
[[nodiscard]] constexpr Vec4 operator*(Vec4 a, f32 s) { return a *= s; }
[[nodiscard]] constexpr Vec4 operator*(f32 s, Vec4 a) { return a *= s; }
[[nodiscard]] constexpr Vec4 operator/(Vec4 a, f32 s) { return a /= s; }
[[nodiscard]] constexpr f32 dot(const Vec4& a, const Vec4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

} // namespace ge
