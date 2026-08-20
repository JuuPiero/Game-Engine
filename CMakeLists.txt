cmake_minimum_required(VERSION 3.14)

project(GameEngine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)
FetchContent_Declare(
    box2d
    GIT_REPOSITORY https://github.com/erincatto/box2d.git
    GIT_TAG v2.4.1
    GIT_SHALLOW TRUE
)
set(BOX2D_BUILD_UNIT_TESTS OFF CACHE BOOL "" FORCE)
set(BOX2D_BUILD_TESTBED OFF CACHE BOOL "" FORCE)
set(BOX2D_BUILD_DOCS OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(box2d)

add_subdirectory(Engine)
add_subdirectory(GameScripts)
add_subdirectory(Editor)

# Lets the Editor find/rebuild the GameScripts module at its own absolute build path,
# regardless of where the source tree or the built exe end up.
configure_file(${CMAKE_SOURCE_DIR}/Editor/Include/BuildConfig.h.in ${CMAKE_BINARY_DIR}/generated/BuildConfig.h)
