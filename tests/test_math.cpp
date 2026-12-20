#include "TestFramework.h"

#include "ge/core/Math.h"

#include <cmath>

namespace {

bool approx(ge::f32 a, ge::f32 b, ge::f32 eps = 1e-4f) { return std::fabs(a - b) <= eps; }

bool approx(const ge::Vec3& a, const ge::Vec3& b, ge::f32 eps = 1e-4f) {
    return approx(a.x, b.x, eps) && approx(a.y, b.y, eps) && approx(a.z, b.z, eps);
}

bool approx(const ge::Mat4& a, const ge::Mat4& b, ge::f32 eps = 1e-4f) {
    for (ge::u32 i = 0; i < 16; ++i) {
        if (!approx(a.m[i], b.m[i], eps)) {
            return false;
        }
    }
    return true;
}

} // namespace

GE_TEST(vec3_basic_ops) {
    const ge::Vec3 a{1.0f, 2.0f, 3.0f};
    const ge::Vec3 b{4.0f, -5.0f, 6.0f};
    GE_CHECK((a + b) == (ge::Vec3{5.0f, -3.0f, 9.0f}));
    GE_CHECK((b - a) == (ge::Vec3{3.0f, -7.0f, 3.0f}));
    GE_CHECK((a * 2.0f) == (ge::Vec3{2.0f, 4.0f, 6.0f}));
    GE_CHECK(approx(ge::dot(a, b), 12.0f));
    GE_CHECK(approx(ge::length(ge::Vec3{3.0f, 4.0f, 0.0f}), 5.0f));
}

GE_TEST(vec3_cross_and_normalize) {
    const ge::Vec3 x{1.0f, 0.0f, 0.0f};
    const ge::Vec3 y{0.0f, 1.0f, 0.0f};
    GE_CHECK(approx(ge::cross(x, y), ge::Vec3{0.0f, 0.0f, 1.0f}));
    GE_CHECK(approx(ge::length(ge::normalize(ge::Vec3{3.0f, -4.0f, 12.0f})), 1.0f));
    GE_CHECK(ge::normalize(ge::Vec3{}) == ge::Vec3{});
}

GE_TEST(mat4_identity_and_mul) {
    const ge::Mat4 id = ge::Mat4::identity();
    const ge::Mat4 t  = ge::translate({1.0f, 2.0f, 3.0f});
    GE_CHECK(approx(id * t, t));
    GE_CHECK(approx(t * id, t));
}

GE_TEST(mat4_translate_scale_point) {
    const ge::Vec3 p{1.0f, 1.0f, 1.0f};
    GE_CHECK(approx(ge::transformPoint(ge::translate({1.0f, 2.0f, 3.0f}), p), ge::Vec3{2.0f, 3.0f, 4.0f}));
    GE_CHECK(approx(ge::transformDirection(ge::translate({1.0f, 2.0f, 3.0f}), p), p));
    GE_CHECK(approx(ge::transformPoint(ge::scale({2.0f, 3.0f, 4.0f}), p), ge::Vec3{2.0f, 3.0f, 4.0f}));
    // (T * S): once scale sonra translate
    const ge::Mat4 ts = ge::translate({10.0f, 0.0f, 0.0f}) * ge::scale({2.0f, 2.0f, 2.0f});
    GE_CHECK(approx(ge::transformPoint(ts, p), ge::Vec3{12.0f, 2.0f, 2.0f}));
}

GE_TEST(mat4_transpose_twice_is_same) {
    const ge::Mat4 a = ge::compose({1.0f, 2.0f, 3.0f},
                                   ge::Quat::fromAxisAngle({0.0f, 1.0f, 0.0f}, 0.7f),
                                   {1.0f, 2.0f, 3.0f});
    GE_CHECK(approx(ge::transpose(ge::transpose(a)), a));
}

GE_TEST(mat4_inverse_roundtrip) {
    const ge::Vec3 axis = ge::normalize(ge::Vec3{1.0f, 2.0f, -0.5f});
    const ge::Mat4 a    = ge::compose({1.0f, -2.0f, 3.0f}, ge::Quat::fromAxisAngle(axis, 0.9f), {2.0f, 3.0f, 4.0f});
    const ge::Mat4 inv  = ge::inverse(a);
    GE_CHECK(approx(a * inv, ge::Mat4::identity(), 1e-3f));
    GE_CHECK(approx(inv * a, ge::Mat4::identity(), 1e-3f));

    const ge::Vec3 p{0.5f, -1.5f, 2.0f};
    GE_CHECK(approx(ge::transformPoint(inv, ge::transformPoint(a, p)), p, 1e-3f));
}

