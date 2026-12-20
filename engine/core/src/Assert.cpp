#include "ge/core/Assert.h"

#include <cstdlib>

namespace ge::detail {

void assertFail(const char* expr, const char* file, int line, const char* message) {
    if (message != nullptr && message[0] != '\0') {
        log::error("ASSERT basarisiz: {} ({}:{}) - {}", expr, file, line, message);
    } else {
        log::error("ASSERT basarisiz: {} ({}:{})", expr, file, line);
    }
    std::abort();
}

} // namespace ge::detail
