#include "ge/core/Log.h"
#include "ge/core/Time.h"
#include "ge/core/Version.h"
#include "ge/platform/Window.h"

#include <exception>
#include <format>

int main() {
    try {
        ge::log::info("Game Engine v{}", ge::kEngineVersion);
        ge::Window window(
            {.title = std::format("Game Engine v{} - Sandbox", ge::kEngineVersion), .width = 1280, .height = 720});

        ge::Timer timer;
        ge::f64   fpsAccum  = 0.0;
        ge::u32   fpsFrames = 0;

        while (!window.shouldClose()) {
            window.pollEvents();
            const ge::Input& in = window.input();

            if (in.keyPressed(ge::Key::Escape)) {
                window.requestClose();
            }
            if (in.mousePressed(ge::MouseButton::Left)) {
                const ge::Vec2 p = in.mousePosition();
                ge::log::info("Sol tik: ({:.0f}, {:.0f})", static_cast<double>(p.x), static_cast<double>(p.y));
            }
            if (in.keyPressed(ge::Key::Space)) {
                ge::log::info("Bosluk tusuna basildi");
            }

            const ge::f64 dt = timer.tick();

            // TODO(A): update + render buraya gelecek.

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
