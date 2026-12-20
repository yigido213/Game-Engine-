include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

# --- GLFW (pencere + girdi) ---
if(GE_BUILD_PLATFORM)
    set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)

    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.4
        GIT_SHALLOW    TRUE)
    FetchContent_MakeAvailable(glfw)
endif()

# --- Vulkan (renderer asamasinda zorunlu olacak) ---
find_package(Vulkan QUIET)
if(Vulkan_FOUND)
    message(STATUS "Vulkan bulundu: ${Vulkan_INCLUDE_DIRS}")
else()
    message(STATUS "Vulkan SDK bulunamadi (renderer modulu henuz derlenmiyor, sorun degil).")
endif()
