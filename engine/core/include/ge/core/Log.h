#pragma once

#include <format>
#include <string_view>

namespace ge::log {

enum class Level { Trace, Info, Warn, Error };

/// Minimum seviyenin altindaki mesajlar yazdirilmaz.
void setLevel(Level level);
Level level();

/// Ham yazma fonksiyonu; genelde asagidaki yardimcilar kullanilir.
void write(Level level, std::string_view message);

template <typename... Args>
void trace(std::format_string<Args...> fmt, Args&&... args) {
    write(Level::Trace, std::format(fmt, std::forward<Args>(args)...));
}
template <typename... Args>
void info(std::format_string<Args...> fmt, Args&&... args) {
    write(Level::Info, std::format(fmt, std::forward<Args>(args)...));
}
template <typename... Args>
void warn(std::format_string<Args...> fmt, Args&&... args) {
    write(Level::Warn, std::format(fmt, std::forward<Args>(args)...));
}
template <typename... Args>
void error(std::format_string<Args...> fmt, Args&&... args) {
    write(Level::Error, std::format(fmt, std::forward<Args>(args)...));
}

} // namespace ge::log
