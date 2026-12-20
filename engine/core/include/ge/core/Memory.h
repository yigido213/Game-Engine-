#pragma once

#include "ge/core/Assert.h"
#include "ge/core/Types.h"

#include <cstddef>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

namespace ge {

/// Lineer (arena / bump) ayirici: hizli ayirir, tek tek serbest birakmaz; `reset()` hepsini birden siler.
/// Kare basina gecici veriler (frame allocator) icin idealdir. Thread-safe DEGILDIR.
class LinearAllocator {
public:
    explicit LinearAllocator(usize capacityBytes);

    LinearAllocator(const LinearAllocator&)            = delete;
    LinearAllocator& operator=(const LinearAllocator&) = delete;

    /// `alignment` 2'nin kuvveti olmali. Yer yoksa nullptr dondurur.
    [[nodiscard]] void* allocate(usize size, usize alignment = alignof(std::max_align_t));

    /// Nesne olusturur. Yikici cagrilmadigi icin yalnizca trivially destructible tipler kabul edilir.
    template <typename T, typename... Args>
    [[nodiscard]] T* create(Args&&... args) {
        static_assert(std::is_trivially_destructible_v<T>,
                      "LinearAllocator yikici cagirmaz; trivially destructible bir tip kullanin");
        void* memory = allocate(sizeof(T), alignof(T));
        return memory != nullptr ? new (memory) T(std::forward<Args>(args)...) : nullptr;
    }

    /// Tum ayirmalari gecersiz kilar (bellek geri verilmez, yeniden kullanilir).
    void reset() { m_offset = 0; }

    [[nodiscard]] usize used() const { return m_offset; }
    [[nodiscard]] usize capacity() const { return m_capacity; }

private:
    std::unique_ptr<u8[]> m_memory;
    usize                 m_capacity;
    usize                 m_offset = 0;
};

/// Sabit kapasiteli nesne havuzu (O(1) create/destroy, bellek parcalanmasi yok).
/// Thread-safe DEGILDIR. Havuz yok edilmeden once tum nesneler `destroy` ile iade edilmelidir.
template <typename T>
class ObjectPool {
    union Slot {
        alignas(T) unsigned char storage[sizeof(T)];
        Slot* next;
    };

public:
    explicit ObjectPool(usize capacity) : m_slots(std::make_unique<Slot[]>(capacity)), m_capacity(capacity) {
        for (usize i = 0; i + 1 < capacity; ++i) {
            m_slots[i].next = &m_slots[i + 1];
        }
        if (capacity > 0) {
            m_slots[capacity - 1].next = nullptr;
            m_free                     = &m_slots[0];
        }
    }

    ObjectPool(const ObjectPool&)            = delete;
    ObjectPool& operator=(const ObjectPool&) = delete;

    ~ObjectPool() { GE_ASSERT(m_live == 0, "ObjectPool yok edilirken canli nesneler var (sizinti)"); }

    /// Havuz doluysa nullptr dondurur.
    template <typename... Args>
    [[nodiscard]] T* create(Args&&... args) {
        if (m_free == nullptr) {
            return nullptr;
        }
        Slot* slot     = m_free;
        Slot* nextFree = slot->next; // storage ile ayni bellek; olusturmadan once oku
        T*    obj      = new (static_cast<void*>(slot->storage)) T(std::forward<Args>(args)...);
        m_free         = nextFree;
        ++m_live;
        return obj;
    }

    void destroy(T* object) {
        GE_ASSERT(object != nullptr && m_live > 0, "destroy: gecersiz nesne");
        Slot* slot = reinterpret_cast<Slot*>(object);
        GE_ASSERT(slot >= m_slots.get() && slot < m_slots.get() + m_capacity, "destroy: nesne bu havuzdan degil");
        object->~T();
        slot->next = m_free;
        m_free     = slot;
        --m_live;
    }

    [[nodiscard]] usize size() const { return m_live; }
    [[nodiscard]] usize capacity() const { return m_capacity; }

private:
    std::unique_ptr<Slot[]> m_slots;
    usize                   m_capacity;
    Slot*                   m_free = nullptr;
    usize                   m_live = 0;
};

} // namespace ge
