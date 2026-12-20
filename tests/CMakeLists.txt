# Basit, bagimliliksiz test calistiricisi. Ileride Catch2/doctest'e gecilebilir (DECISIONS.md'ye yazin).
add_executable(ge_tests test_main.cpp test_core.cpp test_math.cpp test_systems.cpp)
target_link_libraries(ge_tests PRIVATE ge::core ge::input)
ge_set_warnings(ge_tests)

add_test(NAME ge_tests COMMAND ge_tests)
