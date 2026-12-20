add_library(ge_core STATIC
    src/Assert.cpp
    src/Log.cpp
    src/Memory.cpp
    src/Time.cpp)
add_library(ge::core ALIAS ge_core)

target_include_directories(ge_core PUBLIC include)
target_compile_features(ge_core PUBLIC cxx_std_20)
ge_set_warnings(ge_core)
