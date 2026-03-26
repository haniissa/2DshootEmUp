cmake_minimum_required(VERSION 3.16)
project(shooter02 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find SDL2 and SDL2_image
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)
pkg_check_modules(SDL2_IMAGE REQUIRED SDL2_image)

# Find fmt (your init.cpp uses it)
pkg_check_modules(FMT REQUIRED fmt)

# All source files
add_executable(shooter02
    main.cpp
    globals.cpp
    init.cpp
    draw.cpp
    input.cpp
)

target_include_directories(shooter02 PRIVATE
    ${SDL2_INCLUDE_DIRS}
    ${SDL2_IMAGE_INCLUDE_DIRS}
    ${FMT_INCLUDE_DIRS}
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(shooter02 PRIVATE
    ${SDL2_LIBRARIES}
    ${SDL2_IMAGE_LIBRARIES}
    ${FMT_LIBRARIES}
)

target_compile_options(shooter02 PRIVATE
    ${SDL2_CFLAGS_OTHER}
    ${SDL2_IMAGE_CFLAGS_OTHER}
    ${FMT_CFLAGS_OTHER}
    # Force-include common.h into every .cpp file.
    -include ${CMAKE_CURRENT_SOURCE_DIR}/common.h
)
