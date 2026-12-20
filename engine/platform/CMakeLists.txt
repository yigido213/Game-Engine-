add_library(ge_platform STATIC
    src/Window.cpp)
add_library(ge::platform ALIAS ge_platform)

target_include_directories(ge_platform PUBLIC include)
target_link_libraries(ge_platform PUBLIC ge::core ge::input PRIVATE glfw)
target_compile_definitions(ge_platform PRIVATE GLFW_INCLUDE_NONE)
ge_set_warnings(ge_platform)
