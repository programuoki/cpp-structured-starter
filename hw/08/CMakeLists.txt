# Homework 8: Colors. You don't need to change this file.
add_executable(hw08_colors main.cpp colors.cpp)
target_link_libraries(hw08_colors PRIVATE course_input)

# Function tests with assert: unit_tests.cpp.
course_unit_test(NAME hw08_functions
                 SOURCES unit_tests.cpp colors.cpp
                 LABEL hw08)

# pack(256, 0, 0) breaks the precondition: your assert must stop the program.
add_executable(hw08_precondition precondition.cpp colors.cpp)
target_compile_options(hw08_precondition PRIVATE -UNDEBUG)
course_stop_test(NAME hw08_precondition
                 TARGET hw08_precondition
                 MESSAGE "pack(256, 0, 0) must stop at an assert that checks the precondition r <= MAX_COMPONENT."
                 LABEL hw08)

# 1: orange. 2: invalid input, then black. 3: #123456.
foreach(n 1 2 3)
    course_output_test(NAME hw08_colors_${n}
                       TARGET hw08_colors
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.expected.txt
                       LABEL hw08)
endforeach()

course_file_test(NAME hw08_contracts
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/colors.cpp
                 REQUIRE "assert(" "<<" ">>"
                 FORBID "TODO"
                 LABEL hw08)

course_file_test(NAME hw08_main
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
                 REQUIRE "unpack(" "swap_rb(&"
                 FORBID "TODO"
                 LABEL hw08)
