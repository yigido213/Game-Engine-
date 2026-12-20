#pragma once

#include <cstdio>
#include <functional>
#include <string>
#include <vector>

namespace ge::test {

struct Case {
    std::string           name;
    std::function<void()> fn;
};

std::vector<Case>& registry();
int&               failures();

struct Registrar {
    Registrar(const char* name, std::function<void()> fn) { registry().push_back({name, std::move(fn)}); }
};

} // namespace ge::test

#define GE_TEST(name)                                                    \
    static void name();                                                  \
    static ::ge::test::Registrar registrar_##name(#name, name);          \
    static void name()

#define GE_CHECK(expr)                                                              \
    do {                                                                            \
        if (!(expr)) {                                                              \
            std::fprintf(stderr, "  CHECK FAILED %s:%d: %s\n", __FILE__, __LINE__, #expr); \
            ++::ge::test::failures();                                               \
        }                                                                           \
    } while (0)
