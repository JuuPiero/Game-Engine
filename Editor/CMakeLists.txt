
file(GLOB_RECURSE EDITOR_SOURCES
    "Source/*.cpp"
    "Source/*/*.cpp"
    "Source/*/*/*.cpp"
)

add_executable(Editor ${EDITOR_SOURCES})

target_include_directories(Editor PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/Include
    ${CMAKE_BINARY_DIR}/generated
)

target_link_libraries(Editor PRIVATE Engine)

if (MINGW)
    # Bundle the GCC/C++/pthread runtime into the exe instead of resolving
    # libstdc++-6.dll/libgcc_s_seh-1.dll/libwinpthread-1.dll from PATH at load time —
    # on a machine with more than one MinGW-family toolchain installed, PATH can
    # resolve those DLLs to a *different* toolchain than the one used to compile,
    # which is an ABI mismatch that manifests as random early crashes/hangs.
    target_link_options(Editor PRIVATE -static-libgcc -static-libstdc++ -static)
endif()
