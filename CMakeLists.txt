cmake_minimum_required(VERSION 3.5)
project(fraya)

# Create an option to switch between a system sdl library and a vendored SDL library
option(FRAYA_VENDORED "Use vendored libraries" OFF)

if(FRAYA_VENDORED)
    # This assumes you have added SDL as a submodule in vendored/SDL
    add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
else()
    # 1. Look for a SDL3 package,
    # 2. look for the SDL3-shared component, and
    # 3. fail if the shared component cannot be found.
    find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3-shared)
    find_package(OpenGL)
    find_package(GLEW)
endif()

# Create your game executable target as usual
add_executable(fraya WIN32 main.c)

# Link to the actual SDL3 library.
target_link_libraries(fraya PRIVATE SDL3::SDL3)
target_link_libraries(fraya PRIVATE OpenGL::OpenGL)
target_link_libraries(fraya PRIVATE GLEW::GLEW)