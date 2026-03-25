cmake_minimum_required(VERSION 3.16)
project(shooter01 LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDRD_REQUIRED ON)

# Find SDL2
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)

# Find fmt (your init.cpp uses it)
pkg_check_modules(FMT REQUIRED fmt)

# All source files
add_executable(shooter01
    main.cpp
    globals.cpp
    init.cpp
    draw.cpp
    input.cpp
)


target_include_directories(shooter01 PRIVATE 
    ${SDL2_INCLUDE_DIRS}
    ${FMT_INCLUDE_DIRS}
    ${CMKAE_CURRENT_SOURCE_DIR}
)


target_link_libraries(shooter01 PRIVATE
    ${SDL2_LIBRARIES}
    ${FMT_LIBRARIES}
)


target_compile_options(shooter01 PRIVATE 
    ${SDL2_CFLAGS_OTHER}
    ${FMT_CFLAGS_OTHER}
    #force-include common.h into every .cpp file without editing them
    #this makes `extern App` visible to init.cpp, draw.cpp, input.cpp
    -include ${CMAKE_CURRENT_SOURCE_DIR}/common.h
)
