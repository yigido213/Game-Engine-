# GLFW'den bagimsiz girdi durumu (klavye/fare). Platform katmani bunu besler.
add_library(ge_input STATIC src/Input.cpp)
add_library(ge::input ALIAS ge_input)

target_include_directories(ge_input PUBLIC include)
target_link_libraries(ge_input PUBLIC ge::core)
ge_set_warnings(ge_input)
