#pragma once

#include "ge/core/Quat.h"
#include "ge/core/Vec.h"

namespace ge {

/// 4x4 matris, **sutun-oncelikli** (column-major) saklanir: eleman(satir r, sutun c) = m[c * 4 + r].
///
/// Konvansiyonlar (Vulkan icin):
///  - Sag el koordinat sistemi, kamera -Z'ye bakar, +Y yukari (dunya/view uzayi).
///  - Projeksiyon: clip derinligi [0, 1], clip-space Y asagi dogru (Vulkan). Yani projeksiyon
///    matrislerinde Y zaten cevrilmistir; ayrica "proj[1][1] *= -1" yapma.
///  - Vektorler sutun vektordur: v' = M * v. Bilesim: (A * B) once B, sonra A'yi uygular.
struct Mat4 {
    f32 m[16] = {};

    [[nodiscard]] static constexpr Mat4 identity() {
        Mat4 r;
        r.m[0]  = 1.0f;
        r.m[5]  = 1.0f;
        r.m[10] = 1.0f;
        r.m[15] = 1.0f;
        return r;
    }

    [[nodiscard]] constexpr f32  at(u32 row, u32 col) const { return m[col * 4 + row]; }
    [[nodiscard]] constexpr f32& at(u32 row, u32 col) { return m[col * 4 + row]; }
};

[[nodiscard]] constexpr Mat4 operator*(const Mat4& a, const Mat4& b) {
    Mat4 r;
    for (u32 c = 0; c < 4; ++c) {
        for (u32 row = 0; row < 4; ++row) {
            f32 sum = 0.0f;
            for (u32 k = 0; k < 4; ++k) {
                sum += a.m[k * 4 + row] * b.m[c * 4 + k];
            }
            r.m[c * 4 + row] = sum;
        }
    }
    return r;
}

[[nodiscard]] constexpr Vec4 operator*(const Mat4& a, const Vec4& v) {
    return {
        a.m[0] * v.x + a.m[4] * v.y + a.m[8] * v.z + a.m[12] * v.w,
        a.m[1] * v.x + a.m[5] * v.y + a.m[9] * v.z + a.m[13] * v.w,
        a.m[2] * v.x + a.m[6] * v.y + a.m[10] * v.z + a.m[14] * v.w,
        a.m[3] * v.x + a.m[7] * v.y + a.m[11] * v.z + a.m[15] * v.w,
    };
}

/// Noktayi donusturur (w = 1, perspektif bolmesi YOK; affine matrisler icin).
[[nodiscard]] constexpr Vec3 transformPoint(const Mat4& a, const Vec3& p) {
    const Vec4 r = a * Vec4{p.x, p.y, p.z, 1.0f};
    return {r.x, r.y, r.z};
}

/// Yonu donusturur (w = 0; oteleme etkilemez).
[[nodiscard]] constexpr Vec3 transformDirection(const Mat4& a, const Vec3& d) {
    const Vec4 r = a * Vec4{d.x, d.y, d.z, 0.0f};
    return {r.x, r.y, r.z};
}

[[nodiscard]] constexpr Mat4 translate(const Vec3& t) {
    Mat4 r  = Mat4::identity();
    r.m[12] = t.x;
    r.m[13] = t.y;
    r.m[14] = t.z;
    return r;
}

[[nodiscard]] constexpr Mat4 scale(const Vec3& s) {
    Mat4 r  = Mat4::identity();
    r.m[0]  = s.x;
    r.m[5]  = s.y;
    r.m[10] = s.z;
    return r;
}

/// Birim kuaterniyondan rotasyon matrisi.
[[nodiscard]] constexpr Mat4 toMat4(const Quat& q) {
    const f32 xx = q.x * q.x;
    const f32 yy = q.y * q.y;
    const f32 zz = q.z * q.z;
    const f32 xy = q.x * q.y;
    const f32 xz = q.x * q.z;
    const f32 yz = q.y * q.z;
    const f32 wx = q.w * q.x;
    const f32 wy = q.w * q.y;
    const f32 wz = q.w * q.z;

    Mat4 r  = Mat4::identity();
    r.m[0]  = 1.0f - 2.0f * (yy + zz);
    r.m[1]  = 2.0f * (xy + wz);
    r.m[2]  = 2.0f * (xz - wy);
    r.m[4]  = 2.0f * (xy - wz);
    r.m[5]  = 1.0f - 2.0f * (xx + zz);
    r.m[6]  = 2.0f * (yz + wx);
    r.m[8]  = 2.0f * (xz + wy);
    r.m[9]  = 2.0f * (yz - wx);
    r.m[10] = 1.0f - 2.0f * (xx + yy);
    return r;
}

/// Translate * Rotate * Scale (TRS) bilesimi.
[[nodiscard]] constexpr Mat4 compose(const Vec3& t, const Quat& r, const Vec3& s) {
    return translate(t) * toMat4(r) * scale(s);
}

[[nodiscard]] constexpr Mat4 transpose(const Mat4& a) {
    Mat4 r;
    for (u32 c = 0; c < 4; ++c) {
        for (u32 row = 0; row < 4; ++row) {
            r.m[row * 4 + c] = a.m[c * 4 + row];
        }
    }
    return r;
}

/// Genel 4x4 ters matris. Matris tersinir degilse (det ~ 0) birim matris dondurur.
[[nodiscard]] inline Mat4 inverse(const Mat4& a) {
    const f32* m = a.m;
    f32        inv[16];

    inv[0]  = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] +
              m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
    inv[4]  = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] -
              m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
    inv[8]  = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] +
              m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
    inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] -
              m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
    inv[1]  = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] -
              m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
    inv[5]  = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] +
              m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
    inv[9]  = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] -
              m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
    inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] +
              m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
    inv[2]  = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] +
              m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
    inv[6]  = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] -
              m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
    inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] +
              m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
    inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] -
              m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
    inv[3]  = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] -
              m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
    inv[7]  = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] +
              m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
    inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] -
              m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
    inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] +
              m[8] * m[1] * m[6] - m[8] * m[2] * m[5];

    const f32 det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
    if (std::fabs(det) < 1e-12f) {
        return Mat4::identity();
    }
    const f32 invDet = 1.0f / det;
    Mat4      r;
    for (u32 i = 0; i < 16; ++i) {
        r.m[i] = inv[i] * invDet;
    }
    return r;
}

