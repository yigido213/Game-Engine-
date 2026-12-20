#pragma once

#include "ge/core/Log.h"

namespace ge::detail {

/// Assert basarisiz oldugunda hatayi loglar ve programi sonlandirir.
[[noreturn]] void assertFail(const char* expr, const char* file, int line, const char* message);

} // namespace ge::detail

/// GE_ASSERT(kosul) veya GE_ASSERT(kosul, "aciklama").
/// Yalnizca Debug derlemesinde (NDEBUG tanimsizken) calisir; Release'de ifade degerlendirilmez.
#ifndef NDEBUG
#define GE_ASSERT(expr, ...)                                                              \
    do {                                                                                  \
        if (!(expr)) {                                                                    \
            ::ge::detail::assertFail(#expr, __FILE__, __LINE__, "" __VA_ARGS__);          \
        }                                                                                 \
    } while (0)
#else
#define GE_ASSERT(expr, ...)                 \
    do {                                     \
        static_cast<void>(sizeof(expr));     \
    } while (0)
#endif
