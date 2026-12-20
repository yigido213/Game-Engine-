#include "ge/core/Memory.h"

#include <cstdint>

namespace ge {

LinearAllocator::LinearAllocator(usize capacityBytes)
    : m_memory(std::make_unique_for_overwrite<u8[]>(capacityBytes)), m_capacity(capacityBytes) {}

void* LinearAllocator::allocate(usize size, usize alignment) {
    GE_ASSERT(alignment != 0 && (alignment & (alignment - 1)) == 0, "alignment 2'nin kuvveti olmali");

    const auto base      = reinterpret_cast<std::uintptr_t>(m_memory.get());
    const auto current   = base + m_offset;
    const auto mask      = static_cast<std::uintptr_t>(alignment) - 1;
    const auto aligned   = (current + mask) & ~mask;
    const auto padding   = static_cast<usize>(aligned - current);

    if (padding > m_capacity - m_offset || size > m_capacity - m_offset - padding) {
        return nullptr;
    }
    const usize start = m_offset + padding;
    m_offset          = start + size;
    return m_memory.get() + start;
}

} // namespace ge