/// Sag el kamera (-Z'ye bakar) icin view matrisi.
[[nodiscard]] inline Mat4 lookAt(const Vec3& eye, const Vec3& target, const Vec3& up) {
    const Vec3 f = normalize(target - eye);
    const Vec3 s = normalize(cross(f, up));
    const Vec3 u = cross(s, f);

    Mat4 r  = Mat4::identity();
    r.m[0]  = s.x;
    r.m[4]  = s.y;
    r.m[8]  = s.z;
    r.m[1]  = u.x;
    r.m[5]  = u.y;
    r.m[9]  = u.z;
    r.m[2]  = -f.x;
    r.m[6]  = -f.y;
    r.m[10] = -f.z;
    r.m[12] = -dot(s, eye);
    r.m[13] = -dot(u, eye);
    r.m[14] = dot(f, eye);
    return r;
}

/// Vulkan perspektif projeksiyonu (sag el, derinlik [0,1], Y asagi).
/// `fovYRad`: dikey gorus acisi (radyan).
[[nodiscard]] inline Mat4 perspective(f32 fovYRad, f32 aspect, f32 zNear, f32 zFar) {
    const f32 f = 1.0f / std::tan(fovYRad * 0.5f);
    Mat4      r;
    r.m[0]  = f / aspect;
    r.m[5]  = -f;
    r.m[10] = zFar / (zNear - zFar);
    r.m[11] = -1.0f;
    r.m[14] = (zFar * zNear) / (zNear - zFar);
    return r;
}

/// Vulkan ortografik projeksiyon (sag el, derinlik [0,1], Y asagi).
[[nodiscard]] inline Mat4 orthographic(f32 left, f32 right, f32 bottom, f32 top, f32 zNear, f32 zFar) {
    Mat4 r  = Mat4::identity();
    r.m[0]  = 2.0f / (right - left);
    r.m[5]  = -2.0f / (top - bottom);
    r.m[10] = -1.0f / (zFar - zNear);
    r.m[12] = -(right + left) / (right - left);
    r.m[13] = (top + bottom) / (top - bottom);
    r.m[14] = -zNear / (zFar - zNear);
    return r;
}

} // namespace ge
