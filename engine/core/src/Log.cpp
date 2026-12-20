#include "ge/core/Log.h"

#include <atomic>
#include <cstdio>

namespace ge::log {

namespace {

std::atomic<Level> g_level{Level::Trace};

const char* levelName(Level l) {
    switch (l) {
        case Level::Trace: return "TRACE";
        case Level::Info:  return "INFO ";
        case Level::Warn:  return "WARN ";
        case Level::Error: return "ERROR";
    }
    return "?????";
}

} // namespace

void setLevel(Level level) { g_level.store(level); }
Level level() { return g_level.load(); }

void write(Level lvl, std::string_view message) {
    if (lvl < g_level.load()) {
        return;
    }
    std::FILE* out = (lvl >= Level::Warn) ? stderr : stdout;
    std::fprintf(out, "[%s] %.*s\n", levelName(lvl),
                 static_cast<int>(message.size()), message.data());
}

} // namespace ge::log
