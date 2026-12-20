#include "TestFramework.h"

#include "ge/core/Assert.h"
#include "ge/core/Event.h"
#include "ge/core/Hash.h"
#include "ge/core/Math.h"
#include "ge/core/Memory.h"
#include "ge/input/Input.h"

#include <cstdint>

// ------------------------------------------------------------------ Assert
GE_TEST(assert_passes_when_true) {
    GE_ASSERT(1 + 1 == 2);
    GE_ASSERT(true, "bu mesaj gorunmemeli");
    GE_CHECK(true);
}

// ------------------------------------------------------------------ Hash
GE_TEST(hash_known_fnv_values) {
    GE_CHECK(ge::hash32("") == 2166136261u);
    GE_CHECK(ge::hash32("a") == 0xe40c292cu);
    GE_CHECK(ge::hash64("") == 14695981039346656037ull);
    GE_CHECK(ge::hash64("a") == 0xaf63dc4c8601ec8cull);
    static_assert(ge::hash32("a") == 0xe40c292cu, "hash32 constexpr olmali");
}

// ------------------------------------------------------------------ LinearAllocator
GE_TEST(linear_allocator_alignment_and_exhaustion) {
    ge::LinearAllocator arena(64);
    GE_CHECK(arena.capacity() == 64);

    void* a = arena.allocate(10, 1);
    GE_CHECK(a != nullptr);
    void* b = arena.allocate(8, 16);
    GE_CHECK(b != nullptr);
    GE_CHECK(reinterpret_cast<std::uintptr_t>(b) % 16 == 0);
    GE_CHECK(arena.used() >= 18);

    GE_CHECK(arena.allocate(1000) == nullptr);  // sigmaz
    GE_CHECK(arena.allocate(0, 1) != nullptr);  // sifir boyut sorun degil
}

GE_TEST(linear_allocator_reset_and_create) {
    ge::LinearAllocator arena(256);
    ge::Vec3* v = arena.create<ge::Vec3>(1.0f, 2.0f, 3.0f);
    GE_CHECK(v != nullptr);
    GE_CHECK(v->y == 2.0f);

    GE_CHECK(arena.used() > 0);
    arena.reset();
    GE_CHECK(arena.used() == 0);
    GE_CHECK(arena.allocate(256, 1) != nullptr);  // reset sonrasi tum alan yine kullanilabilir
}

// ------------------------------------------------------------------ ObjectPool
namespace {
int g_liveItems = 0;
struct Item {
    int value;
    explicit Item(int v) : value(v) { ++g_liveItems; }
    ~Item() { --g_liveItems; }
};
} // namespace

GE_TEST(object_pool_create_destroy_reuse) {
    g_liveItems = 0;
    ge::ObjectPool<Item> pool(2);
    GE_CHECK(pool.capacity() == 2);

    Item* a = pool.create(10);
    Item* b = pool.create(20);
    GE_CHECK(a != nullptr && b != nullptr && a != b);
    GE_CHECK(a->value == 10 && b->value == 20);
    GE_CHECK(pool.size() == 2);
    GE_CHECK(g_liveItems == 2);
    GE_CHECK(pool.create(30) == nullptr);  // havuz dolu

    pool.destroy(a);
    GE_CHECK(g_liveItems == 1);
    Item* c = pool.create(40);
    GE_CHECK(c != nullptr && c->value == 40);
    GE_CHECK(g_liveItems == 2);

    pool.destroy(b);
    pool.destroy(c);
    GE_CHECK(pool.size() == 0);
    GE_CHECK(g_liveItems == 0);
}

// ------------------------------------------------------------------ Signal
GE_TEST(signal_connect_emit_disconnect) {
    ge::Signal<int> sig;
    int             sum = 0;
    const auto      id  = sig.connect([&](int v) { sum += v; });
    sig.connect([&](int v) { sum += v * 10; });
    GE_CHECK(sig.listenerCount() == 2);

    sig.emit(2);
    GE_CHECK(sum == 22);

    GE_CHECK(sig.disconnect(id));
    sig.emit(1);
    GE_CHECK(sum == 32);
    GE_CHECK(!sig.disconnect(id));
}

GE_TEST(signal_handler_may_disconnect_itself) {
    ge::Signal<> sig;
    int          calls = 0;
    ge::Signal<>::Id id = 0;
    id = sig.connect([&] {
        ++calls;
        sig.disconnect(id);
    });
    sig.emit();
    sig.emit();
    GE_CHECK(calls == 1);
}

// ------------------------------------------------------------------ Input
GE_TEST(input_key_press_hold_release) {
    ge::Input in;
    in.onKey(65, true);  // A
    GE_CHECK(in.keyDown(ge::Key::A));
    GE_CHECK(in.keyPressed(ge::Key::A));
    GE_CHECK(!in.keyReleased(ge::Key::A));

    in.beginFrame();
    GE_CHECK(in.keyDown(ge::Key::A));
    GE_CHECK(!in.keyPressed(ge::Key::A));

    in.onKey(65, true);  // tekrar "basildi" -> yeni press sayilmaz
    GE_CHECK(!in.keyPressed(ge::Key::A));

    in.onKey(65, false);
    GE_CHECK(!in.keyDown(ge::Key::A));
    GE_CHECK(in.keyReleased(ge::Key::A));

    in.beginFrame();
    GE_CHECK(!in.keyReleased(ge::Key::A));
}

GE_TEST(input_ignores_out_of_range_codes) {
    ge::Input in;
    in.onKey(-1, true);
    in.onKey(100000, true);
    in.onMouseButton(-1, true);
    in.onMouseButton(99, true);
    GE_CHECK(!in.keyDown(ge::Key::Unknown));
    GE_CHECK(!in.mouseDown(ge::MouseButton::Left));
}

GE_TEST(input_mouse_state) {
    ge::Input in;
    in.onCursor(10.0f, 10.0f);  // ilk olay: fark yok
    GE_CHECK(in.mouseDelta() == ge::Vec2{});
    in.onCursor(15.0f, 12.0f);
    GE_CHECK(in.mouseDelta() == (ge::Vec2{5.0f, 2.0f}));
    GE_CHECK(in.mousePosition() == (ge::Vec2{15.0f, 12.0f}));

    in.onMouseButton(0, true);
    GE_CHECK(in.mouseDown(ge::MouseButton::Left));
    GE_CHECK(in.mousePressed(ge::MouseButton::Left));

    in.onScroll(1.0f);
    in.onScroll(2.0f);
    GE_CHECK(in.scrollDelta() == 3.0f);

    in.beginFrame();
    GE_CHECK(in.mouseDelta() == ge::Vec2{});
    GE_CHECK(in.scrollDelta() == 0.0f);
    GE_CHECK(!in.mousePressed(ge::MouseButton::Left));
    GE_CHECK(in.mouseDown(ge::MouseButton::Left));
}
