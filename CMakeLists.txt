#Sets up the C++ project and connects the Allegro library

cmake_minimum_required(VERSION 3.16)

project(Tetris LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(ALLEGRO REQUIRED IMPORTED_TARGET allegro-5 allegro_main-5 allegro_primitives-5 allegro_font-5)

add_executable(tetris main.cpp)

target_link_libraries(tetris PRIVATE PkgConfig::ALLEGRO)