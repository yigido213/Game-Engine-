#include "ge/core/Log.h"
#include "ge/core/Time.h"
#include "ge/platform/Window.h"

#include <exception>

int main() {
    try {
        ge::Window window({.title = "Game Engine - Sandbox", .width = 1280, .height = 720});

        ge::Timer timer;
        ge::f64   fpsAccum  = 0.0;
        ge::u32   fpsFrames = 0;

        while (!window.shouldClose()) {
            window.pollEvents();

            const ge::f64 dt = timer.tick();

            // TODO: update + render buraya gelecek.

            fpsAccum += dt;
            ++fpsFrames;
            if (fpsAccum >= 1.0) {
                ge::log::info("FPS: {}", fpsFrames);
                fpsAccum  = 0.0;
                fpsFrames = 0;
            }
        }
    } catch (const std::exception& e) {
        ge::log::error("Kritik hata: {}", e.what());
        return 1;
    }
    return 0;
}
