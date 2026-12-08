# Homework 5: The fraction. You don't need to change this file.
add_executable(hw05_fraction main.cpp numbers.cpp)
target_link_libraries(hw05_fraction PRIVATE course_input)

# Function tests with assert: unit_tests.cpp.
course_unit_test(NAME hw05_functions
                 SOURCES unit_tests.cpp numbers.cpp
                 LABEL hw05)

# gcd(-1, 5) doesn't give gcd what it needs: your assert must stop the program.
add_executable(hw05_precondition precondition.cpp numbers.cpp)
target_compile_options(hw05_precondition PRIVATE -UNDEBUG)
course_stop_test(NAME hw05_precondition
                 TARGET hw05_precondition
                 MESSAGE "gcd(-1, 5) must stop at an assert that checks the precondition a >= 0."
                 LABEL hw05)

# 1: simplified and a mixed number. 2: invalid input, nothing to simplify.
# 3: a whole number.
foreach(n 1 2 3)
    course_output_test(NAME hw05_fraction_${n}
                       TARGET hw05_fraction
                       INPUT ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.in.txt
                       EXPECTED ${CMAKE_CURRENT_SOURCE_DIR}/tests/${n}.expected.txt
                       LABEL hw05)
endforeach()

course_file_test(NAME hw05_checks
                 FILE ${CMAKE_CURRENT_SOURCE_DIR}/numbers.cpp
                 REQUIRE "assert("
                 FORBID "TODO"
                 LABEL hw05)
