
file(GLOB_RECURSE GAMESCRIPTS_SOURCES "Source/*.cpp")

add_library(GameScripts SHARED ${GAMESCRIPTS_SOURCES})

# MinGW prefixes shared libs with "lib" by default (libGameScripts.dll); ScriptEngine
# expects the plain module name so it can predict the output path.
set_target_properties(GameScripts PROPERTIES PREFIX "")

# Header-only access to Engine (Entity/Scene/Components/ScriptableEntity are all
# inline) plus its header-only vendor deps. Deliberately NOT linking the Engine
# static library, glfw3, or box2d here: this DLL is unloaded/reloaded at runtime,
# and duplicating stateful libraries (GLFW's window/context state, Engine's Log
# buffer, etc.) into a second copy inside this binary would silently desync from
# the copy the Editor actually uses. Scripts here are limited to plain ECS data
# (components/transforms) and math (glm) as a result.
target_include_directories(GameScripts PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Include
    ${CMAKE_SOURCE_DIR}/Engine/Include
    ${CMAKE_SOURCE_DIR}/Engine/Vendor/EnTT/include
    ${CMAKE_SOURCE_DIR}/Engine/Vendor/GLM/include
)

if (MINGW)
    # Same reasoning as Editor/CMakeLists.txt: avoid resolving the GCC/C++ runtime
    # DLLs from PATH at load time, which risks pulling in a different MinGW
    # toolchain's copy than the one used to compile this module.
    target_link_options(GameScripts PRIVATE -static-libgcc -static-libstdc++ -static)
endif()
