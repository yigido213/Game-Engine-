#pragma once

#include "ge/core/Vec.h"

namespace ge {

/// Birim kuaterniyon (x, y, z, w). Rotasyonlar icin kullanilir.
struct Quat {
    f32 x = 0.0f;
    f32 y = 0.0f;
    f32 z = 0.0f;
    f32 w = 1.0f;

    [[nodiscard]] static constexpr Quat identity() { return {}; }

    /// `axis` birim uzunlukta olmali; `angleRad` radyan, sag el kuralina gore.
    [[nodiscard]] static inline Quat fromAxisAngle(const Vec3& axis, f32 angleRad) {
        const f32 half = angleRad * 0.5f;
        const f32 s    = std::sin(half);
        return {axis.x * s, axis.y * s, axis.z * s, std::cos(half)};
    }

    friend constexpr bool operator==(const Quat&, const Quat&) = default;
};

[[nodiscard]] constexpr f32 dot(const Quat& a, const Quat& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

[[nodiscard]] inline Quat normalize(const Quat& q) {
    const f32 len = std::sqrt(dot(q, q));
    if (len < kEpsilon) {
        return Quat::identity();
    }
    return {q.x / len, q.y / len, q.z / len, q.w / len};
}

[[nodiscard]] constexpr Quat conjugate(const Quat& q) { return {-q.x, -q.y, -q.z, q.w}; }

/// Hamilton carpimi: (a * b) once b, sonra a rotasyonunu uygular.
[[nodiscard]] constexpr Quat operator*(const Quat& a, const Quat& b) {
    return {
        a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
        a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
        a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
        a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z,
    };
}

/// Vektoru kuaterniyonla dondurur.
[[nodiscard]] constexpr Vec3 rotate(const Quat& q, const Vec3& v) {
    const Vec3 qv{q.x, q.y, q.z};
    const Vec3 t = cross(qv, v) * 2.0f;
    return v + t * q.w + cross(qv, t);
}

/// Kuresel dogrusal interpolasyon (en kisa yoldan).
[[nodiscard]] inline Quat slerp(const Quat& a, Quat b, f32 t) {
    f32 cosTheta = dot(a, b);
    if (cosTheta < 0.0f) {
        b        = {-b.x, -b.y, -b.z, -b.w};
        cosTheta = -cosTheta;
    }
    if (cosTheta > 0.9995f) {
        // Cok yakin: dogrusal interpolasyon + normalize
        return normalize(Quat{lerp(a.x, b.x, t), lerp(a.y, b.y, t), lerp(a.z, b.z, t), lerp(a.w, b.w, t)});
    }
    const f32 theta = std::acos(cosTheta);
    const f32 sinT  = std::sin(theta);
    const f32 wa    = std::sin((1.0f - t) * theta) / sinT;
    const f32 wb    = std::sin(t * theta) / sinT;
    return {a.x * wa + b.x * wb, a.y * wa + b.y * wb, a.z * wa + b.z * wb, a.w * wa + b.w * wb};
}

} // namespace ge
