
# use recursive glob to catch all source files including nested folders
# note: pattern "Source/**/*.cpp" may not match files directly under Source, so include
# multiple levels explicitly
file(GLOB_RECURSE SOURCES
    "Source/*.cpp"
    "Source/*/*.cpp"
    "Source/*/*/*.cpp"
    "Source/*/*/*/*.cpp"
    "vendor/ImGui/src/*.cpp"
)
add_executable(${PROJECT_NAME} ${SOURCES})


target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/Include)
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/vendor/GLFW/include)
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/vendor/GLAD/include)
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/vendor/GLM/include)
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/vendor/stb/include)
target_include_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/vendor/ImGui/include)


target_link_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/vendor/GLFW/lib)
target_link_directories(${PROJECT_NAME} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/vendor/GLM/lib)


target_link_libraries(${PROJECT_NAME} 
    glfw3 
    glm
    opengl32
# spdlog
# nlohmann_json::nlohmann_json
# wsock32 ws2_32
)