GE_TEST(mat4_inverse_singular_returns_identity) {
    const ge::Mat4 zero;
    GE_CHECK(approx(ge::inverse(zero), ge::Mat4::identity()));
}

GE_TEST(quat_rotates_x_to_y_about_z) {
    const ge::Quat q = ge::Quat::fromAxisAngle({0.0f, 0.0f, 1.0f}, ge::radians(90.0f));
    GE_CHECK(approx(ge::rotate(q, {1.0f, 0.0f, 0.0f}), ge::Vec3{0.0f, 1.0f, 0.0f}));
}

GE_TEST(quat_matches_matrix) {
    const ge::Quat q = ge::Quat::fromAxisAngle(ge::normalize(ge::Vec3{1.0f, 1.0f, 0.0f}), 1.1f);
    const ge::Vec3 v{0.3f, -2.0f, 1.5f};
    GE_CHECK(approx(ge::rotate(q, v), ge::transformDirection(ge::toMat4(q), v)));
}

GE_TEST(quat_multiply_composes) {
    const ge::Quat a = ge::Quat::fromAxisAngle({0.0f, 0.0f, 1.0f}, 0.6f);
    const ge::Quat b = ge::Quat::fromAxisAngle({1.0f, 0.0f, 0.0f}, -0.4f);
    const ge::Vec3 v{1.0f, 2.0f, 3.0f};
    // (a * b): once b, sonra a
    GE_CHECK(approx(ge::rotate(a * b, v), ge::rotate(a, ge::rotate(b, v))));
}

GE_TEST(quat_slerp_halfway) {
    const ge::Quat end = ge::Quat::fromAxisAngle({0.0f, 0.0f, 1.0f}, ge::radians(90.0f));
    const ge::Quat mid = ge::slerp(ge::Quat::identity(), end, 0.5f);
    const ge::f32  c   = std::sqrt(0.5f);
    GE_CHECK(approx(ge::rotate(mid, {1.0f, 0.0f, 0.0f}), ge::Vec3{c, c, 0.0f}));
}

GE_TEST(perspective_depth_range_and_y_down) {
    const ge::Mat4 p = ge::perspective(ge::radians(90.0f), 1.0f, 0.1f, 100.0f);

    const ge::Vec4 nearClip = p * ge::Vec4{0.0f, 0.0f, -0.1f, 1.0f};
    GE_CHECK(approx(nearClip.z / nearClip.w, 0.0f, 1e-4f));

    const ge::Vec4 farClip = p * ge::Vec4{0.0f, 0.0f, -100.0f, 1.0f};
    GE_CHECK(approx(farClip.z / farClip.w, 1.0f, 1e-4f));

    // fov 90: (0, 1, -1) ekranin ust kenarinda; Vulkan'da ust = ndc y -1
    const ge::Vec4 top = p * ge::Vec4{0.0f, 1.0f, -1.0f, 1.0f};
    GE_CHECK(approx(top.y / top.w, -1.0f, 1e-4f));
}

GE_TEST(orthographic_maps_to_vulkan_clip) {
    const ge::Mat4 o = ge::orthographic(-2.0f, 2.0f, -1.0f, 1.0f, 0.1f, 10.0f);

    const ge::Vec4 nearP = o * ge::Vec4{2.0f, 1.0f, -0.1f, 1.0f};   // sag, ust, yakin
    GE_CHECK(approx(nearP.x, 1.0f));
    GE_CHECK(approx(nearP.y, -1.0f));   // ust = -1 (Y asagi)
    GE_CHECK(approx(nearP.z, 0.0f));

    const ge::Vec4 farP = o * ge::Vec4{-2.0f, -1.0f, -10.0f, 1.0f}; // sol, alt, uzak
    GE_CHECK(approx(farP.x, -1.0f));
    GE_CHECK(approx(farP.y, 1.0f));
    GE_CHECK(approx(farP.z, 1.0f));
}

GE_TEST(lookat_places_target_in_front) {
    const ge::Mat4 v = ge::lookAt({0.0f, 0.0f, 5.0f}, {0.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f});
    GE_CHECK(approx(ge::transformPoint(v, {0.0f, 0.0f, 0.0f}), ge::Vec3{0.0f, 0.0f, -5.0f}));
    GE_CHECK(approx(ge::transformPoint(v, {0.0f, 0.0f, 5.0f}), ge::Vec3{0.0f, 0.0f, 0.0f}));
    GE_CHECK(approx(ge::transformPoint(v, {1.0f, 0.0f, 0.0f}), ge::Vec3{1.0f, 0.0f, -5.0f}));
}
