#include "ge/core/Time.h"

#include <chrono>

namespace ge {

namespace {

i64 nowNs() {
    using namespace std::chrono;
    return duration_cast<nanoseconds>(steady_clock::now().time_since_epoch()).count();
}

} // namespace

Timer::Timer() : m_startNs(nowNs()) {}

f64 Timer::elapsedSeconds() const {
    return static_cast<f64>(nowNs() - m_startNs) * 1e-9;
}

f64 Timer::tick() {
    const i64 now = nowNs();
    const f64 dt  = static_cast<f64>(now - m_startNs) * 1e-9;
    m_startNs     = now;
    return dt;
}

void Timer::reset() { m_startNs = nowNs(); }

} // namespace ge
