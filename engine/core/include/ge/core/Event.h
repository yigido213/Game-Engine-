#pragma once

#include "ge/core/Types.h"

#include <algorithm>
#include <functional>
#include <utility>
#include <vector>

namespace ge {

/// Basit tip-guvenli olay/sinyal. `connect` ile dinleyici eklenir, `emit` hepsini cagirir.
/// Thread-safe DEGILDIR. Dinleyici `emit` sirasinda baglanti ekleyip kesebilir (liste kopyalanir).
template <typename... Args>
class Signal {
public:
    using Handler = std::function<void(Args...)>;
    using Id      = u32;

    /// Baglanti kimligi dondurur; `disconnect` icin saklayin.
    Id connect(Handler handler) {
        m_entries.push_back({++m_nextId, std::move(handler)});
        return m_nextId;
    }

    /// Baglanti bulunup silindiyse true.
    bool disconnect(Id id) {
        const auto it = std::remove_if(m_entries.begin(), m_entries.end(),
                                       [id](const Entry& e) { return e.id == id; });
        const bool found = it != m_entries.end();
        m_entries.erase(it, m_entries.end());
        return found;
    }

    void emit(Args... args) const {
        const auto snapshot = m_entries; // emit sirasinda connect/disconnect guvenli olsun
        for (const auto& entry : snapshot) {
            entry.handler(args...);
        }
    }

    [[nodiscard]] usize listenerCount() const { return m_entries.size(); }

private:
    struct Entry {
        Id      id;
        Handler handler;
    };

    std::vector<Entry> m_entries;
    Id                 m_nextId = 0;
};

} // namespace ge
