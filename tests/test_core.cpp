#include "TestFramework.h"

#include "ge/core/Log.h"
#include "ge/core/Time.h"
#include "ge/core/Types.h"
#include "ge/core/Version.h"

#include <thread>

GE_TEST(types_have_expected_sizes) {
    GE_CHECK(sizeof(ge::u8) == 1);
    GE_CHECK(sizeof(ge::u32) == 4);
    GE_CHECK(sizeof(ge::u64) == 8);
    GE_CHECK(sizeof(ge::f32) == 4);
    GE_CHECK(sizeof(ge::f64) == 8);
}

GE_TEST(log_level_roundtrip) {
    const auto old = ge::log::level();
    ge::log::setLevel(ge::log::Level::Error);
    GE_CHECK(ge::log::level() == ge::log::Level::Error);
    ge::log::setLevel(old);
}

GE_TEST(timer_measures_time) {
    ge::Timer t;
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    GE_CHECK(t.elapsedSeconds() >= 0.015);

    const double dt = t.tick();
    GE_CHECK(dt >= 0.015);
    GE_CHECK(t.elapsedSeconds() < dt);
}

GE_TEST(engine_version_is_set) {
    GE_CHECK(!ge::kEngineVersion.empty());
}
