# Homework 6: The gradebook, version 1. You don't need to change this file.
add_executable(hw06_gradebook main.cpp)
target_link_libraries(hw06_gradebook PRIVATE course_input)

# 1: five grades and searching. 2: invalid input. 3: a single grade.
foreach(n 1 2 3)
    course_output_test(NAME hw06_gradebook_${n}
                       TARGET hw06_gradebook
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.expected.txt
                       LABEL hw06)
endforeach()

course_file_test(NAME hw06_checks
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
                 REQUIRE "assert("
                 FORBID "TODO"
                 LABEL hw06)
