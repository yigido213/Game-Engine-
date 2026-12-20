add_executable(sandbox main.cpp)
target_link_libraries(sandbox PRIVATE ge::core ge::platform)
ge_set_warnings(sandbox)
