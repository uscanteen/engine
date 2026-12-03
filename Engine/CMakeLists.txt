cmake_minimum_required(VERSION 4.4)
project(Engine)

set(CMAKE_CXX_STANDARD 14)

add_executable(Engine
        core/Item.cpp
        core/main.cpp
        core/Player.cpp
)

target_include_directories(Engine PRIVATE
        core
        raylib/include
)

target_link_directories(Engine PRIVATE
        raylib/lib
)

target_link_libraries(Engine PRIVATE
        raylib
        opengl32
        gdi32
        winmm
)