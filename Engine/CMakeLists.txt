
# use recursive glob to catch all source files including nested folders
# note: pattern "Source/**/*.cpp" may not match files directly under Source, so include
# multiple levels explicitly
file(GLOB_RECURSE ENGINE_SOURCES
    "Source/*.cpp"
    "Source/*/*.cpp"
    "Source/*/*/*.cpp"
    "Source/*/*/*/*.cpp"
    "Vendor/ImGui/src/*.cpp"
    "Vendor/ImGuizmo/src/*.cpp"
)

add_library(Engine STATIC ${ENGINE_SOURCES})

target_include_directories(Engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/Vendor/GLFW/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Vendor/GLAD/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Vendor/GLM/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Vendor/stb/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Vendor/ImGui/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Vendor/EnTT/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Vendor/ImGuizmo/include
    ${CMAKE_CURRENT_SOURCE_DIR}/Vendor/json/include
)

target_link_directories(Engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/Vendor/GLFW/lib
    ${CMAKE_CURRENT_SOURCE_DIR}/Vendor/GLM/lib
)

target_link_libraries(Engine PUBLIC
    glfw3
    glm
    opengl32
    box2d
    comdlg32
    ole32
    shell32
# spdlog
# nlohmann_json::nlohmann_json
# wsock32 ws2_32
)
