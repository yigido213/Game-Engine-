#include "TestFramework.h"

namespace ge::test {

std::vector<Case>& registry() {
    static std::vector<Case> r;
    return r;
}

int& failures() {
    static int f = 0;
    return f;
}

} // namespace ge::test

int main() {
    using namespace ge::test;
    for (const auto& c : registry()) {
        const int before = failures();
        std::printf("[ RUN  ] %s\n", c.name.c_str());
        c.fn();
        std::printf("[ %s ] %s\n", failures() == before ? " OK " : "FAIL", c.name.c_str());
    }
    std::printf("\n%zu test, %d hata\n", registry().size(), failures());
    return failures() == 0 ? 0 : 1;
}
