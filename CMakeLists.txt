# Structured Programming (C++) - the course repository.
# You don't need to change this file: every topic adds its own folder
# practice/NN or hw/NN with its own CMakeLists.txt, and this file finds
# them by itself.

cmake_minimum_required(VERSION 3.21)
project(course LANGUAGES CXX)

# Standard C++20: no GNU extensions.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Every warning is an error.
add_compile_options(-Wall -Wextra -Werror -pedantic -Wvla)

# AddressSanitizer + UndefinedBehaviorSanitizer. MinGW (CLion on Windows)
# has no sanitizers, so they are on only in GitHub CI (the "ci" preset,
# Linux).
option(COURSE_SANITIZE "Build with ASan + UBSan" OFF)
if(COURSE_SANITIZE)
    add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all
                        -fno-omit-frame-pointer -g)
    add_link_options(-fsanitize=address,undefined)
endif()

# MinGW: the C++ runtime goes into the .exe itself, so the program also runs
# outside CLion (from a terminal, or copied elsewhere) without asking for
# libstdc++-6.dll.
if(MINGW)
    add_link_options(-static)
endif()

enable_testing()
include(cmake/CourseTests.cmake)

# input.h: read_int, read_double, read_line (from topic 2).
add_library(course_input STATIC src/input.cpp)
target_include_directories(course_input PUBLIC include)

add_subdirectory(tests)

# Every practice/NN, hw/NN and test/N folder that has a CMakeLists.txt.
file(GLOB course_dirs CONFIGURE_DEPENDS
     ${CMAKE_CURRENT_SOURCE_DIR}/practice/*/CMakeLists.txt
     ${CMAKE_CURRENT_SOURCE_DIR}/hw/*/CMakeLists.txt
     ${CMAKE_CURRENT_SOURCE_DIR}/test/*/CMakeLists.txt)
list(SORT course_dirs)
foreach(lists ${course_dirs})
    get_filename_component(dir ${lists} DIRECTORY)
    add_subdirectory(${dir})
endforeach()
