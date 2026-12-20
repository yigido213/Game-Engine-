#pragma once

#include "ge/core/Types.h"

#include <string_view>

namespace ge {

/// FNV-1a 32 bit. Derleme zamaninda da kullanilabilir (ornegin switch/case etiketleri).
[[nodiscard]] constexpr u32 hash32(std::string_view s) {
    u32 h = 2166136261u;
    for (const char c : s) {
        h ^= static_cast<u32>(static_cast<u8>(c));
        h *= 16777619u;
    }
    return h;
}

/// FNV-1a 64 bit.
[[nodiscard]] constexpr u64 hash64(std::string_view s) {
    u64 h = 14695981039346656037ull;
    for (const char c : s) {
        h ^= static_cast<u64>(static_cast<u8>(c));
        h *= 1099511628211ull;
    }
    return h;
}

} // namespace ge
